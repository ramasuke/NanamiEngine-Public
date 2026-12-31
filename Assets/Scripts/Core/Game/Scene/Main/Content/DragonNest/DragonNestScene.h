#pragma once
#include <memory>

#include "Scripts/Core/Game/Scene/Main/Base/Main_GameSceneBase.h"
#include "Scripts/Core/Game/Scene/Main/Content/DragonNest/Context/DragonNestSceneContext.h"
#include <Packages/R4/R4.h>

namespace GameCore::Scene::GrassLand
{
    template<class TContext>
    class StageArrivalMovie;
}

namespace GameCore::Scene::Main
{
    // NOTE: SceneType::DragonNest の古竜の巣。嵐の目に浮かぶ竜の墓場
    class DragonNestScene final : public GameMainSceneBase<DragonNestSceneContext>
    {
    public:
        explicit DragonNestScene(
            const std::weak_ptr<DragonNestSceneContext>& context,
            GameSceneBaseContext baseContext);
        ~DragonNestScene() override;

    private:
        void OnInit() override;
        [[nodiscard]] std::vector<Sub::SceneType> SubScenes() const override;
        Coroutine::Task<EnterResult> OnEnterAsync(NanamiEngine::R4::CancellationToken token) override;
        void OnEntered() override;
        void Enter    () override;
        void DoExit() override;
        void OnDrawGui() override;
        void OnStageClear(Story::StoryFlag flag);

        std::weak_ptr<IPlayerAvatar> playerAvatar_;
        std::shared_ptr<GrassLand::StageArrivalMovie<DragonNestSceneContext>> arrivalMovie_;
        Story::StageClearWatcher stageClearWatcher_;
        // NOTE: このステージでボスを倒したか。抜けるときに体力を満タンにして保存する
        bool isStageCleared_ = false;
    };
}
