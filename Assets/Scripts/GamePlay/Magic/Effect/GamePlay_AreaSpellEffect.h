#pragma once
#include <cereal/archives/json.hpp>
#include <cereal/types/base_class.hpp>
#include <cereal/types/polymorphic.hpp>
#include <Engine/Core/Object/Field/Field.h>
#include <Engine/Module/Asset/PrefabGameObject/PrefabGameObjectFile.h>
#include "Scripts/Core/Game/Damage/Physics/Game_Damage_PhysicsPower.h"
#include "Scripts/Core/Game/Magic/IMagicSpellEffect.h"
#include "Scripts/Core/Game/Magic/MagicSpellEffectFactory.h"

namespace GamePlay::Magic
{
    // NOTE: 狙った地点の足元に、少し遅れて範囲攻撃を起こす
    class AreaSpellEffect final : public GameCore::Magic::IMagicSpellEffect
    {
    public:
        [[nodiscard]] GameCore::Magic::MagicCastTarget Aim(const GameCore::Magic::IMagicCaster& caster) const override;
        void Execute(const GameCore::Magic::IMagicCaster& caster, const GameCore::Magic::MagicCastTarget& target) const override;

    private:
        // NOTE: センサーの SphereCollider と MagicBlast を持つプレハブ
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::PrefabGameObjectFile) blastPrefab_;
        [[serialize(0)]] GameCore::Damage::PhysicsPower power_ = GameCore::Damage::PhysicsPower(GameCore::Damage::DamageAmount(20));
        [[serialize(0)]] float delay_secs_ = 0.5f;
        // NOTE: ロックオンしていない時に狙う距離
        [[serialize(0)]] float range_ = 150.0f;
        // NOTE: カウンター用の衝撃波のように、狙いを使わず術者の足元で起こす
        [[serialize(1)]] bool centerOnCaster_ = false;

#pragma region Serialization Function
    public:
        void OnDrawGui() override;

        template<class Archive>
        void save(Archive& archive, const std::uint32_t version) const
        {
            archive(cereal::base_class<IMagicSpellEffect>(this));
            archive(CEREAL_NVP(blastPrefab_));
            archive(CEREAL_NVP(power_));
            archive(CEREAL_NVP(delay_secs_));
            archive(CEREAL_NVP(range_));
            archive(CEREAL_NVP(centerOnCaster_));
        }

        template<class Archive>
        void load(Archive& archive, const std::uint32_t version)
        {
            archive(cereal::base_class<IMagicSpellEffect>(this));
            if (version >= 0) archive(CEREAL_NVP(blastPrefab_));
            if (version >= 0) archive(CEREAL_NVP(power_));
            if (version >= 0) archive(CEREAL_NVP(delay_secs_));
            if (version >= 0) archive(CEREAL_NVP(range_));
            if (version >= 1) archive(CEREAL_NVP(centerOnCaster_));
        }
#pragma endregion
    };

    REGISTER_MAGIC_SPELL_EFFECT(AreaSpellEffect)
}

#pragma region SerializationMacro
CEREAL_CLASS_VERSION(GamePlay::Magic::AreaSpellEffect, 1);
#pragma endregion
