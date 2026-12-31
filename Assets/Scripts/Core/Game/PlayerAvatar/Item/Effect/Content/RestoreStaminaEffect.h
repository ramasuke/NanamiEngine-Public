#pragma once
#include "Scripts/Core/Game/PlayerAvatar/Item/Effect/IItemEffect.h"
#include "Scripts/Core/Game/PlayerAvatar/Item/Effect/ItemEffectFactory.h"
#include <cereal/archives/json.hpp>
#include <cereal/types/base_class.hpp>
#include <cereal/types/polymorphic.hpp>
#include "Scripts/Core/Game/StatusParameter/Stamina/Stamina.h"
#include "Scripts/Core/Game/StatusParameter/PrimitiveNvp/PrimitiveNvp.h"

namespace GameCore::PlayerAvatar::Item
{
    class RestoreStaminaEffect final : public IItemEffect
    {
    public:
        void Apply(IItemEffectTarget& target, const std::shared_ptr<NanamiEngine::Module::GameObject::IGameObject>& user) const override;

    private:
        [[serialize(0)]] StatusParameter::Stamina amount_;

#pragma region Serialization Function
    public:
        void OnDrawGui() override;

        template<class Archive>
        void save(Archive& archive, const std::uint32_t version) const
        {
            archive(cereal::base_class<IItemEffect>(this));
            archive(PRIMITIVE_NVP(amount_));
        }

        template<class Archive>
        void load(Archive& archive, const std::uint32_t version)
        {
            archive(cereal::base_class<IItemEffect>(this));
            if (version >= 0) archive(PRIMITIVE_NVP(amount_));
        }
#pragma endregion
    };

    REGISTER_ITEM_EFFECT(RestoreStaminaEffect)
}

#pragma region SerializationMacro
CEREAL_CLASS_VERSION(GameCore::PlayerAvatar::Item::RestoreStaminaEffect, 0);
#pragma endregion
