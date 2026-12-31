#include "GamePlay_ChannelSpellEffect.h"

#include <Engine/Module/GameObject/Interface/IGameObject.h>
#include <Engine/Module/Scene/GameObject/Helper/GameObject.h>
#include "Scripts/Core/Game/Magic/IMagicCaster.h"
#include "Scripts/GamePlay/Magic/Component/GamePlay_MagicChannel.h"
#include "Scripts/GamePlay/Magic/GamePlay_MagicAim.h"
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace GamePlay::Magic
{
    GameCore::Magic::MagicCastTarget ChannelSpellEffect::Aim(const GameCore::Magic::IMagicCaster& caster) const
    {
        GameCore::Magic::MagicCastTarget target;
        target.origin    = caster.CastOrigin();
        target.targetPos = AimPoint(caster, range_);
        target.rotation  = LookRotation(target.origin, target.targetPos, caster.CastRotation());
        target.powerRate = caster.SpellPowerRate();
        return target;
    }

    void ChannelSpellEffect::Execute(const GameCore::Magic::IMagicCaster& caster, const GameCore::Magic::MagicCastTarget& target) const
    {
        if (!channelPrefab_)
            return;

        const auto channelObject = NanamiEngine::Scene::GameObject::Instantiate(*channelPrefab_.get(), target.origin, target.rotation).lock();
        if (!channelObject)
            return;

        if (const auto channel = channelObject->Components().Catch<MagicChannel>().lock())
            channel->Begin(caster.CasterObject(), ScaledPower(power_, target.powerRate), duration_secs_, tickInterval_secs_);
    }

    void ChannelSpellEffect::OnDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("channelPrefab_", channelPrefab_);
        LibCore::ImGuiHelper::OnDrawInputField("power_", power_);
        LibCore::ImGuiHelper::OnDrawInputField("duration_secs_", duration_secs_);
        LibCore::ImGuiHelper::OnDrawInputField("tickInterval_secs_", tickInterval_secs_);
        LibCore::ImGuiHelper::OnDrawInputField("range_", range_);
    }
}

#pragma region SerializationMacro
NANAMI_REGISTER_TYPE(GamePlay::Magic::ChannelSpellEffect, GameCore::Magic::IMagicSpellEffect);
#pragma endregion
