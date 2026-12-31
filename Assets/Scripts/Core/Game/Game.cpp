#include "Game.h"

#include "Scripts/Core/Game/Scene/Main/Content/FirstTouchDownMainIsLand/FirstTouchDownMainIsLandScene.h"
#include "Scripts/Core/Game/Scene/Main/Content/MainIslandScene/MainIsLandScene.h"
#include "Scripts/Core/Game/Scene/Main/Group/Main_GameSceneGroup.h"
#include "Scripts/Core/Game/Scene/Main/Content/Title/TitleScene.h"
#include "Scripts/Core/Game/Scene/Sub/Context/Sub_SceneContextBase.h"
#include "Scripts/Core/Game/Scene/Sub/Group/Sub_GameSceneGroup.h"
#include "Scripts/Core/Game/Story/Story_StoryProgress.h"
#include "Scripts/Core/Game/Settings/GameSettings.h"
#include "Scripts/GamePlay/Sound/SoundPlayer.h"
#include <Engine/Core/Application/ApplicationBase.h>
#include <Engine/Core/Application/Window/Main/Game/GameWindow.h>
#include <Engine/Module/Log/NanamiEngine_Module_Log.h>
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>
#include <Packages/ControlLock/ControlLock.h>
#if NANAMI_DEBUG_SHEET_ENABLED
#include <limits>

#include <Packages/DebugSheet/DebugSheet.h>
#include "Scripts/GamePlay/Debug/DebugSheet/HealthCheat.h"
#include "Scripts/GamePlay/Debug/DebugSheet/SaveDataReset.h"
#endif

namespace GameCore
{
    Game* Game::instance_ = nullptr;
    
    Game::Game()
        : mainScenarioProgression_(std::make_shared<GameProgresion>(GameProgresion::FirstTouchDownMainIsLand))
    {
    }
    
    Game::~Game()
    {
        if (instance_ == this)
        {
            instance_ = nullptr;
        }
    }
    
    Scene::Sub::GameSceneGroup& Game::SubScenes() const
    {
        return *subSceneGroup_;
    }

    void Game::InitMainSceneGroup()
    {
        sceneGroup_ = std::make_unique<Scene::Main::GameSceneGroup>(
            sceneContexts_->Components().Catches<Scene::SceneContextBase>(),
            subSceneGroup_,
            loadingScreen_);
        
        sceneGroup_->RequestChangeScene(Scene::Main::SceneType::Title);
    }

    void Game::InitSubSceneGroup()
    {
        auto sceneContexts = subSceneContexts_->Components().Catches<Scene::Sub::SceneContextBase>();
        subSceneGroup_ = std::make_shared<Scene::Sub::GameSceneGroup>(sceneContexts);
    }

    void Game::InitStageLoadingScene()
    {
        // NOTE: メインシーンの入れ替えを跨いで出し続けるのでウィンドウに直接置く
        const auto scene = stageLoadingSceneFile_->LoadScene();
        NanamiEngine::Core::Application::ApplicationBase::GameWindow()->AddContent(scene);
        stageLoadingScene_ = scene;

        scene->ForEachGameObject([this](const std::shared_ptr<NanamiEngine::Module::GameObject::IGameObject>& gameObject)
        {
            if (loadingScreen_)
                return;

            loadingScreen_ = gameObject->Components().Catch<GamePlay::Ui::LoadingScreenUi>().lock();
        });

        if (!loadingScreen_)
        {
            NanamiEngine::Module::LogError(
                "Game: StageLoadingScene に LoadingScreenUi が見つかりませんでした: " + scene->Name());
        }
    }

    void Game::InitGameOverScene()
    {
        if (!gameOverSceneFile_)
        {
            NanamiEngine::Module::LogError("Game: gameOverSceneFile_ が設定されていないため、ゲームオーバー画面を出せません");
            return;
        }

        // NOTE: ロード画面と同じく、メインシーンの入れ替えを跨いで残す
        const auto scene = gameOverSceneFile_->LoadScene();
        NanamiEngine::Core::Application::ApplicationBase::GameWindow()->AddContent(scene);
        gameOverScene_ = scene;
    }

    void Game::OnAwake()
    {
        // NOTE: 保存してある音量を最初の音が鳴る前に反映する
        (void)GameSettings::GetInstance();

        InitStageLoadingScene();
        InitGameOverScene();
        InitSubSceneGroup();
        InitMainSceneGroup();
    }
    
    void Game::OnUpdate()
    {
        sceneGroup_->Update();
        
#if NANAMI_DEBUG_SHEET_ENABLED
        GamePlay::Debug::SaveDataReset::Update();
        GamePlay::Debug::HealthCheat::Update();
#endif
    }

#if NANAMI_DEBUG_SHEET_ENABLED
    void Game::OnUserInterfaceRender()
    {
        // NOTE: プレイ中以外は Sheet 側が開かないので、ここでは判定しない
        auto& debugSheet = NanamiEngine::DebugSheet::Sheet::Instance();
        debugSheet.Update();
        debugSheet.Render();
    }

    int Game::GetRenderOrder() const
    {
        return std::numeric_limits<int>::max();
    }
#endif

    void Game::OnDestroy()
    {
        // NOTE: SoundPlayer が先に破棄されていれば、そちらの OnDestroy で止まっている
        GamePlay::Sound::SoundPlayer::StopAllBgm();

        // NOTE: End / ホットリロードでセーブが走らないよう Dispose で外す
        if (sceneGroup_)
            sceneGroup_->Dispose();
        if (subSceneGroup_)
            subSceneGroup_->Clear();

        const auto gameWindow = NanamiEngine::Core::Application::ApplicationBase::GameWindow();
        gameWindow->RemoveContent(stageLoadingScene_.lock());
        gameWindow->RemoveContent(gameOverScene_.lock());

        sceneGroup_.reset();
        subSceneGroup_.reset();
        loadingScreen_.reset();

        NanamiEngine::ControlLock::Service::Instance().Clear();

        if (instance_ == this)
        {
            instance_ = nullptr;
        }
    }
    
    void Game::OnDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("sceneContexts_", sceneContexts_);
        LibCore::ImGuiHelper::OnDrawInputField("sceneGroup_"   , sceneGroup_   );
        
        if (ImGui::Button("ChangeTitleScene"))
        {
            sceneGroup_->RequestChangeScene(Scene::Main::SceneType::Title);
        }
        if (ImGui::Button("ChangeFirstTouchDownMainIsLandScene"))
        {
            sceneGroup_->RequestChangeScene(Scene::Main::SceneType::FirstTouchDownMainIsLand);
        }
        if (ImGui::Button("ChangeMainIsLandScene"))
        {
            sceneGroup_->RequestChangeScene(Scene::Main::SceneType::MainIsland);
        }
        if (ImGui::Button("ChangeGrassLandScene"))
        {
            sceneGroup_->RequestChangeScene(Scene::Main::SceneType::GrassLand);
        }

        LibCore::ImGuiHelper::OnDrawInputField("subSceneGroup_"      , subSceneGroup_   );
        LibCore::ImGuiHelper::OnDrawInputField("subSceneContexts_"   , subSceneContexts_);
        LibCore::ImGuiHelper::OnDrawInputField("stageLoadingSceneFile_", stageLoadingSceneFile_);
        LibCore::ImGuiHelper::OnDrawInputField("gameOverSceneFile_", gameOverSceneFile_);

        Story::StoryProgress::Instance().OnDrawGui();
    }
}

#pragma region SerializationMacro
ENGINE_REGISTER_COMPONENT(GameCore::Game);
NANAMI_REGISTER_POLYMORPHIC_RELATION(NanamiEngine::Module::LifeCycleCallback::IAwakable, GameCore::Game);
#pragma endregion
