#pragma once
#include "Scripts/Core/Game/StatusParameter/Health/Health.h"
#include "Scripts/Core/Game/StatusParameter/Stamina/Stamina.h"

namespace GameCore::PlayerAvatar::Item
{
    // NOTE: アイテムの効果を受ける側。効果クラスはこれだけを見るので、使い手のアバターの種類を知らない
    class IItemEffectTarget
    {
    public:
        virtual ~IItemEffectTarget() = default;
        virtual void Heal(StatusParameter::Health amount) = 0;
        virtual void RestoreStamina(StatusParameter::Stamina amount) = 0;
        virtual void ApplyAttackBuff(float rate, float duration_secs) = 0;
    };
}
