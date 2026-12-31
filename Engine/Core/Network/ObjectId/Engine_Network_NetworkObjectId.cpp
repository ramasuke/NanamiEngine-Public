#include "Engine_Network_NetworkObjectId.h"

#include <imgui.h>

namespace NanamiEngine::Core::Network
{
    NetworkObjectId NetworkObjectId::Invalid()
    {
        return NetworkObjectId(0);
    }

    std::string NetworkObjectId::ToString() const
    {
        return std::to_string(value_);
    }

    void NetworkObjectId::OnDrawGui()
    {
        ImGui::Text(("id" + std::to_string(value_)).c_str());
    }
}
