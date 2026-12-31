#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include "Engine/Core/Application/Window/Main/MainWindowBase.h"
#include "Engine/Core/Application/Editor/Camera/Free/Editor3DCamera.h"
#include "Engine/Module/GameObject/PrefabGameObject/PrefabGameObject.h"
#include "Engine/Core/Application/Window/Main/Factory/MainWindowFactory.h"
#include "Engine/Module/Scene/Scene.h"

namespace NanamiEngine::Core::MainWindow
{
    class NANAMI_API PrefabViewWindow final : public virtual MainWindowBase<Module::GameObject::PrefabGameObject>
    {
    public:
        PrefabViewWindow();

    private:
        void OnUpdate()     override;
        void OnDrawGui(MainWindowDrawGuiContext context)    override;
        void OnDrawAddChildGameObjectButton() const;
        void OnSave()       override;

        Module::Component::Editor3DCamera camera_;
        char prefabSearchBuffer_[128] = {};
    };

    REGISTER_MAIN_WINDOW(PrefabViewWindow, "Scene")
}
