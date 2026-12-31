#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include "Engine/Core/Application/Window/Main/MainWindowBase.h"
#include "Engine/Module/AnimationTree/AnimationTree.h"
#include "Engine/Core/Application/Window/Main/Factory/MainWindowFactory.h"

namespace NanamiEngine::Core::MainWindow
{
    class NANAMI_API AnimatorWindow final : public MainWindowBase<Module::AnimationTree::AnimationTree>
    {   
    public:
        explicit AnimatorWindow();
        
    private:
        void OnSave() override;
        void OnDrawGui(MainWindowDrawGuiContext context) override;
        void OnUpdate() override;
    };
    
    REGISTER_MAIN_WINDOW(AnimatorWindow, "Animation")
}
