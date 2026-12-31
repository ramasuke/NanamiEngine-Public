#pragma once
#include "Scripts/GamePlay/PlayerAvatar/PlayerAvatarBase.h"
#include <Engine/Module/Component/ParticleRenderer/ParticleSystem.h>
#include "Data/PlayerAvatar/Resource/Data_SwordManAvatarResource.h"
#include "Scripts/Core/Game/PlayerAvatar/AttackArea/PlayerAvatarAttackArea.h"
#include "Scripts/Core/Game/PlayerAvatar/SwordMan/Traits/SwordManAvatarTraits.h"
#include "Scripts/GamePlay/PlayerAvatar/LockOnDetectionArea/LockOnDetectionArea.h"

namespace GamePlay::PlayerAvatar::SwordMan
{
    class SwordManAvatar final : public PlayerAvatarBase<GameCore::PlayerAvatar::SwordMan::SwordManAvatarTraits>
    {
    public:
        [[nodiscard]] std::weak_ptr<NanamiEngine::Module::Asset::SwordManAvatarResource> Resources() const { return resources_.get(); }
        [[nodiscard]] std::weak_ptr<GameCore::PlayerAvatar::PlayerAttackArea> CatchNormalAttackArea      () const;
        [[nodiscard]] std::weak_ptr<GameCore::PlayerAvatar::PlayerAttackArea> CatchDashAttackArea        () const;
        [[nodiscard]] std::weak_ptr<LockOnDetectionArea> CatchLockOnDetectionArea   () const;
        [[nodiscard]] std::weak_ptr<NanamiEngine::Module::Component::ParticleSystem> CatchSuccessAvoidRollingParticle() const;
        [[nodiscard]] GameCore::PlayerAvatar::PlayerAvatarType Type() const override;

    private:
        [[serialize(3)]] FIELD(NanamiEngine::Module::Asset::SwordManAvatarResource) resources_;
        [[serialize(5)]] FIELD(GameCore::PlayerAvatar::PlayerAttackArea) normalAttackArea_;
        [[serialize(5)]] FIELD(GameCore::PlayerAvatar::PlayerAttackArea) dashAttackArea_;
        [[serialize(5)]] FIELD(LockOnDetectionArea) lockOnDetectionArea_;
        [[serialize(5)]] FIELD(NanamiEngine::Module::Component::ParticleSystem) successAvoidRollingParticle_;

#pragma region Serialization Function
    public:
        void OnDrawGui() override;
        template <class Archive>
        void save(Archive& archive, const std::uint32_t version) const
        {
            archive(cereal::base_class<PlayerAvatarBase>(this));
            [[serialize(1)]] FIELD(NanamiEngine::Module::Asset::SoundFile) normalAttackSound_;
            [[serialize(2)]] FIELD(NanamiEngine::Module::Asset::SoundFile) avoidRollingSound_;
            if(version <= 3) archive(CEREAL_NVP(normalAttackSound_));
            if(version <= 3) archive(CEREAL_NVP(avoidRollingSound_));
            archive(CEREAL_NVP(resources_));
            archive(CEREAL_NVP(normalAttackArea_));
            archive(CEREAL_NVP(dashAttackArea_));
            archive(CEREAL_NVP(lockOnDetectionArea_));
            archive(CEREAL_NVP(successAvoidRollingParticle_));
        }

        template <class Archive>
        void load(Archive& archive, const std::uint32_t version)
        {
            archive(cereal::base_class<PlayerAvatarBase>(this));
            [[serialize(1)]] FIELD(NanamiEngine::Module::Asset::SoundFile) normalAttackSound_;
            [[serialize(2)]] FIELD(NanamiEngine::Module::Asset::SoundFile) avoidRollingSound_;
            if (version <= 3) archive(CEREAL_NVP(normalAttackSound_));
            if (version <= 3) archive(CEREAL_NVP(avoidRollingSound_));
            if (version >= 3) archive(CEREAL_NVP(resources_));
            if (version >= 5) archive(CEREAL_NVP(normalAttackArea_));
            if (version >= 5) archive(CEREAL_NVP(dashAttackArea_));
            if (version >= 5) archive(CEREAL_NVP(lockOnDetectionArea_));
            if (version >= 5) archive(CEREAL_NVP(successAvoidRollingParticle_));
        }
#pragma endregion
    };
}

PLAYER_AVATAR_BASE_CLASS_VERSION(SwordMan::SwordManAvatarTraits)
#pragma region SerializationMacro
CEREAL_CLASS_VERSION(GamePlay::PlayerAvatar::SwordMan::SwordManAvatar, 5);
#pragma endregion
