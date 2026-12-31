#include "Main_GameSceneGroup.h"

#include <Engine/Core/Application/ApplicationBase.h>
#include <Engine/Core/Application/Time/Time.h>
#include <Engine/Core/Application/Window/Main/Game/GameWindow.h>
#include <Engine/Module/Exception/Engine_Module_Exception.h>
#include <Engine/Module/Log/NanamiEngine_Module_Log.h>
#include <cassert>
#include <exception>
#include <stdexcept>
#include <utility>
#include "Scripts/Core/Game/Scene/Main/Content/FirstTouchDownMainIsLand/FirstTouchDownMainIsLandScene.h"
#include "Scripts/Core/Game/Scene/Main/Content/DragonNest/DragonNestScene.h"
#include "Scripts/Core/Game/Scene/Main/Content/DrySand/DrySandScene.h"
#include "Scripts/Core/Game/Scene/Main/Content/GrassLand/GrassLandScene.h"
#include "Scripts/Core/Game/Scene/Main/Content/MainIslandScene/MainIsLandScene.h"
#include "Scripts/Core/Game/Scene/Main/Content/Title/TitleScene.h"

namespace GameCore::Scene::Main
{
    GameSceneGroup::GameSceneGroup(
        std::vector<std::weak_ptr<SceneContextBase>> sceneContexts,
        const std::shared_ptr<Sub::IGameSceneStack>& subSceneStack,
        const std::shared_ptr<GamePlay::Ui::LoadingScreenUi>& loadingScreen)
        : sceneContexts_(std::move(sceneContexts))
        , loadingScreen_(loadingScreen)
    {
        const auto baseContext = GameSceneBaseContext(subSceneStack, loadingScreen,
            [this](const SceneType type, const SceneTransitionOptions options) { RequestChangeScene(type, options); });

        AddScene(SceneType::Title, std::make_shared<TitleScene>(
            CatchContext<TitleSceneContext>(), baseContext));

        AddScene(SceneType::FirstTouchDownMainIsLand, std::make_shared<FirstTouchDownMainIsLandScene>(
            CatchContext<FirstTouchDownMainIsLandSceneContext>(), baseContext));

        AddScene(SceneType::MainIsland, std::make_shared<MainIslandScene>(
            CatchContext<MainIslandSceneContext>(), baseContext));

        // NOTE: 草原の context は本編とイベント用のステージで2つあるため分岐
        for (const auto type : { SceneType::GrassLand, SceneType::GrassLandEvent })
        {
            const auto context = CatchContext<GrassLandSceneContext>(
                [type](const GrassLandSceneContext& c) { return c.SceneType() == type; });
            if (context)
                AddScene(type, std::make_shared<GrassLandScene>(context, baseContext));
        }

        AddScene(SceneType::Desert, std::make_shared<DrySandScene>(
            CatchContext<DrySandSceneContext>(), baseContext));

        AddScene(SceneType::DragonNest, std::make_shared<DragonNestScene>(
            CatchContext<DragonNestSceneContext>(), baseContext));
    }

    void GameSceneGroup::Update()
    {
        // NOTE: 覆っている途中・入場待ちの途中に来た要求は、行き先を差し替えて覆い直す
        if (pendingRequest_)
            BeginCovering();

        if (phase_ == Phase::Covering)
        {
            if (loadingScreen_ && !loadingScreen_->IsCoverOpaque())
                return;

            const auto request = *std::exchange(coveringRequest_, std::nullopt);
            SwitchScene(request);
            return;
        }

        if (phase_ == Phase::Entering)
        {
            const auto current = currentScene_.lock();
            if (current && !current->IsEntered())
                return;

            if (loadingScreen_)
                loadingScreen_->BeginHide();
            
            phase_ = Phase::Idle;
        }
    }

    void GameSceneGroup::OnDrawGui()
    {
        for (const auto& scene : scenes_ | std::views::values)
        {
            scene->OnDrawGui();
        }
    }

    void GameSceneGroup::RequestChangeScene(const SceneType type, const SceneTransitionOptions options)
    {
        assert(scenes_.contains(type) && "Scene not registered");

        // NOTE: 同じフレームに複数来たら最後の 1 件だけを通す。途中の行き先を読み込んでも捨てるだけになる
        pendingRequest_ = ChangeRequest{ type, options };
    }

    void GameSceneGroup::Dispose()
    {
        const auto gameWindow = NanamiEngine::Core::Application::ApplicationBase::GameWindow();
        if (gameWindow->IsSceneLoading())
            gameWindow->CancelSceneLoad();

        if (const auto current = currentScene_.lock())
            current->Dispose();

        currentScene_.reset();
        currentSceneType_.reset();
        pendingRequest_.reset();
        coveringRequest_.reset();
        phase_ = Phase::Idle;
    }

    std::shared_ptr<SceneContextBase> GameSceneGroup::CurrentContext() const
    {
        if (HasPendingChange())
            return nullptr;

        const auto current = currentScene_.lock();
        if (!current || !current->IsEntered())
            return nullptr;

        return current->BaseContext();
    }

    void GameSceneGroup::BeginCovering()
    {
        coveringRequest_ = std::exchange(pendingRequest_, std::nullopt);
        if (loadingScreen_)
            loadingScreen_->Show(currentSceneType_, coveringRequest_->type, coveringRequest_->options);

        phase_ = Phase::Covering;
    }

    void GameSceneGroup::SwitchScene(const ChangeRequest& request)
    {
        // WARNING: 切り替え直後のフレームを飛ばさないと物理でエラーが出る
        NanamiEngine::Time::SkipNextFrame();
        NanamiEngine::Time::SkipNextFrame();

        const auto gameWindow = NanamiEngine::Core::Application::ApplicationBase::GameWindow();
        if (gameWindow->IsSceneLoading())
            gameWindow->CancelSceneLoad();

        transitionOptions_ = request.options;

        if (const auto current = currentScene_.lock())
        {
            current->Exit();
        }

        const auto& next = scenes_.at(request.type);
        currentScene_     = next;
        currentSceneType_ = request.type;
        phase_            = Phase::Entering;
        try
        {
            next->Init();
            next->Enter();
        }
        catch (const std::exception& exception)
        {
            NanamiEngine::Module::LogError("GameSceneGroup: シーン遷移に失敗しました: " + std::string(exception.what()));
            currentScene_.reset();
        }
    }

    void GameSceneGroup::AddScene(const SceneType type, std::shared_ptr<IGameScene> scene)
    {
        scenes_[type] = std::move(scene);
    }
}
