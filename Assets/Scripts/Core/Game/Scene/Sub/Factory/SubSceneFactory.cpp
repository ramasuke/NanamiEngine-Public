#include "SubSceneFactory.h"
#include <cassert>
#include <memory>

#include "Scripts/Core/Game/Scene/Sub/Content/ChattingUI/ChattingUIScene.h"
#include "Scripts/Core/Game/Scene/Sub/Content/ChattingUI/Context/ChattingUISceneContext.h"
#include "Scripts/Core/Game/Scene/Sub/Content/OtherPlayerStatusUI/OtherPlayerStatusUIScene.h"
#include "Scripts/Core/Game/Scene/Sub/Content/OtherPlayerStatusUI/Context/OtherPlayerStatusUiSceneContext.h"
#include "Scripts/Core/Game/Scene/Sub/Content/StageReturnUI/StageReturnUiScene.h"
#include "Scripts/Core/Game/Scene/Sub/Content/StageReturnUI/Context/StageReturnUiSceneContext.h"

namespace GameCore::Scene::Sub
{
    SceneFactory::SceneFactory(std::vector<std::weak_ptr<SceneContextBase>> contexts)
        : contexts_(std::move(contexts))
    {
        Register(SceneType::ChattingUI,
            [this]
            {
                return std::make_shared<ChattingUIScene>(CatchContext<ChattingUISceneContext>());
            });
        Register(SceneType::OtherPlayerStatus,
            [this]
            {
                return std::make_shared<OtherPlayerStatusUiScene>(CatchContext<OtherPlayerStatusUiSceneContext>());
            });
        Register(SceneType::StageReturn,
            [this]
            {
                return std::make_shared<StageReturnUiScene>(CatchContext<StageReturnUiSceneContext>());
            });
    }
    
    void SceneFactory::Register(const SceneType& type, Creator creator)
    {
        creators_[type] = std::move(creator);
    }

    std::shared_ptr<IGameScene> SceneFactory::Create(const SceneType& type) const
    {
        const auto it = creators_.find(type);
        assert(it != creators_.end() && "Scene not registered");

        return it->second();
    }
}
