#pragma once
#include <Engine/Core/Object/Field/Field.h>
#include <Engine/Module/Asset/PrefabGameObject/PrefabGameObjectFile.h>
#include <Engine/Module/Component/ComponentBase.h>
#include <Engine/Module/LifeCycleCallback/Update/IUpdatable.h>
#include <Engine/Module/Physics/ContactCallback/ICollisionEnterable/Engine_Physics_ICollisionEnterable.h>
#include "Scripts/Core/Game/Damage/Physics/Game_Damage_PhysicsPower.h"

namespace GamePlay::Magic
{
    // NOTE: 弾の魔法のプレハブに付ける。飛ばし方と威力は Launch で受け取る
    class MagicProjectile final : public NanamiEngine::Module::Component::ComponentBase,
                                  public NanamiEngine::Module::LifeCycleCallback::IUpdatable,
                                  public NanamiEngine::Module::Physics::Callback::ICollisionEnterable
    {
    public:
        // NOTE: 生成直後に呼ぶ。撃ち手と仲間のアバターには当たっても弾けない
        void Launch(const std::weak_ptr<NanamiEngine::Module::GameObject::IGameObject>& caster,
                    GameCore::Damage::PhysicsPower power,
                    const glm::vec3& velocity,
                    float lifeTime_secs);

    private:
        void OnUpdate() override;
        void OnCollisionEnter(const NanamiEngine::Module::Physics::Manifold& manifold,
                              const std::shared_ptr<NanamiEngine::Module::GameObject::IGameObject>& other) override;
        void Impact();

        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::PrefabGameObjectFile) impactPrefab_;
        [[serialize(0)]] float impactLifeTime_secs_ = 2.0f;
        [[serialize(1)]] float hitShakeIntensity_     = 0.3f;
        [[serialize(1)]] float hitShakeDuration_secs_ = 0.12f;

        std::weak_ptr<NanamiEngine::Module::GameObject::IGameObject> caster_;
        GameCore::Damage::PhysicsPower power_;
        float remainingLifeTime_secs_ = 0.0f;
        bool isLaunched_ = false;
        bool hasImpacted_ = false;

#pragma region Serialization Function
    public:
        void OnDrawGui() override;

        template<class Archive>
        void save(Archive& archive, const std::uint32_t version) const
        {
            archive(cereal::base_class<ComponentBase>(this));
            archive(CEREAL_NVP(impactPrefab_));
            archive(CEREAL_NVP(impactLifeTime_secs_));
            archive(CEREAL_NVP(hitShakeIntensity_));
            archive(CEREAL_NVP(hitShakeDuration_secs_));
        }

        template<class Archive>
        void load(Archive& archive, const std::uint32_t version)
        {
            archive(cereal::base_class<ComponentBase>(this));
            if (version >= 0) archive(CEREAL_NVP(impactPrefab_));
            if (version >= 0) archive(CEREAL_NVP(impactLifeTime_secs_));
            if (version >= 1) archive(CEREAL_NVP(hitShakeIntensity_));
            if (version >= 1) archive(CEREAL_NVP(hitShakeDuration_secs_));
        }
#pragma endregion
    };
}

CEREAL_CLASS_VERSION(GamePlay::Magic::MagicProjectile, 1);
