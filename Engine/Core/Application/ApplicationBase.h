#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include <memory>
#include <optional>
#include "Engine/Core/Application/Window/Main/Group/MainWindowGroup.h"

namespace NanamiEngine::Core::Network
{
    class PrefabObjectRegistry;
}

namespace NanamiEngine::Core::Application
{
    class ApplicationLifeCycle;
}

namespace NanamiEngine::Core::PopupWindow
{
    class PopupWindowGroup;
}

namespace NanamiEngine::Core
{
    class Physics;
}

namespace NanamiEngine::Core::MainWindow
{
    class GameWindow;
}

namespace NanamiEngine::Core::FileSystem
{
    class ObjectRegistry;
}

namespace NanamiEngine::Core::FileSystem
{
    class Directory;
}

namespace NanamiEngine::Core::Application
{
    class NANAMI_API ApplicationBase
    {
    public:
        ApplicationBase();
        virtual ~ApplicationBase() = default;
        // NOTE: メインループ。フレーム共通処理を行う
        void Run();
        virtual void OnExit() = 0;
        template <MainWindow::MainWindowType T>
        static void OnChangeWindow();
        static void OnChangeWindow(const std::shared_ptr<MainWindow::IMainWindow>& window);

        static MainWindow ::MainWindowGroup                  & MainWindows         () { return MainWindows_         (); }
        static PopupWindow::PopupWindowGroup                 & PopupWindows        () { return PopupWindows_        (); }
        static const std::shared_ptr<MainWindow::IMainWindow>& GetMainWindow       () { return CurrentMainWindow    (); }
        static FileSystem::Directory                         & AssetsDirectory     () { return AssetsDirectory_     (); }
        static ApplicationLifeCycle                          & ApplicationLifeCycle() { return ApplicationLifeCycle_(); }
        static FileSystem::ObjectRegistry                    & ObjectRegistry      () { return ObjectRegistry_      (); }
        static Physics                                       & Physics             ();
        static void                                            ResetPhysics        ();
        static void                                            ResetAssetsDirectory();
        static void                                            ReleaseAssetsDirectory();
        static std::shared_ptr<MainWindow::GameWindow>         GameWindow          ();
        static Network::PrefabObjectRegistry                 & NetworkPrefabObjectRegistry();
        // NOTE: メインウィンドウに WM_CLOSE を送って終了する
        static void                                            RequestClose();
        
    protected:
        // NOTE: 1フレーム分のアプリ固有処理
        virtual void OnFrame() = 0;

        static std::shared_ptr<MainWindow::IMainWindow>& CurrentMainWindow    ();
        static MainWindow::MainWindowGroup             & MainWindows_         ();
        static PopupWindow::PopupWindowGroup           & PopupWindows_        ();
        static FileSystem::Directory                   & AssetsDirectory_     ();
        static Application::ApplicationLifeCycle       & ApplicationLifeCycle_();
        static FileSystem::ObjectRegistry              & ObjectRegistry_      ();

        static std::optional<Core::Physics>          physics_;
        static std::optional<FileSystem::Directory>  assetsDirectory_;
    };

    template <MainWindow::MainWindowType T>
    void ApplicationBase::OnChangeWindow()
    {
        CurrentMainWindow() = MainWindows_().Catch<T>();
    }
}
