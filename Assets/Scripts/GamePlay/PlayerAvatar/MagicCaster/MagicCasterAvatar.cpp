#include "MagicCasterAvatar.h"

#include "Scripts/Core/Game/PlayerAvatar/Type/PlayerAvatarType.h"
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace GamePlay::PlayerAvatar::MagicCaster
{
    GameCore::PlayerAvatar::PlayerAvatarType MagicCasterAvatar::Type() const
    {
        return GameCore::PlayerAvatar::PlayerAvatarType::MagicCaster;
    }

    glm::vec3 MagicCasterAvatar::CastOrigin() const
    {
        const auto castPoint = castPoint_.get();
        return castPoint ? castPoint->Transform().GetWorldPos() : Transform().GetWorldPos();
    }

    std::weak_ptr<NanamiEngine::Module::GameObject::IGameObject> MagicCasterAvatar::AimTarget() const
    {
        const auto cameraGroup = AvatarCameraGroup().lock();
        if (!cameraGroup || !cameraGroup->IsLockedOn())
            return {};
        return cameraGroup->LockOnTarget();
    }

    std::shared_ptr<NanamiEngine::Module::Asset::PrefabGameObjectFile> MagicCasterAvatar::DealDamageTextPrefab() const
    {
        const auto resources = resources_.get();
        return resources ? resources->DealDamageTextBillBoardPrefab() : nullptr;
    }

    void MagicCasterAvatar::OnDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("resources_", resources_);
        LibCore::ImGuiHelper::OnDrawInputField("castPoint_", castPoint_);
        LibCore::ImGuiHelper::OnDrawInputField("lockOnDetectionArea_", lockOnDetectionArea_);
        LibCore::ImGuiHelper::OnDrawInputField("successAvoidRollingParticle_", successAvoidRollingParticle_);
    }
}

#pragma region SerializationMacro
REGISTER_PLAYER_AVATAR_BASE(MagicCaster::MagicCasterAvatarTraits)
NANAMI_REGISTER_TYPE(GamePlay::PlayerAvatar::MagicCaster::MagicCasterAvatar, GamePlay::PlayerAvatar::PlayerAvatarBase<GameCore::PlayerAvatar::MagicCaster::MagicCasterAvatarTraits>);
#pragma endregion
