#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include "Engine/Core/Application/Window/LifeCycle/WindowLifeCycle.h"
#include "Engine/Core/Application/Window/Main/DrawGuiContext/MainWindowDrawGuiContext.h"

namespace NanamiEngine::Core::MainWindow
{
    class NANAMI_API IMainWindow
    {
    public:
        virtual ~IMainWindow() = default;
        virtual void OnUpdate() = 0;
        [[nodiscard]] virtual Application::WindowLifeCycle& LifeCycle() = 0;
        virtual void OnDrawGui(MainWindowDrawGuiContext context) = 0;
        virtual void OnSave() = 0;
    };
    
    template <typename T>
    concept MainWindowType = std::derived_from<T, NanamiEngine::Core::MainWindow::IMainWindow>;
}
