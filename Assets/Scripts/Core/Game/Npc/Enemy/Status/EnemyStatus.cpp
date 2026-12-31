#include "EnemyStatus.h"

#include <Engine/Core/Application/Time/Time.h>
#include <Engine/LibCore/ImGui/Helper/ImGuiHelper.h>

namespace GameCore::Npc::Enemy
{
    void EnemyStatus::ManualUpdate()
    {
        arriveDuring_secs_ += NanamiEngine::Time::DeltaTime();
    }

    void EnemyStatus::OnDamage(const Damage::DamageAmount damageAmount)
    {
        currentHealth_->Set(StatusParameter::Health(currentHealth_->Get().AsPrimitive() - damageAmount.AsPrimitive()));
        onHealth_.OnNext(currentHealth_->Get());
    }

    void EnemyStatus::ApplyNetworkHealth(const StatusParameter::Health health)
    {
        currentHealth_->Get() = health;
        onHealth_.OnNext(currentHealth_->Get());
    }

    void EnemyStatus::OnDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("maxHealth_", maxHealth_);
        LibCore::ImGuiHelper::OnDrawInputField("currentHealth_", currentHealth_);
        LibCore::ImGuiHelper::OnDrawInputField("arriveDuring_secs_", arriveDuring_secs_);
    }
}
