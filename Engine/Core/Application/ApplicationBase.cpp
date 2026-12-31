#include "ApplicationBase.h"

#include <algorithm>
#include <thread>

#include <EffekseerForDXLib.h>
#include "Engine/LibCore/DxLib/ShiftJis.h"
#include "Engine/Module/Network/Engine_Network_NetworkRunner.h"
#include "Engine/Module/Scene/GameObject/Helper/GameObject.h"
#include "Engine/Core/FileSystem/Directory/Directory.h"
#include "Engine/Module/Scene/GameObject/SceneGameObject/SceneGameObject.h"
#include "Engine/Core/Network/Object/PrefabRegistry/NetworkPrefabObjectRegistry.h"
#include "Engine/Core/Application/Window/Main/MainWindowBase.h"
#include "Engine/Core/Application/Window/Main/Game/GameWindow.h"
#include "Engine/Core/Object/Registry/ObjectRegistry.h"
#include "Engine/Core/Application/Configuration/ApplicationConfiguration.h"
#include "Engine/Core/Application/Configuration/AutoMcp/ApplicationConfiguration_AutoMcp.h"
#include "Engine/Core/Application/Configuration/Build/ApplicationConfiguration_Build.h"
#include "Engine/Core/Application/Configuration/CodeEditor/ApplicationConfiguration_CodeEditor.h"
#include "Engine/Core/Application/Configuration/DebugDraw/ApplicationConfiguration_DebugDraw.h"
#include "Engine/Core/Application/Configuration/GameWindow/ApplicationConfiguration_GameWindow.h"
#include "Engine/Core/Application/Configuration/Network/ApplicationConfiguration_Network.h"
#include "Engine/Core/Application/Configuration/Physics/ApplicationConfiguration_Physics.h"
#include "Engine/Core/Application/Display/WindowDisplayModeController.h"
#include "Engine/Core/Application/HotReload/GameModule.h"
#include "Engine/Core/Application/Time/Time.h"
#include "Engine/Core/Physics/Physics.h"
#include "Engine/Core/Application/LifeCycle/ApplicationLifeCycle.h"
#include "Engine/Core/Application/Window/Popup/Group/PopupWindowGroup.h"

namespace
{
    // NOTE: DxLib の非同期ロードスレッド数
    int ApplicationBaseAsyncLoadThreadNum()
    {
        constexpr unsigned int minThreadNum = 2;
        constexpr unsigned int maxThreadNum = 32;
        const unsigned int hardwareThreadNum = std::thread::hardware_concurrency();
        
        return static_cast<int>(std::clamp(hardwareThreadNum / 2, minThreadNum, maxThreadNum));
    }

    // NOTE: directory 以下の全アセットの Guid を集める
    void CollectAssetGuids(NanamiEngine::Core::FileSystem::Directory& directory, std::vector<::Guid>& outGuids)
    {
        for (auto& file : directory.Files())
        {
            if (file.GetContent())
                outGuids.push_back(file.GetContent()->GetGuid());
        }

        for (auto& child : directory.GetDirectories())
        {
            CollectAssetGuids(child, outGuids);
        }
    }
}

namespace NanamiEngine::Core::Application
{
    std::optional<Physics>             ApplicationBase::physics_         = std::optional<Core::Physics>();
    std::optional<FileSystem::Directory> ApplicationBase::assetsDirectory_ = std::nullopt;
    
    ApplicationBase::ApplicationBase()
    {
        Configuration::AppConfiguration::Load();
        Configuration::NetworkConfiguration::Load();
        Configuration::PhysicsConfiguration::Load();
        Configuration::DebugDrawConfiguration::Load();
        Configuration::GameWindowConfiguration::Load();
        Configuration::CodeEditorConfiguration::Load();
        Configuration::AutoMcpConfiguration::Load();
        Configuration::BuildConfiguration::Load();
        if constexpr (Configuration::APPLICATION_MODE == Configuration::ApplicationMode::Game)
        {
            SetMainWindowText(LibCore::Dxlib::Utf8ToShiftJis(Configuration::BuildConfiguration::ProductName()).c_str());
        }
        SetDoubleStartValidFlag(true          );
        Display::WindowDisplayModeController::ApplyBeforeInit();
        SetGraphMode           (Configuration::AppConfiguration::GetWindowWidth(), Configuration::AppConfiguration::GetWindowHeight(), Configuration::AppConfiguration::GetWindowColorScale());
        SetUseDirect3DVersion  (DX_DIRECT3D_11);
        SetZBufferBitDepth     (Configuration::AppConfiguration::GetZBufferBitDepth());
        SetUseZBuffer3D        (TRUE          );
        SetWriteZBuffer3D      (TRUE          );
        SetUseIMEFlag          (TRUE          );
        SetAlwaysRunFlag       (Configuration::AppConfiguration::GetAlwaysRun() ? TRUE : FALSE);
        SetASyncLoadThreadNum  (ApplicationBaseAsyncLoadThreadNum());
        DxLib_Init             (              );
        Display::WindowDisplayModeController::ApplyAfterInit();
        SetDrawScreen          (DX_SCREEN_BACK);

        SetUseASyncLoadFlag(true);
        assetsDirectory_.emplace(Configuration::AppConfiguration::GetAssetsDirectoryPath());

        SetUseSetDrawScreenSettingReset(false);
        MainWindows_().MakeWindow<MainWindow::GameWindow>();
        OnChangeWindow<MainWindow::GameWindow>();

        const auto initScene = std::make_shared<Scene::Scene>(Configuration::BuildConfiguration::StartScenePath());
        MainWindows().Catch<MainWindow::GameWindow>()->AddContent     (initScene);
        MainWindows().Catch<MainWindow::GameWindow>()->ChangeMainScene(initScene);

        physics_.emplace();
        Physics().Initialize();

        Effekseer_Init(Configuration::AppConfiguration::GetParticleMax());
        SetChangeScreenModeGraphicsSystemResetFlag(FALSE);
        Effekseer_SetGraphicsDeviceLostCallbackFunctions();
    }

    void ApplicationBase::Run()
    {
        while (ProcessMessage() >= 0)
        {
            ClearDrawScreen();
            Time::Update();
            OnFrame();
            ScreenFlip();
            Display::WindowDisplayModeController::OnFrameEnd();
            // NOTE: ゲーム DLL の差し替えは、どのシーン・ウィンドウも触っていないフレームの切れ目で行う
            if constexpr (Configuration::APPLICATION_MODE == Configuration::ApplicationMode::Editor)
                HotReload::GameModule::Instance().OnFrameEnd();
        }
    }

    void ApplicationBase::ReleaseAssetsDirectory()
    {
        std::vector<::Guid> oldAssetGuids;
        if (assetsDirectory_)
        {
            CollectAssetGuids(assetsDirectory_.value(), oldAssetGuids);
        }
        
        assetsDirectory_.reset();
        for (const auto& guid : oldAssetGuids)
        {
            ObjectRegistry_().RemoveIfExpired(guid);
        }
    }
    
    void ApplicationBase::RequestClose()
    {
        PostMessageW(GetMainWindowHandle(), WM_CLOSE, 0, 0);
    }

    void ApplicationBase::OnChangeWindow(const std::shared_ptr<MainWindow::IMainWindow>& window)
    {
        CurrentMainWindow() = window;
    }
    
    std::shared_ptr<MainWindow::IMainWindow>& ApplicationBase::
    CurrentMainWindow()
    {
        static std::shared_ptr<MainWindow::IMainWindow> currentMainWindow = nullptr;
        return currentMainWindow;
    }
    
    MainWindow::MainWindowGroup& ApplicationBase::MainWindows_()
    {
        static MainWindow::MainWindowGroup mainWindows;
        return mainWindows;
    }
    
    PopupWindow::PopupWindowGroup& ApplicationBase::PopupWindows_()
    {
        static PopupWindow::PopupWindowGroup popupWindows;
        return popupWindows;
    }
    
    FileSystem::Directory& ApplicationBase::AssetsDirectory_()
    {
        return assetsDirectory_.value();
    }

    void ApplicationBase::ResetAssetsDirectory()
    {
        std::vector<::Guid> oldAssetGuids;
        if (assetsDirectory_)
            CollectAssetGuids(assetsDirectory_.value(), oldAssetGuids);

        // NOTE: emplace で古いアセットが破棄されてから新しいアセットが登録される
        assetsDirectory_.emplace(Configuration::AppConfiguration::GetAssetsDirectoryPath());
        for (const auto& guid : oldAssetGuids)
        {
            ObjectRegistry_().RemoveIfExpired(guid);
        }
    }
    
    ApplicationLifeCycle& ApplicationBase::ApplicationLifeCycle_()
    {
        static auto applicationLifeCycle = Application::ApplicationLifeCycle();
        return applicationLifeCycle;
    }
    
    FileSystem::ObjectRegistry& ApplicationBase::ObjectRegistry_()
    {
        static FileSystem::ObjectRegistry assetRegistry;
        return assetRegistry;
    }

    Network::PrefabObjectRegistry& ApplicationBase::NetworkPrefabObjectRegistry()
    {
        static Network::PrefabObjectRegistry networkPrefabRegistry;
        return networkPrefabRegistry;
    }

    Physics& ApplicationBase::Physics()
    {
        return physics_.value();
    }

    void ApplicationBase::ResetPhysics()
    {
        physics_.emplace();
        physics_->Initialize();
    }

    std::shared_ptr<MainWindow::GameWindow> ApplicationBase::GameWindow()
    {
        static std::shared_ptr<MainWindow::GameWindow> gameWindow = MainWindows().Catch<MainWindow::GameWindow>();;
        return gameWindow;
    }
}