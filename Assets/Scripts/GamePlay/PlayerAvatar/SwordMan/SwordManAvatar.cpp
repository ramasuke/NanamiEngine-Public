#include "SwordManAvatar.h"

#include "Scripts/Core/Game/PlayerAvatar/AttackArea/PlayerAvatarAttackArea.h"
#include "Scripts/Core/Game/PlayerAvatar/Type/PlayerAvatarType.h"
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace GamePlay::PlayerAvatar::SwordMan
{
    std::weak_ptr<GameCore::PlayerAvatar::PlayerAttackArea> SwordManAvatar::CatchNormalAttackArea() const
    {
        return normalAttackArea_.get();
    }

    std::weak_ptr<GameCore::PlayerAvatar::PlayerAttackArea> SwordManAvatar::CatchDashAttackArea() const
    {
        return dashAttackArea_.get();
    }

    std::weak_ptr<LockOnDetectionArea> SwordManAvatar::CatchLockOnDetectionArea() const
    {
        return lockOnDetectionArea_.get();
    }

    std::weak_ptr<NanamiEngine::Module::Component::ParticleSystem> SwordManAvatar::CatchSuccessAvoidRollingParticle() const
    {
        return successAvoidRollingParticle_.get();
    }

    GameCore::PlayerAvatar::PlayerAvatarType SwordManAvatar::Type() const
    {
        return GameCore::PlayerAvatar::PlayerAvatarType::SwordMan;
    }

    void SwordManAvatar::OnDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("resources_", resources_);
        LibCore::ImGuiHelper::OnDrawInputField("normalAttackArea_", normalAttackArea_);
        LibCore::ImGuiHelper::OnDrawInputField("dashAttackArea_", dashAttackArea_);
        LibCore::ImGuiHelper::OnDrawInputField("lockOnDetectionArea_", lockOnDetectionArea_);
        LibCore::ImGuiHelper::OnDrawInputField("successAvoidRollingParticle_", successAvoidRollingParticle_);
    }
}

#pragma region SerializationMacro
REGISTER_PLAYER_AVATAR_BASE(SwordMan::SwordManAvatarTraits)
NANAMI_REGISTER_TYPE(GamePlay::PlayerAvatar::SwordMan::SwordManAvatar, GamePlay::PlayerAvatar::PlayerAvatarBase<GameCore::PlayerAvatar::SwordMan::SwordManAvatarTraits>);
#pragma endregion
