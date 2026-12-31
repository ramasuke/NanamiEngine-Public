#include "Data_MagicCasterAvatarResource.h"
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace NanamiEngine::Module::Asset
{
    MagicCasterAvatarResource::MagicCasterAvatarResource(const std::string& contentPath)
        : ScriptableObject(contentPath)
    {
    }

    std::shared_ptr<const GameCore::Magic::IMagicSpell> MagicCasterAvatarResource::LoadoutSpell(const int slot) const
    {
        if (slot < 0 || slot >= LOADOUT_SLOT_COUNT)
            return nullptr;
        return loadout_[static_cast<size_t>(slot)].get();
    }

    void MagicCasterAvatarResource::OnDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("basicSpell_", basicSpell_);
        LibCore::ImGuiHelper::OnDrawInputField("counterSpell_", counterSpell_);
        if (ImGui::TreeNode("loadout_"))
        {
            for (size_t i = 0; i < loadout_.size(); ++i)
                LibCore::ImGuiHelper::OnDrawInputField("loadout_" + std::to_string(i), loadout_[i]);
            ImGui::TreePop();
        }
        LibCore::ImGuiHelper::OnDrawInputField("groundCheckRadius_", groundCheckRadius_);
        LibCore::ImGuiHelper::OnDrawInputField("groundCheckUpOffset_", groundCheckUpOffset_);
        LibCore::ImGuiHelper::OnDrawInputField("groundCheckDistance_", groundCheckDistance_);
        LibCore::ImGuiHelper::OnDrawInputField("maxWalkableSlope_deg_", maxWalkableSlope_deg_);
        LibCore::ImGuiHelper::OnDrawInputField("slopeCheckRadius_", slopeCheckRadius_);
        LibCore::ImGuiHelper::OnDrawInputField("slopeCheckUpOffset_", slopeCheckUpOffset_);
        LibCore::ImGuiHelper::OnDrawInputField("slopeCheckDistance_", slopeCheckDistance_);
        LibCore::ImGuiHelper::OnDrawInputField("dealDamageTextBillBoardPrefab_", dealDamageTextBillBoardPrefab_);
        LibCore::ImGuiHelper::OnDrawInputField("avoidRollingSound_", avoidRollingSound_);
        LibCore::ImGuiHelper::OnDrawInputField("justAvoidRollingSound_", justAvoidRollingSound_);
        LibCore::ImGuiHelper::OnDrawInputField("avoidRollingStartSpeed_", avoidRollingStartSpeed_);
        LibCore::ImGuiHelper::OnDrawInputField("avoidRollingEndSpeed_", avoidRollingEndSpeed_);
        LibCore::ImGuiHelper::OnDrawInputField("footstepParticlePrefab_", footstepParticlePrefab_);
        LibCore::ImGuiHelper::OnDrawInputField("footstepContactHeight_", footstepContactHeight_);
        LibCore::ImGuiHelper::OnDrawInputField("footstepBoneNames_", footstepBoneNames_, [this]
        {
            if (ImGui::Button("Add Footstep Bone"))
                footstepBoneNames_.emplace_back();
        });
    }
}

#pragma region SerializationMacro
REGISTER_SCRIPTABLE_OBJECT(MagicCasterAvatarResource, MAGIC_CASTER_RESOURCE_EXTENSION_LABEL, "Player::MagicCaster")
NANAMI_REGISTER_TYPE(NanamiEngine::Module::Asset::MagicCasterAvatarResource, NanamiEngine::Module::ScriptableObject);
#pragma endregion
