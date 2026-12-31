#include "DestructibleObject.h"

#include <Engine/Module/Scene/GameObject/Helper/GameObject.h>
#include "Scripts/GamePlay/Pickup/GamePlay_LootDrop.h"
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace GamePlay::Prop
{
    const GameCore::StatusParameter::Health DestructibleObject::MIN_HEALTH = GameCore::StatusParameter::Health(0);

    void DestructibleObject::OnTakeDamage(
        const std::unique_ptr<GameCore::IDamage> context)
    {
        if (isBroken_)
            return;

        currentHealth_ = GameCore::StatusParameter::Health(currentHealth_.AsPrimitive() - context->DamageValue().AsPrimitive());
        if (onDamageParticle_)
        {
            NanamiEngine::Scene::GameObject::Instantiate(onDamageParticle_.get(), Transform().GetWorldPos());
        }

        if (currentHealth_ <= MIN_HEALTH)
        {
            isBroken_ = true;
            if (destroyParticle_)
            {
                NanamiEngine::Scene::GameObject::Instantiate(destroyParticle_.get(), BreakPosition());
            }
            if (dropTable_)
            {
                Pickup::DropLoot(*dropTable_.get(), BreakPosition());
            }

            Entity().lock()->OnDestroy();
        }
    }

    glm::vec3 DestructibleObject::BreakPosition()
    {
        return particlePos_ ? particlePos_->Transform().GetWorldPos() : Transform().GetWorldPos();
    }

    void DestructibleObject::OnDestroy()
    {
        std::cout << "DestructibleObject::OnDestroy" << '\n';
    }

    void DestructibleObject::OnDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("currentHealth_", currentHealth_);
        LibCore::ImGuiHelper::OnDrawInputField("onDamageParticle_", onDamageParticle_);
        LibCore::ImGuiHelper::OnDrawInputField("destroyParticle_", destroyParticle_);
        LibCore::ImGuiHelper::OnDrawInputField("particlePos_", particlePos_);
        LibCore::ImGuiHelper::OnDrawInputField("dropTable_", dropTable_);
    }
}

#pragma region SerializationMacro
ENGINE_REGISTER_COMPONENT(GamePlay::Prop::DestructibleObject);
#pragma endregion
