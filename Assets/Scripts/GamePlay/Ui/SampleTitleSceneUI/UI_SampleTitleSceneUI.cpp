#include "UI_SampleTitleSceneUI.h"

#include <stdexcept>

#include <Engine/Module/GameObject/Interface/IGameObject.h>
#include <Engine/Module/Log/NanamiEngine_Module_Log.h>
#include <Engine/Module/Scene/GameObject/Helper/GameObject.h>
#include "Scripts/Core/Game/Game.h"
#include "Scripts/Core/Game/Scene/Main/Content/FirstTouchDownMainIsLand/FirstTouchDownMainIsLandScene.h"
#include "Scripts/Core/Game/Scene/Main/Content/MainIslandScene/MainIsLandScene.h"
#include "Scripts/Core/Game/Scene/Main/Group/Main_GameSceneGroup.h"
#include "Scripts/GamePlay/Ui/AssetUpdate/Presenter/AssetUpdatePresenter.h"
#include "Scripts/GamePlay/Sound/UiSoundBank.h"
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace GamePlay::Ui
{
    void SampleTitleScene::OnStart()
    {
        gameStartButton_->OnClick().Subscribe([this](NanamiEngine::Module::NanamiUi::MouseState)
        {
            OnGameStart();
        }).AddTo(this);
        gameExitButton_ ->OnClick().Subscribe([this](NanamiEngine::Module::NanamiUi::MouseState)
        {
        }).AddTo(this);
        gameStartButton_->OnHover().Subscribe([this](auto) { Sound::UiSoundBank::Play(uiSounds_, Sound::UiSe::Cursor); }).AddTo(this);
        gameExitButton_ ->OnHover().Subscribe([this](auto) { Sound::UiSoundBank::Play(uiSounds_, Sound::UiSe::Cursor); }).AddTo(this);

        const auto prefab = assetUpdatePrefab_.get();
        if (!prefab)
        {
            NanamiEngine::Module::LogWarning("[AssetUpdater] assetUpdatePrefab_ が未設定なので、配信の更新は確認しません");
            return;
        }

        if (const auto ui = NanamiEngine::Scene::GameObject::Instantiate(prefab, glm::vec3(0.0f, 0.0f, 0.0f)).lock())
        {
            assetUpdate_ = ui->Components().Catch<AssetUpdatePresenter>();
        }
    }

    void SampleTitleScene::OnGameStart()
    {
        // NOTE: 更新が済んでいなければ荷札を出し直す
        if (const auto assetUpdate = assetUpdate_.lock(); assetUpdate && !assetUpdate->TryStartGame())
            return;

        Sound::UiSoundBank::Play(uiSounds_, Sound::UiSe::GameStart);
        switch (GameCore::LoadGameProgression())
        {
        case GameCore::GameProgresion::FirstTouchDownMainIsLand:
            GameCore::Game::Instance().Scenes().RequestChangeScene(GameCore::Scene::Main::SceneType::FirstTouchDownMainIsLand);
            break;
        case GameCore::GameProgresion::MainIsland:
            GameCore::Game::Instance().Scenes().RequestChangeScene(GameCore::Scene::Main::SceneType::MainIsland);
            break;
        default:
            throw std::runtime_error("Gameの進行状況に応じたScene遷移が定義されていません。");
        }
    }

    void SampleTitleScene::OnDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("gameStartButton_", gameStartButton_);
        LibCore::ImGuiHelper::OnDrawInputField("gameExitButton_" , gameExitButton_);
        LibCore::ImGuiHelper::OnDrawInputField("assetUpdatePrefab_", assetUpdatePrefab_);
        LibCore::ImGuiHelper::OnDrawInputField("uiSounds_", uiSounds_);
    }
}

#pragma region SerializationMacro
ENGINE_REGISTER_COMPONENT(GamePlay::Ui::SampleTitleScene);
#pragma endregion
