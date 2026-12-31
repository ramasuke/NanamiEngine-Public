#include "PlayerAvatar_Bullet_CannonBullet.h"

#include <Engine/Core/Coroutine/Coroutine.h>
#include <Engine/Core/Coroutine/Awaitable/WaitForSeconds/Coroutine_WaitForSeconds.h>
#include <Engine/Module/Physics/Engine_Physics_Physics.h>
#include <Engine/Module/Scene/GameObject/Helper/GameObject.h>
#include "Scripts/Core/Game/Damage/Physics/Game_Damage_Physics.h"
#include "Scripts/Core/Game/PlayerAvatar/ITakablePlayerAttack/ITakablePlayerAttack.h"
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace GamePlay::PlayerAvatar::Bullet
{
    void CannonBullet::OnStart()
    {
        Coroutine::StartCoroutine(ExplosionCountDownAsync());
    }

    void CannonBullet::OnCollisionEnter(
        const NanamiEngine::Module::Physics::Manifold& maniFold,
        const std::shared_ptr<NanamiEngine::Module::GameObject::IGameObject>& other)
    {
        // NOTE: 手足のコライダーに当たっても本体にダメージが入るようにする
        const auto owner = NanamiEngine::Module::Physics::FindBodyOwner(other);
        for (auto& playerAttackable : owner->Components().Catches<GameCore::PlayerAvatar::ITakablePlayerAttack>())
        {
            auto damage = std::make_unique<GameCore::Damage::Physics>(
                *Entity().lock(), *owner, physicsDamage_);
            playerAttackable.lock()->OnTakeDamage(std::move(damage));
        }
        Explosion();
    }
    
    Coroutine::Task<void> CannonBullet::ExplosionCountDownAsync()
    {
        const auto entity = Entity();
        co_await Coroutine::WaitForSeconds(explositionDuration_secs_);
        if (!entity.expired())
        {
            Explosion();
        }
    }

    void CannonBullet::Explosion()
    {
        NanamiEngine::Scene::GameObject::Instantiate(explosionParticle_.get(), Transform().GetWorldPos());
        Entity().lock()->OnDestroy();
    }

    void CannonBullet::OnDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("bulletArriveDuration_secs_", explositionDuration_secs_);
        LibCore::ImGuiHelper::OnDrawInputField("physicsDamage_", physicsDamage_);
        LibCore::ImGuiHelper::OnDrawInputField("explosionParticle_", explosionParticle_);
    }
}

#pragma region SerializationMacro
ENGINE_REGISTER_COMPONENT(GamePlay::PlayerAvatar::Bullet::CannonBullet);
#pragma endregion
