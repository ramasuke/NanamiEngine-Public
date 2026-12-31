#pragma once
#include <optional>
#include <string>
#include <vector>

#include <cereal/types/vector.hpp>

#include <Engine/Module/Asset/Sound/SoundFile.h>
#include <Engine/LibCore/cereal/glm/GlmHelper.h>
#include <Engine/Module/Asset/PrefabGameObject/PrefabGameObjectFile.h>
#include <Packages/Cinemachine/Brain/CinemachineCameraBrain.h>
#include <Packages/Cinemachine/VirtualCamera/CineMachineVirtualCamera.h>
#include "Scripts/GamePlay/Network/Game_CustomNetworkRunner.h"
#include "Scripts/Core/Game/Npc/Enemy/SpawnPoint/EnemySpawnPoint.h"
#include "Scripts/Core/Game/Story/Story_StageClear.h"
#include "Scripts/GamePlay/Prop/FloatingStone/Prop_FloatingStone.h"
#include "Scripts/Core/Game/Scene/Main/Content/GrassLand/ArrivalMovie/StageArrivalTourShot.h"
#include "Scripts/Core/Game/Scene/Main/Context/Main_SceneContextBase.h"
#include "Scripts/Core/Game/Scene/Main/Type/MainSceneType.h"

namespace GameCore::Scene
{
    class GrassLandSceneContext final : public SceneContextBase
    {
    public:
        void Init() override;

        [[nodiscard]] std::shared_ptr<NanamiEngine::Module::Asset::SoundFile> BGM() const { return bgm_.get(); }
        [[nodiscard]] GamePlay::Network::CustomNetworkRunner& NetworkRunner() const { return *networkRunner_.get(); }
        [[nodiscard]] std::weak_ptr<GamePlay::Network::CustomNetworkRunner> WeakNetworkRunner() const { return networkRunner_.get(); }
        // NOTE: enemySpawnPointsRoot_ の子孫のうち EnemySpawnPoint を持つもの。湧かせる種別は各地点が持つ
        [[nodiscard]] std::vector<std::shared_ptr<Npc::Enemy::EnemySpawnPoint>> EnemySpawnPoints() const;

        // WARNING: Follow/LookAt の target はプレイヤーのスポーン地点のマーカーにしておくこと
        [[nodiscard]] std::shared_ptr<NanamiEngine::CineMachine::CineMachineVirtualCamera> ArrivalCamera() const { return arrivalCamera_.get(); }
        [[nodiscard]] std::shared_ptr<NanamiEngine::CineMachine::CinemachineCameraBrain>   CameraBrain  () const { return cameraBrain_  .get(); }
        // NOTE: 到着演出でスポーン地点に立てるポータル。プレハブのルートのスケールが開ききったときの大きさになる
        [[nodiscard]] NanamiEngine::Module::Asset::PrefabGameObjectFile& ArrivalPortalPrefab() const { return *arrivalPortalPrefab_.get(); }
        [[nodiscard]] bool HasArrivalPortalPrefab() const { return static_cast<bool>(arrivalPortalPrefab_); }
        // NOTE: ロード画面が明けてからポータルが開き始めるまで
        [[nodiscard]] int ArrivalPortalOpenDelay_msecs () const { return arrivalPortalOpenDelay_msecs_;  }
        [[nodiscard]] int ArrivalPortalOpen_msecs      () const { return arrivalPortalOpen_msecs_;       }
        // NOTE: ポータルが開ききってから、プレイヤーが歩いて出てきて立ち止まるまで
        [[nodiscard]] int ArrivalWalk_msecs            () const { return arrivalWalk_msecs_;             }
        // NOTE: 歩き始めてからポータルが閉じ始めるまで。プレイヤーが抜けきってから閉じるように取る
        [[nodiscard]] int ArrivalPortalCloseDelay_msecs() const { return arrivalPortalCloseDelay_msecs_; }
        [[nodiscard]] int ArrivalPortalClose_msecs     () const { return arrivalPortalClose_msecs_;      }
        // NOTE: 立ち止まってから三人称カメラへ返すまで
        [[nodiscard]] int ArrivalHold_msecs            () const { return arrivalHold_msecs_;             }
        // NOTE: ポータルの中心の地面からの高さ。膜の下側がプレイヤーの足元を隠せるよう、半径より少し低くする
        [[nodiscard]] float ArrivalPortalHeight   () const { return arrivalPortalHeight_;    }
        // NOTE: 歩き出す位置をポータルの膜からどれだけ奥に取るか。体が膜から出ていると開く前に見えてしまう
        [[nodiscard]] float ArrivalWalkStartBehind() const { return arrivalWalkStartBehind_; }
        // NOTE: 歩き出す位置から立ち止まる位置までの距離。尺で割った速さが歩行速度に近いと足が滑らない
        [[nodiscard]] float ArrivalWalkDistance   () const { return arrivalWalkDistance_;    }
        // NOTE: カメラの始点。ポータルの足元から見た横、カメラ直下の地面からの高さ、歩く向きの順で持つ
        [[nodiscard]] const glm::vec3& ArrivalCameraStart() const { return arrivalCameraStart_; }
        // NOTE: カメラの終点。プレイヤーが横を通り過ぎたあと、斜め後ろから見送る位置に置くと三人称への戻りが短い
        [[nodiscard]] const glm::vec3& ArrivalCameraEnd  () const { return arrivalCameraEnd_;   }
        // NOTE: 歩いているプレイヤーの、足元から注視点までの高さ
        [[nodiscard]] float ArrivalLookAtHeight() const { return arrivalLookAtHeight_; }
        // NOTE: 島を見下ろす空撮の尺。0なら空撮せず、ポータルのショットから始める
        [[nodiscard]] int ArrivalOverview_msecs       () const { return arrivalOverview_msecs_;        }
        // NOTE: 空撮の終点からポータルのショットの始点まで降りてくる尺
        [[nodiscard]] int ArrivalOverviewDescend_msecs() const { return arrivalOverviewDescend_msecs_; }
        [[nodiscard]] bool HasArrivalOverviewCamera() const { return arrivalOverviewStartCamera_ && arrivalOverviewEndCamera_; }
        // NOTE: 空撮はこのカメラへ切ってから、終わりのカメラへ Brain の補間で動く。どちらも島の中心のマーカーを LookAt で向く
        [[nodiscard]] std::shared_ptr<NanamiEngine::CineMachine::CineMachineVirtualCamera> ArrivalOverviewStartCamera() const { return arrivalOverviewStartCamera_.get(); }
        [[nodiscard]] std::shared_ptr<NanamiEngine::CineMachine::CineMachineVirtualCamera> ArrivalOverviewEndCamera  () const { return arrivalOverviewEndCamera_  .get(); }
        // NOTE: 初めて着いたときの空撮の1ショット目に出す島の名前と一言。名前が空なら字幕を出さない
        [[nodiscard]] const std::string& ArrivalIslandTitle   () const { return arrivalIslandTitle_;    }
        [[nodiscard]] const std::string& ArrivalIslandSubtitle() const { return arrivalIslandSubtitle_; }
        // NOTE: 空撮のあとに巡る島の見どころ。最後の見どころからポータルへ降りるので、ポータルに近いものを最後に並べる
        [[nodiscard]] const std::vector<GrassLand::StageArrivalTourShot>& ArrivalTourShots() const { return arrivalTourShots_; }
        // NOTE: StageArrivalCaption を持つ空撮の字幕のプレハブ
        [[nodiscard]] std::shared_ptr<NanamiEngine::Module::Asset::PrefabGameObjectFile> ArrivalCaptionPrefab() const { return arrivalCaptionPrefab_.get(); }
        // NOTE: このステージのクリア条件。どちらかが -1 なら無し
        [[nodiscard]] std::optional<Story::StageClearCondition> StageClear() const;

        // NOTE: この context を使う SceneType。同じ草原のシーンをイベント用の GrassLandEvent ステージでも使う
        [[nodiscard]] Main::SceneType SceneType() const { return static_cast<Main::SceneType>(sceneType_); }
        // NOTE: kind の敵を湧かせるときに使う prefab。差し替えがなければ nullptr
        [[nodiscard]] std::shared_ptr<NanamiEngine::Module::Asset::PrefabGameObjectFile> EnemyPrefabOverride(Npc::Enemy::EnemyKind kind) const;

        // NOTE: 村の跡に落ちている緑の浮遊石。大顎を倒すと飛び去り、それ以降は出さない
        [[nodiscard]] std::shared_ptr<GamePlay::Prop::FloatingStone> FloatingStone() const { return floatingStone_.get(); }

    private:
        [[serialize(1)]] FIELD(NanamiEngine::Module::Asset::SoundFile) bgm_;
        [[serialize(2)]] FIELD(GamePlay::Network::CustomNetworkRunner) networkRunner_;
        [[serialize(6)]] FIELD(NanamiEngine::Module::GameObject::IGameObject) enemySpawnPointsRoot_;
        [[serialize(8)]] FIELD(NanamiEngine::CineMachine::CineMachineVirtualCamera) arrivalCamera_;
        [[serialize(8)]] FIELD(NanamiEngine::CineMachine::CinemachineCameraBrain)   cameraBrain_;
        [[serialize(8)]] FIELD(NanamiEngine::Module::Asset::PrefabGameObjectFile)           arrivalPortalPrefab_;
        [[serialize(9)]] int       arrivalPortalOpenDelay_msecs_  = 300;
        [[serialize(9)]] int       arrivalPortalOpen_msecs_       = 800;
        [[serialize(9)]] int       arrivalWalk_msecs_             = 2200;
        [[serialize(9)]] int       arrivalPortalCloseDelay_msecs_ = 700;
        [[serialize(9)]] int       arrivalPortalClose_msecs_      = 600;
        [[serialize(9)]] int       arrivalHold_msecs_             = 500;
        [[serialize(9)]] float     arrivalPortalHeight_           = 10.0f;
        [[serialize(9)]] float     arrivalWalkStartBehind_        = 6.0f;
        [[serialize(9)]] float     arrivalWalkDistance_           = 50.0f;
        [[serialize(9)]] glm::vec3 arrivalCameraStart_            = glm::vec3(22.0f, 3.5f, 24.0f);
        [[serialize(9)]] glm::vec3 arrivalCameraEnd_              = glm::vec3(18.0f, 2.5f, 36.0f);
        [[serialize(9)]] float     arrivalLookAtHeight_           = 12.0f;
        // NOTE: 外部ツールから設定できるよう EnemyKind / Story::StoryFlag を int で持つ
        [[serialize(11)]] int      clearEnemyKind_                = -1;
        [[serialize(11)]] int      clearStoryFlag_                = -1;
        [[serialize(14)]] FIELD(GamePlay::Prop::FloatingStone) floatingStone_;
        [[serialize(15)]] int       arrivalOverview_msecs_        = 0;
        [[serialize(15)]] int       arrivalOverviewDescend_msecs_ = 3500;
        [[serialize(16)]] std::string arrivalIslandTitle_;
        [[serialize(16)]] std::string arrivalIslandSubtitle_;
        [[serialize(16)]] std::vector<GrassLand::StageArrivalTourShot> arrivalTourShots_;
        [[serialize(16)]] FIELD(NanamiEngine::Module::Asset::PrefabGameObjectFile) arrivalCaptionPrefab_;
        [[serialize(17)]] FIELD(NanamiEngine::CineMachine::CineMachineVirtualCamera) arrivalOverviewStartCamera_;
        [[serialize(17)]] FIELD(NanamiEngine::CineMachine::CineMachineVirtualCamera) arrivalOverviewEndCamera_;
        // NOTE: 外部ツールから設定できるよう SceneType / EnemyKind を int で持つ
        [[serialize(18)]] int sceneType_ = static_cast<int>(Main::SceneType::GrassLand);
        // NOTE: この種別の敵を、イベントの強い個体の enemyOverridePrefab_ で湧かせる。-1 なら差し替えない
        [[serialize(18)]] int enemyOverrideKind_ = -1;
        [[serialize(18)]] FIELD(NanamiEngine::Module::Asset::PrefabGameObjectFile) enemyOverridePrefab_;

#pragma region Serialization Function
    public:
        void OnDrawGui() override;

        template<class Archive>
        void save(Archive& archive, const std::uint32_t version) const {
            archive(cereal::base_class<SceneContextBase>(this));
            archive(CEREAL_NVP(bgm_));
            archive(CEREAL_NVP(networkRunner_));
            archive(CEREAL_NVP(enemySpawnPointsRoot_));
            archive(CEREAL_NVP(arrivalCamera_));
            archive(CEREAL_NVP(cameraBrain_));
            archive(CEREAL_NVP(arrivalPortalPrefab_));
            archive(CEREAL_NVP(arrivalPortalOpenDelay_msecs_));
            archive(CEREAL_NVP(arrivalPortalOpen_msecs_));
            archive(CEREAL_NVP(arrivalWalk_msecs_));
            archive(CEREAL_NVP(arrivalPortalCloseDelay_msecs_));
            archive(CEREAL_NVP(arrivalPortalClose_msecs_));
            archive(CEREAL_NVP(arrivalHold_msecs_));
            archive(CEREAL_NVP(arrivalPortalHeight_));
            archive(CEREAL_NVP(arrivalWalkStartBehind_));
            archive(CEREAL_NVP(arrivalWalkDistance_));
            archive(CEREAL_NVP(arrivalCameraStart_));
            archive(CEREAL_NVP(arrivalCameraEnd_));
            archive(CEREAL_NVP(arrivalLookAtHeight_));
            archive(CEREAL_NVP(clearEnemyKind_));
            archive(CEREAL_NVP(clearStoryFlag_));
            archive(CEREAL_NVP(floatingStone_));
            archive(CEREAL_NVP(arrivalOverview_msecs_));
            archive(CEREAL_NVP(arrivalOverviewDescend_msecs_));
            archive(CEREAL_NVP(arrivalIslandTitle_));
            archive(CEREAL_NVP(arrivalIslandSubtitle_));
            archive(CEREAL_NVP(arrivalTourShots_));
            archive(CEREAL_NVP(arrivalCaptionPrefab_));
            archive(CEREAL_NVP(arrivalOverviewStartCamera_));
            archive(CEREAL_NVP(arrivalOverviewEndCamera_));
            archive(CEREAL_NVP(sceneType_));
            archive(CEREAL_NVP(enemyOverrideKind_));
            archive(CEREAL_NVP(enemyOverridePrefab_));
        }

        template<class Archive>
        void load(Archive& archive, const std::uint32_t version) {
            archive(cereal::base_class<SceneContextBase>(this));
            if (version >= 1) archive(CEREAL_NVP(bgm_));
            if (version >= 2) archive(CEREAL_NVP(networkRunner_));
            // NOTE: 旧版の敵プレハブの直指定。今は使わないので読み捨てる
            [[serialize(5)]] FIELD(NanamiEngine::Module::Asset::PrefabGameObjectFile) enemyPrefab_;
            if (version >= 5 && version <= 6) archive(CEREAL_NVP(enemyPrefab_));
            if (version >= 6) archive(CEREAL_NVP(enemySpawnPointsRoot_));
            // NOTE: 旧版の全地点共通の敵種別。今は各地点が持つので読み捨てる
            [[serialize(7)]] Npc::Enemy::EnemyKind enemyKind_ = Npc::Enemy::EnemyKind::Hyena;
            if (version >= 7 && version <= 9) archive(CEREAL_NVP(enemyKind_));
            if (version >= 8)
            {
                archive(CEREAL_NVP(arrivalCamera_));
                archive(CEREAL_NVP(cameraBrain_));
                archive(CEREAL_NVP(arrivalPortalPrefab_));
            }
            if (version == 8)
            {
                // NOTE: 旧版のせり上がり演出のショット。今は使わないので読み捨てる
                [[serialize(8)]] int       arrivalShotDuring_msecs_  = 0;
                [[serialize(8)]] glm::vec3 arrivalShotStart_         = glm::vec3(0.0f);
                [[serialize(8)]] glm::vec3 arrivalShotEnd_           = glm::vec3(0.0f);
                [[serialize(8)]] glm::vec3 arrivalLookAtOffsetStart_ = glm::vec3(0.0f);
                [[serialize(8)]] glm::vec3 arrivalLookAtOffsetEnd_   = glm::vec3(0.0f);
                archive(CEREAL_NVP(arrivalShotDuring_msecs_));
                archive(CEREAL_NVP(arrivalShotStart_));
                archive(CEREAL_NVP(arrivalShotEnd_));
                archive(CEREAL_NVP(arrivalLookAtOffsetStart_));
                archive(CEREAL_NVP(arrivalLookAtOffsetEnd_));
            }
            if (version >= 9)
            {
                archive(CEREAL_NVP(arrivalPortalOpenDelay_msecs_));
                archive(CEREAL_NVP(arrivalPortalOpen_msecs_));
                archive(CEREAL_NVP(arrivalWalk_msecs_));
                archive(CEREAL_NVP(arrivalPortalCloseDelay_msecs_));
                archive(CEREAL_NVP(arrivalPortalClose_msecs_));
                archive(CEREAL_NVP(arrivalHold_msecs_));
                archive(CEREAL_NVP(arrivalPortalHeight_));
                archive(CEREAL_NVP(arrivalWalkStartBehind_));
                archive(CEREAL_NVP(arrivalWalkDistance_));
                archive(CEREAL_NVP(arrivalCameraStart_));
                archive(CEREAL_NVP(arrivalCameraEnd_));
                archive(CEREAL_NVP(arrivalLookAtHeight_));
            }
            if (version >= 11)
            {
                archive(CEREAL_NVP(clearEnemyKind_));
                archive(CEREAL_NVP(clearStoryFlag_));
            }
            if (version >= 12 && version <= 13)
            {
                // NOTE: 旧版の浮遊石の演出パーツ。今は FloatingStone が持つので読み捨てる
                [[serialize(12)]] FIELD(NanamiEngine::Module::GameObject::IGameObject) oldStone;
                [[serialize(12)]] FIELD(NanamiEngine::CineMachine::CineMachineVirtualCamera)         oldStoneCamera;
                [[serialize(12)]] FIELD(NanamiEngine::Module::Asset::PrefabGameObjectFile)                   oldLiftOffParticle;
                [[serialize(12)]] FIELD(NanamiEngine::Module::Asset::PrefabGameObjectFile)                   oldFlightParticle;
                archive(cereal::make_nvp("floatingStone_",        oldStone));
                archive(cereal::make_nvp("floatingStoneCamera_",  oldStoneCamera));
                archive(cereal::make_nvp("stoneLiftOffParticle_", oldLiftOffParticle));
                archive(cereal::make_nvp("stoneFlightParticle_",  oldFlightParticle));
            }
            if (version == 13)
            {
                [[serialize(13)]] GamePlay::Prop::DepartShot oldDepartShot;
                archive(cereal::make_nvp("stoneDepartShot_", oldDepartShot));
            }
            if (version >= 14) archive(CEREAL_NVP(floatingStone_));
            if (version >= 15)
            {
                archive(CEREAL_NVP(arrivalOverview_msecs_));
                archive(CEREAL_NVP(arrivalOverviewDescend_msecs_));
            }
            if (version >= 15 && version <= 16)
            {
                // NOTE: 旧版のワールド座標の空撮位置。今はマーカーを置くので読み捨てる
                [[serialize(15)]] glm::vec3 arrivalOverviewCameraStart_ = glm::vec3(0.0f);
                [[serialize(15)]] glm::vec3 arrivalOverviewCameraEnd_   = glm::vec3(0.0f);
                [[serialize(15)]] glm::vec3 arrivalOverviewLookAt_      = glm::vec3(0.0f);
                archive(CEREAL_NVP(arrivalOverviewCameraStart_));
                archive(CEREAL_NVP(arrivalOverviewCameraEnd_));
                archive(CEREAL_NVP(arrivalOverviewLookAt_));
            }
            if (version >= 16)
            {
                archive(CEREAL_NVP(arrivalIslandTitle_));
                archive(CEREAL_NVP(arrivalIslandSubtitle_));
                archive(CEREAL_NVP(arrivalTourShots_));
                archive(CEREAL_NVP(arrivalCaptionPrefab_));
            }
            if (version >= 17)
            {
                archive(CEREAL_NVP(arrivalOverviewStartCamera_));
                archive(CEREAL_NVP(arrivalOverviewEndCamera_));
            }
            if (version >= 18)
            {
                archive(CEREAL_NVP(sceneType_));
                archive(CEREAL_NVP(enemyOverrideKind_));
                archive(CEREAL_NVP(enemyOverridePrefab_));
            }
        }
#pragma endregion
    };
}

#pragma region SerializationMacro
CEREAL_CLASS_VERSION(GameCore::Scene::GrassLandSceneContext, 18);
#pragma endregion
