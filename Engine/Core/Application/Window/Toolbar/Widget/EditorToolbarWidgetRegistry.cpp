#include "EditorToolbarWidgetRegistry.h"

#include <algorithm>

#include "ImGuiHelper.h"

namespace NanamiEngine::Core::Toolbar
{
    void EditorToolbarWidgetRegistry::UpdateAll() const
    {
        for (const auto& entry : entries_)
            entry.widget->OnUpdate();
    }

    void EditorToolbarWidgetRegistry::DrawAll(EditorToolbarWidgetContext& context) const
    {
        for (const auto& entry : entries_)
        {
            if (!entry.widget->IsVisible())
                continue;
            entry.widget->OnDraw(context);
            ImGui::SameLine();
        }
    }

    void EditorToolbarWidgetRegistry::Add(Entry entry)
    {
        const auto position = std::ranges::upper_bound(entries_, entry, [](const Entry& lhs, const Entry& rhs)
        {
            return lhs.order != rhs.order ? lhs.order < rhs.order : lhs.name < rhs.name;
        });
        entries_.insert(position, std::move(entry));
    }

    std::size_t EditorToolbarWidgetRegistry::UnregisterModule(const ModuleHandle module)
    {
        return std::erase_if(entries_, [module](const Entry& entry) { return entry.module == module; });
    }
}

NanamiEngine::Core::Toolbar::EditorToolbarWidgetRegistry& NanamiEngine::Core::Toolbar::EditorToolbarWidgetRegistry::Instance()
{
    static EditorToolbarWidgetRegistry instance;
    return instance;
}
