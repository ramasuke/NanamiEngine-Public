#include "PrefabViewWindow.h"

#include <algorithm>
#include <cctype>
#include <ranges>
#include <string>
#include <string_view>

#include "Engine/Module/Scene/GameObject/SceneGameObject/SceneGameObject.h"

namespace
{
    bool ContainsCaseInsensitive(const std::string_view haystack, const std::string_view needle)
    {
        if (needle.empty())
            return true;

        const auto equalsIgnoreCase = [](const char lhs, const char rhs)
        {
            return std::tolower(static_cast<unsigned char>(lhs)) ==
                   std::tolower(static_cast<unsigned char>(rhs));
        };

        return !std::ranges::search(haystack, needle, equalsIgnoreCase).empty();
    }
}

NanamiEngine::Core::MainWindow::PrefabViewWindow::PrefabViewWindow()
    : MainWindowBase(false)
{
    
}

void NanamiEngine::Core::MainWindow::PrefabViewWindow::OnUpdate()
{
    LifeCycle().OnUpdateForEditor();
    camera_.OnUpdate();
}

void NanamiEngine::Core::MainWindow::PrefabViewWindow::OnDrawGui(MainWindowDrawGuiContext context)
{
    ImGui::Begin("Prefab");
    OnDrawAddChildGameObjectButton();

    {
        const bool hasSearchText = prefabSearchBuffer_[0] != '\0';
        ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x - (hasSearchText ? 55.0f : 0.0f));
        ImGui::InputTextWithHint("##PrefabSearch", "Search...", prefabSearchBuffer_, sizeof(prefabSearchBuffer_));
        if (hasSearchText)
        {
            ImGui::SameLine();
            if (ImGui::SmallButton("Clear##PrefabSearch"))
            {
                prefabSearchBuffer_[0] = '\0';
            }
        }
    }
    const std::string prefabSearchText = prefabSearchBuffer_;

    size_t index = 0;
    std::optional<size_t> removeIndex = std::nullopt;

    for (const auto& gameObject : contents_ | std::views::values)
    {
        ImGui::PushID(static_cast<int>(index));
        if (ImGui::Button("Delete"))
        {
            removeIndex = index;
        }
        ImGui::SameLine();

        if (prefabSearchText.empty())
        {
            gameObject->OnDrawTreeGui();
        }
        else
        {
            // NOTE: 検索中は階層を無視し、子孫まで含めて名前が一致するものをフラットに並べる
            const auto drawIfMatches = [&prefabSearchText](const std::shared_ptr<NanamiEngine::Module::GameObject::IGameObject>& target)
            {
                if (target && ContainsCaseInsensitive(target->Name(), prefabSearchText))
                    target->OnDrawTreeGui(false);
            };

            drawIfMatches(gameObject);
            for (const auto& child : gameObject->Transform().GetAllChildren())
            {
                drawIfMatches(child);
            }
        }

        ImGui::PopID();
        ++index;
    }

    if (removeIndex.has_value())
    {
        auto it = contents_.begin();
        std::advance(it, *removeIndex);
        if (it->second)
        {
            it->second->ImplementDestroy();
        }
        contents_.erase(it);
    }
    
    ImGui::End();
}

void NanamiEngine::Core::MainWindow::PrefabViewWindow::OnDrawAddChildGameObjectButton() const
{
    if (ImGui::Button("AddGameObject"))
    {
        const auto childGameObject = std::make_shared<NanamiEngine::Scene::SceneGameObject>();
        childGameObject->InitGameObject(std::weak_ptr<NanamiEngine::Module::GameObject::IGameObject>(), childGameObject);
        
        const auto it = contents_.begin();
        const auto firstContent = it->second;
        firstContent->Transform().AddChild(childGameObject);
    }
}

void NanamiEngine::Core::MainWindow::PrefabViewWindow::OnSave()
{
    for (const auto& gameObject : contents_ | std::views::values)
    {
        gameObject->OnSave();
    }   
}
