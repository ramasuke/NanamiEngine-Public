#include "ChattingUIScene.h"

#include "Scripts/Core/Game/Scene/Sub/Content/ChattingUI/Context/ChattingUISceneContext.h"

namespace GameCore::Scene::Sub
{
    ChattingUIScene::ChattingUIScene(const std::shared_ptr<ChattingUISceneContext>& sceneContext)
        : GameSceneBase(sceneContext)
    {
        
    }

    void ChattingUIScene::DoInit()
    {
        scene_ = LoadScene();
        Context().Initialize();
    }

    void ChattingUIScene::DoDispose()
    {
        NanamiEngine::Core::Application::ApplicationBase::GameWindow()->RemoveContent(scene_.lock());   
    }

    void ChattingUIScene::DoDrawGui()
    {
        
    }
}
