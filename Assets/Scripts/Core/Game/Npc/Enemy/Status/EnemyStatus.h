#pragma once
#include <Engine/Core/Network/Object/NetworkObjectBase.h>
#include <Engine/Core/Network/Object/Creator/NetworkParamCreator.h>
#include <Packages/R4/R4.h>
#include "Scripts/Core/Game/StatusParameter/Health/Health.h"
#include <cereal/cereal.hpp>
#include "Scripts/Core/Game/Damage/Amount/Game_Damage_DamageAmount.h"

namespace GameCore::Npc::Enemy
{
    class EnemyStatus final : public NanamiEngine::Core::Network::NetworkObjectBase
    {
    public:
        void ManualUpdate();
        void OnDamage(Damage::DamageAmount damageAmount);
        void ApplyNetworkHealth(StatusParameter::Health health);

        [[nodiscard]] const StatusParameter::Health& MaxHealth() const { return maxHealth_; }
        [[nodiscard]] NanamiEngine::R4::Observable<StatusParameter::Health> HealthObservable() const { return onHealth_.AsObservable(); }
        [[nodiscard]] StatusParameter::Health Health() const { return currentHealth_->Get(); }
        [[nodiscard]] float ArriveDuration_secs() const { return arriveDuring_secs_; }

    private:
        [[serialize(0)]] StatusParameter::Health maxHealth_ = StatusParameter::Health(1);
        NanamiEngine::R4::Subject<StatusParameter::Health> onHealth_;
        [[serialize(3)]] NanamiEngine::Core::Network::SyncParam<StatusParameter::Health> currentHealth_ = NanamiEngine::Core::Network::SyncParamFactory::Create<StatusParameter::Health>(this, StatusParameter::Health(1));
        float arriveDuring_secs_ = 0.0f;
        
#pragma region Serialization Function
    public:
        void OnDrawGui();
        template<class Archive>
        void save(Archive& archive, const std::uint32_t version) const {
            archive(CEREAL_NVP(maxHealth_));
            [[serialize(0)]] NanamiEngine::R4::SerializableReactiveProperty<StatusParameter::Health> health_;
            if (version <= 2) archive(CEREAL_NVP(health_));
            archive(CEREAL_NVP(currentHealth_));
        }

        template<class Archive>
        void load(Archive& archive, const std::uint32_t version) {
            
            if (version >= 1) archive(CEREAL_NVP(maxHealth_));
            [[serialize(0)]] NanamiEngine::R4::SerializableReactiveProperty<StatusParameter::Health> health_;
            if (version <= 2) archive(CEREAL_NVP(health_));
            if (version >= 3) archive(CEREAL_NVP(currentHealth_));
        }
#pragma endregion
    };
}

CEREAL_CLASS_VERSION(GameCore::Npc::Enemy::EnemyStatus, 3);