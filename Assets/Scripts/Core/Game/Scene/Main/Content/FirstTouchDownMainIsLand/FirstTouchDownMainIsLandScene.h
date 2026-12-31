#pragma once
#include "Scripts/Core/Game/Scene/Main/Base/Main_GameSceneBase.h"
#include "Scripts/Core/Game/Scene/Main/Content/FirstTouchDownMainIsLand/Context/FirstTouchDownMainIsLandSceneContext.h"

namespace GameCore::Scene::FirstTouchDownMainIsLand
{
    class AboardAirShipMovie;
}

namespace GameCore::Scene::Main
{
    class FirstTouchDownMainIsLandScene final : public GameMainSceneBase<FirstTouchDownMainIsLandSceneContext>
    {
    public:
        explicit FirstTouchDownMainIsLandScene(const std::weak_ptr<FirstTouchDownMainIsLandSceneContext>& context, GameSceneBaseContext baseContext);
        ~FirstTouchDownMainIsLandScene() override;
        
    private:
        [[nodiscard]] std::vector<Sub::SceneType> SubScenes() const override;
        void OnInit() override;
        Coroutine::Task<EnterResult> OnEnterAsync(NanamiEngine::R4::CancellationToken token) override;
        void OnEntered() override {}
        void Enter    () override;
        void DoExit() override;
        void OnDrawGui() override;

        // NOTE: 導入が読めなければタイトルへ戻す
        [[nodiscard]] std::optional<SceneType> FallbackSceneOnFailure() const override { return SceneType::Title; }

        std::weak_ptr<IPlayerAvatar> playerAvatar_;
        std::shared_ptr<FirstTouchDownMainIsLand::AboardAirShipMovie> aboardAirShipMovie_;
        std::weak_ptr<NanamiEngine::Module::GameObject::IGameObject> playerStatusPresenter_;
        bool isRetry_ = false;
    };
}
