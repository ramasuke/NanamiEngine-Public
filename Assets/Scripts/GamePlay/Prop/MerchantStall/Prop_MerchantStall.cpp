#include "Prop_MerchantStall.h"
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace GamePlay::Prop
{
    void MerchantStall::FocusCamera() const
    {
        if (const auto camera = shopCamera_.get())
            camera->SetPriority(focusPriority_);
    }

    void MerchantStall::RestoreCamera() const
    {
        if (const auto camera = shopCamera_.get())
            camera->SetPriority(NanamiEngine::CineMachine::DISABLE_PRIORITY);
    }

    void MerchantStall::OnDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("shopCamera_", shopCamera_);
        LibCore::ImGuiHelper::OnDrawInputField("focusPriority_", focusPriority_);
    }
}

#pragma region SerializationMacro
ENGINE_REGISTER_COMPONENT(GamePlay::Prop::MerchantStall);
#pragma endregion
