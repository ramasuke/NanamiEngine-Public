#include "ConfigToolbarWidget.h"

#include <string>

#include <imgui.h>
#include "Engine/Core/Application/Window/Toolbar/Widget/EditorToolbarWidgetRegistry.h"
#include "Engine/Core/Application/ApplicationBase.h"
#include "Engine/Core/Application/Configuration/ApplicationConfiguration.h"
#include "Engine/Core/Application/Configuration/AutoMcp/ApplicationConfiguration_AutoMcp.h"
#include "Engine/Core/Application/Configuration/CodeEditor/ApplicationConfiguration_CodeEditor.h"
#include "Engine/Core/Application/Configuration/DebugDraw/ApplicationConfiguration_DebugDraw.h"
#include "Engine/Core/Application/Configuration/GameWindow/ApplicationConfiguration_GameWindow.h"
#include "Engine/Core/Application/Configuration/Network/ApplicationConfiguration_Network.h"
#include "Engine/Core/Application/Configuration/Physics/ApplicationConfiguration_Physics.h"
#include "Engine/Module/Exception/Engine_Module_Exception.h"
#include "Engine/Module/Log/NanamiEngine_Module_Log.h"

namespace NanamiEngine::Core::Toolbar
{
    void ConfigToolbarWidget::OnDraw(EditorToolbarWidgetContext&)
    {
        if (ImGui::Button("Config"))
        {
            ImGui::OpenPopup("ConfigWindow");
        }

        if (ImGui::BeginPopup("ConfigWindow"))
        {
            if (ImGui::BeginTabBar("ConfigTabs"))
            {
                if (ImGui::BeginTabItem("Application"))
                {
                    if (ImGui::Button("Reload Assets"))
                    {
                        try
                        {
                            Application::ApplicationBase::ResetAssetsDirectory();
                        }
                        catch (const Module::Exception::NanamiException& exception)
                        {
                            Module::LogError("EditorToolbar: アセットの再読み込みに失敗しました: " + std::string(exception.what()));
                        }
                    }
                    Application::Configuration::AppConfiguration::DrawConfigGUI();
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem("Network"))
                {
                    Application::Configuration::NetworkConfiguration::DrawConfigGUI();
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem("Physics"))
                {
                    Application::Configuration::PhysicsConfiguration::DrawConfigGUI();
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem("Debug Draw"))
                {
                    Application::Configuration::DebugDrawConfiguration::DrawConfigGUI();
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem("Game Window"))
                {
                    Application::Configuration::GameWindowConfiguration::DrawConfigGUI();
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem("Code Editor"))
                {
                    Application::Configuration::CodeEditorConfiguration::DrawConfigGUI();
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem("AutoMCP"))
                {
                    Application::Configuration::AutoMcpConfiguration::DrawConfigGUI();
                    ImGui::EndTabItem();
                }
                ImGui::EndTabBar();
            }
            ImGui::EndPopup();
        }
    }

    REGISTER_EDITOR_TOOLBAR_WIDGET(ConfigToolbarWidget, 100)
}
