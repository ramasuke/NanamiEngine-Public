#include "GrassLandScene.h"

#include "Scripts/GamePlay/Network/Session/GamePlay_StageSessionMatchmaking.h"
#include "Scripts/GamePlay/Sound/SoundPlayer.h"
#include <stdexcept>

#include "Scripts/Core/Game/Scene/Main/Loading/Main_SceneLoadStep.h"

#include <Engine/Core/Coroutine/Coroutine.h>
#include <Engine/Core/Coroutine/Awaitable/WaitUntil/Coroutine_WaitUntil.h>
#include <Engine/Module/GameObject/Interface/IGameObject.h>
#include <Engine/Module/GameObject/Transform/Transform.h>
#include "Scripts/Core/Game/PlayerAvatar/PlayerAvatar.h"
#include "Scripts/Core/Game/Scene/Main/Group/Main_GameSceneGroup.h"
#include "Scripts/Core/Game/Scene/Sub/Group/Sub_IGameSceneGroup.h"
#include "Scripts/Core/Game/Scene/Sub/Type/SubSceneType.h"
#include "Scripts/Core/Game/Game.h"
#include "Scripts/Core/Game/Scene/Main/Content/GrassLand/ArrivalMovie/GrassLandArrivalMovie.h"
#include "Scripts/Core/Game/PlayerAvatar/Record/PlayerAvatar_RecordBook.h"
#include "Scripts/Core/Game/Story/Story_StageClear.h"
#include "Scripts/Core/Game/Story/Story_StoryProgress.h"

namespace GameCore::Scene::Main
{
    GrassLandScene::GrassLandScene(
        const std::weak_ptr<GrassLandSceneContext>& context,
        GameSceneBaseContext baseContext)
            : GameMainSceneBase(context, baseContext)
    {
    }

    GrassLandScene::~GrassLandScene() = default;

    void GrassLandScene::OnInit()
    {
        if (!Context())
        {
            throw std::runtime_error("GrassLandSceneContextが設定されていません。GameManage.sceneにGrassLandSceneContextを追加してください。");
        }

        // NOTE: 物語の進み具合は共有しないので、記録帳と同じく協力プレイでも各ピアで立つ
        if (const auto stageClear = Context()->StageClear())
        {
            stageClearWatcher_.Watch(
                PlayerAvatar::Record::RecordBook::Instance().OnDefeat(),
                *stageClear,
                [this](const Story::StoryFlag flag) { OnStageClear(flag); });
        }
    }

    std::vector<Sub::SceneType> GrassLandScene::SubScenes() const
    {
        return { Sub::SceneType::ChattingUI, Sub::SceneType::OtherPlayerStatus, Sub::SceneType::StageReturn };
    }

    Coroutine::Task<EnterResult> GrassLandScene::OnEnterAsync(const NanamiEngine::R4::CancellationToken token)
    {
        // NOTE: Context の FIELD は読み込んだシーン内の GameObject を指すので、読み込みが済んだここで初めて触る
        Context()->Init();

        // NOTE: 浮遊石はもう拠点の島へ飛び去っている。イベント用のステージには物語の石を出さない
        if (const auto stone = Context()->FloatingStone();
            stone && (Story::StoryProgress::Instance().IsSet(Story::StoryFlag::GrassLandCleared) || Context()->SceneType() != SceneType::GrassLand))
            stone->SetVisible(false);

        LoadingScreen().SetStep(SceneLoadStep::Connecting);
        const auto joinFailure = co_await GameCore::Game::Instance().Matchmaker().JoinOrHostAsync(
            Context()->WeakNetworkRunner(), std::string(ToString(Context()->SceneType())));
        if (token.IsCancellationRequested())
            co_return {};

        auto& networkRunner = Context()->NetworkRunner();
        if (!networkRunner.IsStarted() || networkRunner.GetConnectionState() != NanamiEngine::Core::Network::ConnectionState::Connected)
        {
            co_return EnterResult::Fail(joinFailure.value_or("マルチプレイの接続に失敗しました"));
        }

        LoadingScreen().SetStep(SceneLoadStep::Spawning);
        GamePlay::Sound::SoundPlayer::PlayBgm(Context()->BGM());
        playerAvatar_ = networkRunner.SpawnPlayerAvatar(
            PlayerAvatar::SelectedPlayerAvatarType::Load(),
            Context()->PlayerSpawnPoint(),
            // NOTE: 着いたら野営地への道しるべが正面に見えるよう、マーカーの向きで出す
            Context()->PlayerSpawnRotation());

        // NOTE: 敵はホストだけがスポーンする
        if (networkRunner.IsServer())
        {
            for (const auto& spawnPoint : Context()->EnemySpawnPoints())
            {
                const auto prefab = spawnPoint->Prefab() ? spawnPoint->Prefab() : Context()->EnemyPrefabOverride(spawnPoint->Kind());
                networkRunner.SpawnEnemy(
                    spawnPoint->Kind(),
                    prefab,
                    spawnPoint->Transform().GetWorldPos(),
                    spawnPoint->Transform().GetWorldRot());
            }
        }

        // NOTE: カバーが明ける前に画を作っておく
        arrivalMovie_ = std::make_shared<GrassLand::StageArrivalMovie<GrassLandSceneContext>>(
            playerAvatar_, Context(), Story::StoryFlag::GrassLandOverviewSeen);
        arrivalMovie_->Begin();
        co_return EnterResult::Ok();
    }

    void GrassLandScene::OnEntered()
    {
        Coroutine::StartCoroutine(GrassLand::StageArrivalMovie<GrassLandSceneContext>::PlayAsync(arrivalMovie_));
    }

    void GrassLandScene::Enter()
    {

    }

    void GrassLandScene::OnStageClear(const Story::StoryFlag flag)
    {
        isStageCleared_ = true;

        // NOTE: 初めて立てたときだけ。倒し直しでは石はもう無い
        if (!Story::StoryProgress::Instance().Set(flag) || !Context())
            return;

        if (const auto stone = Context()->FloatingStone())
            Coroutine::StartCoroutine(stone->PlayDepartAsync(playerAvatar_));
    }

    void GrassLandScene::DoExit()
    {
        stageClearWatcher_.Dispose();

        if (arrivalMovie_)
            arrivalMovie_->Cancel();
        arrivalMovie_.reset();

        if (const auto avatar = playerAvatar_.lock())
        {
            PlayerAvatar::SelectedPlayerAvatarType::Save(*avatar);
            if (isStageCleared_)
                avatar->PlayerStatus().RestoreFullHealth();
            avatar->SaveStatus();
        }
        playerAvatar_.reset();

        // NOTE: ボスの BT が PlayBGM で差し替えた BGM も流れているので、シーンの BGM だけでなく全部止める
        GamePlay::Sound::SoundPlayer::StopAllBgm();
    }

    void GrassLandScene::OnDrawGui()
    {

    }
}
