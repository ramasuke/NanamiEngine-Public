#pragma once
#include <memory>

#include "Scripts/Core/Game/Scene/Main/Base/Main_GameSceneBase.h"
#include "Scripts/Core/Game/Scene/Main/Content/DrySand/Context/DrySandSceneContext.h"
#include <Packages/R4/R4.h>

namespace GameCore::Scene::GrassLand
{
    template<class TContext>
    class StageArrivalMovie;
}

namespace GameCore::Scene::Main
{
    // NOTE: SceneType::Desert の砂漠地帯。オアシスの隊商と、砂に沈んだ城塞の骸竜
    class DrySandScene final : public GameMainSceneBase<DrySandSceneContext>
    {
    public:
        explicit DrySandScene(
            const std::weak_ptr<DrySandSceneContext>& context,
            GameSceneBaseContext baseContext);
        ~DrySandScene() override;

    private:
        void OnInit() override;
        [[nodiscard]] std::vector<Sub::SceneType> SubScenes() const override;
        Coroutine::Task<EnterResult> OnEnterAsync(NanamiEngine::R4::CancellationToken token) override;
        void OnEntered() override;
        void Enter    () override;
        void DoExit() override;
        void OnDrawGui() override;
        // NOTE: 骸竜を倒したら、神殿前の広場の光の浮遊石が空へ飛び去る
        void OnStageClear(Story::StoryFlag flag);

        std::weak_ptr<IPlayerAvatar> playerAvatar_;
        std::shared_ptr<GrassLand::StageArrivalMovie<DrySandSceneContext>> arrivalMovie_;
        Story::StageClearWatcher stageClearWatcher_;
        // NOTE: このステージでボスを倒したか。抜けるときに体力を満タンにして保存する
        bool isStageCleared_ = false;
    };
}
