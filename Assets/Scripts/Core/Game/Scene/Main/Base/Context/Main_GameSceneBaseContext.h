#pragma once
#include <functional>
#include <memory>

#include "Scripts/Core/Game/MainProgression/MainProgression.h"
#include "Scripts/GamePlay/Ui/Loading/Ui_LoadingScreen.h"
#include "Scripts/Core/Game/Scene/Main/Transition/Main_SceneTransitionOptions.h"
#include "Scripts/Core/Game/Scene/Main/Type/MainSceneType.h"

namespace GameCore::Scene::Sub
{
    class IGameSceneStack;
}

namespace GameCore::Scene::Main
{
    class GameSceneBaseContext final
    {
    public:
        using RequestChangeSceneFunc = std::function<void(SceneType, SceneTransitionOptions)>;

        GameSceneBaseContext(
            const std::shared_ptr<Sub::IGameSceneStack>& subSceneStack,
            const std::shared_ptr<GamePlay::Ui::LoadingScreenUi>& loadingScreen,
            RequestChangeSceneFunc requestChangeScene);

        [[nodiscard]] Sub::IGameSceneStack& SubSceneStack() const { return *subSceneStack_; }
        [[nodiscard]] GamePlay::Ui::LoadingScreenUi& LoadingScreen() const { return *loadingScreen_; }
        void ClearSubScenes() const;
        // NOTE: シーン自身が別のシーンへ逃がすときに遷移を頼む
        void RequestChangeScene(const SceneType type, const SceneTransitionOptions options = {}) const { requestChangeScene_(type, options); }
        
    private:
        const std::shared_ptr<Sub::IGameSceneStack> subSceneStack_;
        const std::shared_ptr<GamePlay::Ui::LoadingScreenUi> loadingScreen_;
        RequestChangeSceneFunc requestChangeScene_;
    };
}
