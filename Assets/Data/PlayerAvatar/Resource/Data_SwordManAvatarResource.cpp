#include "Data_SwordManAvatarResource.h"
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace NanamiEngine::Module::Asset
{
    SwordManAvatarResource::SwordManAvatarResource(const std::string& contentPath)
        : ScriptableObject(contentPath)
    {
    }

    void SwordManAvatarResource::OnDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("normalAttackParticlePrefab_",normalAttackParticlePrefab_);
        LibCore::ImGuiHelper::OnDrawInputField("dealDamageTextBillBoardPrefab_",dealDamageTextBillBoardPrefab_);
        LibCore::ImGuiHelper::OnDrawInputField("attackWhiffSound_", attackWhiffSound_);
        LibCore::ImGuiHelper::OnDrawInputField("attackHitSound_", attackHitSound_);
        LibCore::ImGuiHelper::OnDrawInputField("dashAttackWhiffSound_", dashAttackWhiffSound_);
        LibCore::ImGuiHelper::OnDrawInputField("dashAttackHitSound_", dashAttackHitSound_);
        LibCore::ImGuiHelper::OnDrawInputField("jumpAttackPlungeSound_", jumpAttackPlungeSound_);
        LibCore::ImGuiHelper::OnDrawInputField("jumpAttackWhiffSound_", jumpAttackWhiffSound_);
        LibCore::ImGuiHelper::OnDrawInputField("jumpAttackHitSound_", jumpAttackHitSound_);
        LibCore::ImGuiHelper::OnDrawInputField("counterAttackWhiffSound_", counterAttackWhiffSound_);
        LibCore::ImGuiHelper::OnDrawInputField("counterAttackHitSound_", counterAttackHitSound_);
        LibCore::ImGuiHelper::OnDrawInputField("counterSlashParticlePrefab_", counterSlashParticlePrefab_);
        LibCore::ImGuiHelper::OnDrawInputField("counterImpactParticlePrefab_", counterImpactParticlePrefab_);
        LibCore::ImGuiHelper::OnDrawInputField("avoidRollingSound_", avoidRollingSound_);
        LibCore::ImGuiHelper::OnDrawInputField("justAvoidRollingSound_", justAvoidRollingSound_);
        LibCore::ImGuiHelper::OnDrawInputField("avoidRollingStartSpeed_", avoidRollingStartSpeed_);
        LibCore::ImGuiHelper::OnDrawInputField("avoidRollingEndSpeed_", avoidRollingEndSpeed_);
        LibCore::ImGuiHelper::OnDrawInputField("jumpSound_", jumpSound_);
        LibCore::ImGuiHelper::OnDrawInputField("footstepParticlePrefab_", footstepParticlePrefab_);
        LibCore::ImGuiHelper::OnDrawInputField("landingParticlePrefab_", landingParticlePrefab_);
        LibCore::ImGuiHelper::OnDrawInputField("landingParticleMinFallSpeed_", landingParticleMinFallSpeed_);
        LibCore::ImGuiHelper::OnDrawInputField("landingParticleMaxFallSpeed_", landingParticleMaxFallSpeed_);
        LibCore::ImGuiHelper::OnDrawInputField("landingParticleMinScale_", landingParticleMinScale_);
        LibCore::ImGuiHelper::OnDrawInputField("landingParticleMaxScale_", landingParticleMaxScale_);
        LibCore::ImGuiHelper::OnDrawInputField("chargeCompleteSound_", chargeCompleteSound_);
        LibCore::ImGuiHelper::OnDrawInputField("chargeCompleteParticlePrefab_", chargeCompleteParticlePrefab_);
        LibCore::ImGuiHelper::OnDrawInputField("chargeHoldParticlePrefab_", chargeHoldParticlePrefab_);
        LibCore::ImGuiHelper::OnDrawInputField("chargeImpactParticlePrefab_", chargeImpactParticlePrefab_);
        LibCore::ImGuiHelper::OnDrawInputField("attackBlockedParticlePrefab_", attackBlockedParticlePrefab_);
        LibCore::ImGuiHelper::OnDrawInputField("attackBlockedParticleSurfaceOffset_", attackBlockedParticleSurfaceOffset_);
        LibCore::ImGuiHelper::OnDrawInputField("chargingShakeIntensityMin_", chargingShakeIntensityMin_);
        LibCore::ImGuiHelper::OnDrawInputField("chargingShakeIntensityMax_", chargingShakeIntensityMax_);
        LibCore::ImGuiHelper::OnDrawInputField("chargedHoldShakeIntensity_", chargedHoldShakeIntensity_);
        LibCore::ImGuiHelper::OnDrawInputField("chargeCompleteShakeIntensity_", chargeCompleteShakeIntensity_);
        LibCore::ImGuiHelper::OnDrawInputField("chargeCompleteShakeDuration_secs_", chargeCompleteShakeDuration_secs_);
        LibCore::ImGuiHelper::OnDrawInputField("groundCheckRadius_", groundCheckRadius_);
        LibCore::ImGuiHelper::OnDrawInputField("groundCheckUpOffset_", groundCheckUpOffset_);
        LibCore::ImGuiHelper::OnDrawInputField("groundCheckDistance_", groundCheckDistance_);
        LibCore::ImGuiHelper::OnDrawInputField("jumpAttackGroundCheckRadius_", jumpAttackGroundCheckRadius_);
        LibCore::ImGuiHelper::OnDrawInputField("maxWalkableSlope_deg_", maxWalkableSlope_deg_);
        LibCore::ImGuiHelper::OnDrawInputField("slopeCheckRadius_", slopeCheckRadius_);
        LibCore::ImGuiHelper::OnDrawInputField("slopeCheckUpOffset_", slopeCheckUpOffset_);
        LibCore::ImGuiHelper::OnDrawInputField("slopeCheckDistance_", slopeCheckDistance_);
        LibCore::ImGuiHelper::OnDrawInputField("walkAccelerationTime_secs_", walkAccelerationTime_secs_);
        LibCore::ImGuiHelper::OnDrawInputField("runAccelerationTime_secs_", runAccelerationTime_secs_);
        LibCore::ImGuiHelper::OnDrawInputField("walkDecelerationTime_secs_", walkDecelerationTime_secs_);
        LibCore::ImGuiHelper::OnDrawInputField("runDecelerationTime_secs_", runDecelerationTime_secs_);
        LibCore::ImGuiHelper::OnDrawInputField("footstepContactHeight_", footstepContactHeight_);
        LibCore::ImGuiHelper::OnDrawInputField("footstepBoneNames_", footstepBoneNames_, [this]
        {
            if (ImGui::Button("Add Footstep Bone"))
                footstepBoneNames_.emplace_back();
        });
        LibCore::ImGuiHelper::OnDrawInputField("locomotionClipNames_", locomotionClipNames_, [this]
        {
            if (ImGui::Button("Add Locomotion Clip Name"))
                locomotionClipNames_.emplace_back();
        });
        LibCore::ImGuiHelper::OnDrawInputField("walkFootstepSounds_", walkFootstepSounds_, [this]
        {
            if (ImGui::Button("Add Walk Footstep Sound"))
                walkFootstepSounds_.emplace_back();
        });
        LibCore::ImGuiHelper::OnDrawInputField("runFootstepSounds_", runFootstepSounds_, [this]
        {
            if (ImGui::Button("Add Run Footstep Sound"))
                runFootstepSounds_.emplace_back();
        });
        LibCore::ImGuiHelper::OnDrawInputField("attackBlockedSounds_", attackBlockedSounds_, [this]
        {
            if (ImGui::Button("Add Attack Blocked Sound"))
                attackBlockedSounds_.emplace_back();
        });
        LibCore::ImGuiHelper::OnDrawInputField("comboNormalAttackWhiffSounds_", comboNormalAttackWhiffSounds_, [this]
        {
            if (ImGui::Button("Add Combo Normal Attack Whiff Sound"))
                comboNormalAttackWhiffSounds_.emplace_back();
        });
        LibCore::ImGuiHelper::OnDrawInputField("comboNormalAttackHitSounds_", comboNormalAttackHitSounds_, [this]
        {
            if (ImGui::Button("Add Combo Normal Attack Hit Sound"))
                comboNormalAttackHitSounds_.emplace_back();
        });
        LibCore::ImGuiHelper::OnDrawInputField("initialItems_", initialItems_, [this]
        {
            if (ImGui::Button("Add Initial Item"))
                initialItems_.emplace_back();
        });
    }
}

#pragma region SerializationMacro
REGISTER_SCRIPTABLE_OBJECT(SwordManAvatarResource, SWORD_MAN_RESOURCE_EXTENSION_LABEL, "Player::SwordMan")
NANAMI_REGISTER_TYPE(NanamiEngine::Module::Asset::SwordManAvatarResource, NanamiEngine::Module::ScriptableObject);
#pragma endregion
