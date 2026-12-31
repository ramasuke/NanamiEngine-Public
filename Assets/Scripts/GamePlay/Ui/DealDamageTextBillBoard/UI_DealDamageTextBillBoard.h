#pragma once
#include <Engine/Module/Color/Color32.h>
#include <Engine/Module/Component/ComponentBase.h>
#include <Engine/LibCore/Tween/Player/TweenPlayer.h>
#include "Scripts/Core/Game/Damage/Amount/Game_Damage_DamageAmount.h"

namespace NanamiEngine::Module::Asset
{
    class PrefabGameObjectFile;
}

namespace NanamiEngine::Module::GameObject
{
    class IGameObject;
}

namespace GamePlay::Ui
{
    class DealDamageTextBillBoard final : public NanamiEngine::Module::Component::ComponentBase,
                                          public NanamiEngine::Module::LifeCycleCallback::IAwakable,
                                          public NanamiEngine::Module::LifeCycleCallback::IUpdatable
    {
    public:
        void Play(GameCore::Damage::DamageAmount damage);

    private:
        void OnAwake () override;
        void OnUpdate() override;

        float riseTime_   = 0.5f;
        float fallTime_   = 0.3f;
        float riseAmount_ = 1.0f;
        float fallAmount_ = 0.8f;

        // NOTE: ダメージ量で文字の大きさを変える。間は log で補間する
        GameCore::Damage::DamageAmount minScaleDamage_ = GameCore::Damage::DamageAmount(10);
        GameCore::Damage::DamageAmount maxScaleDamage_ = GameCore::Damage::DamageAmount(300);
        float minScale_       = 0.8f;
        float maxScale_       = 2.0f;

        // NOTE: 色はダメージで lowColor_ -> heavyColor_ -> maxColor_ へ log 補間。heavyDamage_ 以上はポップさせる
        GameCore::Damage::DamageAmount heavyDamage_ = GameCore::Damage::DamageAmount(150);
        NanamiEngine::Color32 lowColor_      = NanamiEngine::Color32(255, 255, 255);
        NanamiEngine::Color32 heavyColor_    = NanamiEngine::Color32(255, 140, 0);
        NanamiEngine::Color32 maxColor_      = NanamiEngine::Color32(255, 40, 20);
        float   popScaleRate_  = 1.6f;
        float   popTime_secs_  = 0.15f;

        [[nodiscard]] static float LogRate(GameCore::Damage::DamageAmount damage, GameCore::Damage::DamageAmount from, GameCore::Damage::DamageAmount to);
        [[nodiscard]] float   ScaleForDamage(GameCore::Damage::DamageAmount damage) const;
        [[nodiscard]] NanamiEngine::Color32 ColorForDamage(GameCore::Damage::DamageAmount damage) const;

        // NOTE: startPos_ からの高さ。上がってから少し落ちる
        LibCore::Tween::TweenPlayer<float> heightTween_;
        glm::vec3 startPos_ = {};

        // NOTE: baseScale_ に掛ける倍率
        LibCore::Tween::TweenPlayer<float> popTween_;
        glm::vec3 baseScale_ = glm::vec3(1.0f);

#pragma region Serialization Function
    public:
        void OnDrawGui() override;

        template<class Archive>
        void save(Archive& archive, const std::uint32_t version) const {
            archive(cereal::base_class<ComponentBase>(this));
            archive(CEREAL_NVP(riseTime_));
            archive(CEREAL_NVP(fallTime_));
            archive(CEREAL_NVP(riseAmount_));
            archive(CEREAL_NVP(fallAmount_));
            archive(CEREAL_NVP(minScaleDamage_));
            archive(CEREAL_NVP(maxScaleDamage_));
            archive(CEREAL_NVP(minScale_));
            archive(CEREAL_NVP(maxScale_));
            archive(CEREAL_NVP(heavyDamage_));
            archive(CEREAL_NVP(heavyColor_));
            archive(CEREAL_NVP(popScaleRate_));
            archive(CEREAL_NVP(popTime_secs_));
            archive(CEREAL_NVP(lowColor_));
            archive(CEREAL_NVP(maxColor_));
        }

        template<class Archive>
        void load(Archive& archive, const std::uint32_t version) {
            archive(cereal::base_class<ComponentBase>(this));
            if (version >= 0) archive(CEREAL_NVP(riseTime_));
            if (version >= 0) archive(CEREAL_NVP(fallTime_));
            if (version >= 0) archive(CEREAL_NVP(riseAmount_));
            if (version >= 0) archive(CEREAL_NVP(fallAmount_));
            // NOTE: 旧版の部位強調の値。今は使わないので読み捨てる
            if (version == 1 || version == 2)
            {
                NanamiEngine::Color32 breakablePartColor;
                NanamiEngine::Color32 weakPointStunColor;
                float   emphasisScaleRate = 0.0f;
                archive(cereal::make_nvp("breakablePartColor_", breakablePartColor));
                archive(cereal::make_nvp("weakPointStunColor_", weakPointStunColor));
                archive(cereal::make_nvp("emphasisScaleRate_", emphasisScaleRate));
            }
            if (version >= 2) archive(CEREAL_NVP(minScaleDamage_));
            if (version >= 2) archive(CEREAL_NVP(maxScaleDamage_));
            if (version >= 2) archive(CEREAL_NVP(minScale_));
            if (version >= 2) archive(CEREAL_NVP(maxScale_));
            if (version >= 2) archive(CEREAL_NVP(heavyDamage_));
            if (version >= 2) archive(CEREAL_NVP(heavyColor_));
            if (version >= 2) archive(CEREAL_NVP(popScaleRate_));
            if (version >= 2) archive(CEREAL_NVP(popTime_secs_));
            if (version >= 4) archive(CEREAL_NVP(lowColor_));
            if (version >= 4) archive(CEREAL_NVP(maxColor_));
        }
#pragma endregion
    };

    // NOTE: position にダメージ表記を出す
    void SpawnDealDamageText(NanamiEngine::Module::Asset::PrefabGameObjectFile& prefab,
                             const glm::vec3& position,
                             GameCore::Damage::DamageAmount damage);

    // NOTE: SpawnDealDamageText し、オンラインなら attacker の NetworkGameObject 宛てに他のピアへも出させる
    void SpawnDealDamageTextSynced(NanamiEngine::Module::Asset::PrefabGameObjectFile& prefab,
                                   const glm::vec3& position,
                                   GameCore::Damage::DamageAmount damage,
                                   NanamiEngine::Module::GameObject::IGameObject& attacker);
}

CEREAL_CLASS_VERSION(GamePlay::Ui::DealDamageTextBillBoard, 4);
