#pragma once
#include "Scripts/GamePlay/PlayerAvatar/PlayerAvatarBase.h"
#include <Engine/Module/Component/ParticleRenderer/ParticleSystem.h>
#include "Data/PlayerAvatar/Resource/Data_MagicCasterAvatarResource.h"
#include "Scripts/Core/Game/Magic/IMagicCaster.h"
#include "Scripts/Core/Game/PlayerAvatar/MagicCaster/Traits/MagicCasterAvatarTraits.h"
#include "Scripts/GamePlay/PlayerAvatar/LockOnDetectionArea/LockOnDetectionArea.h"

namespace GamePlay::PlayerAvatar::MagicCaster
{
    class MagicCasterAvatar final : public PlayerAvatarBase<GameCore::PlayerAvatar::MagicCaster::MagicCasterAvatarTraits>,
                                    public GameCore::Magic::IMagicCaster
    {
    public:
        [[nodiscard]] std::weak_ptr<NanamiEngine::Module::Asset::MagicCasterAvatarResource> Resources() const { return resources_.get(); }
        [[nodiscard]] std::weak_ptr<NanamiEngine::Module::GameObject::IGameObject> CastPoint() const { return castPoint_.get(); }
        [[nodiscard]] std::weak_ptr<LockOnDetectionArea> CatchLockOnDetectionArea() const { return lockOnDetectionArea_.get(); }
        [[nodiscard]] std::weak_ptr<NanamiEngine::Module::Component::ParticleSystem> CatchSuccessAvoidRollingParticle() const { return successAvoidRollingParticle_.get(); }
        [[nodiscard]] GameCore::PlayerAvatar::PlayerAvatarType Type() const override;

        [[nodiscard]] std::shared_ptr<NanamiEngine::Module::GameObject::IGameObject> CasterObject() const override { return Entity().lock(); }
        [[nodiscard]] glm::vec3 CastOrigin() const override;
        [[nodiscard]] glm::quat CastRotation() const override { return Transform().GetWorldRot(); }
        [[nodiscard]] std::weak_ptr<NanamiEngine::Module::GameObject::IGameObject> AimTarget() const override;
        [[nodiscard]] float SpellPowerRate() const override { return PlayerStatus().AttackPowerRate(); }
        [[nodiscard]] NanamiEngine::Core::Network::NetworkObjectId CasterNetworkObjectId() const override { return GetNetworkObjectId(); }
        [[nodiscard]] std::shared_ptr<NanamiEngine::Module::Asset::PrefabGameObjectFile> DealDamageTextPrefab() const override;

    private:
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::MagicCasterAvatarResource) resources_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::GameObject::IGameObject) castPoint_;
        [[serialize(1)]] FIELD(LockOnDetectionArea) lockOnDetectionArea_;
        [[serialize(2)]] FIELD(NanamiEngine::Module::Component::ParticleSystem) successAvoidRollingParticle_;

#pragma region Serialization Function
    public:
        void OnDrawGui() override;
        template <class Archive>
        void save(Archive& archive, const std::uint32_t version) const
        {
            archive(cereal::base_class<PlayerAvatarBase>(this));
            archive(CEREAL_NVP(resources_));
            archive(CEREAL_NVP(castPoint_));
            archive(CEREAL_NVP(lockOnDetectionArea_));
            archive(CEREAL_NVP(successAvoidRollingParticle_));
        }

        template <class Archive>
        void load(Archive& archive, const std::uint32_t version)
        {
            archive(cereal::base_class<PlayerAvatarBase>(this));
            archive(CEREAL_NVP(resources_));
            archive(CEREAL_NVP(castPoint_));
            if (version >= 1) archive(CEREAL_NVP(lockOnDetectionArea_));
            if (version >= 2) archive(CEREAL_NVP(successAvoidRollingParticle_));
        }
#pragma endregion
    };
}

PLAYER_AVATAR_BASE_CLASS_VERSION(MagicCaster::MagicCasterAvatarTraits)
#pragma region SerializationMacro
CEREAL_CLASS_VERSION(GamePlay::PlayerAvatar::MagicCaster::MagicCasterAvatar, 2);
#pragma endregion
