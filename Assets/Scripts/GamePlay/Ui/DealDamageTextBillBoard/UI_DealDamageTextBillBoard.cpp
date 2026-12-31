#include "UI_DealDamageTextBillBoard.h"
#include <Engine/Core/Application/Time/Time.h>
#include <Engine/Module/Asset/PrefabGameObject/PrefabGameObjectFile.h>
#include <Engine/Module/GameObject/Interface/IGameObject.h>
#include <Engine/Module/GameObject/Transform/Transform.h>
#include <Engine/Module/NanamiUI/TextRenderer/TextRenderer.h>
#include <Engine/Module/Scene/GameObject/Helper/GameObject.h>
#include <Engine/LibCore/Tween/Ease/Ease.h>
#include "Scripts/Core/Network/Rpc/Custom_RpcType.h"
#include "Scripts/GamePlay/Network/GamePlay_NetworkObjectIdOf.h"
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace GamePlay::Ui
{
    void SpawnDealDamageText(NanamiEngine::Module::Asset::PrefabGameObjectFile& prefab,
                             const glm::vec3& position,
                             const GameCore::Damage::DamageAmount damage)
    {
        const auto damageText = NanamiEngine::Scene::GameObject::Instantiate(prefab, position).lock();
        if (!damageText)
            return;

        if (const auto billBoard = damageText->Components().Catch<DealDamageTextBillBoard>().lock())
            billBoard->Play(damage);
    }

    void SpawnDealDamageTextSynced(NanamiEngine::Module::Asset::PrefabGameObjectFile& prefab,
                                   const glm::vec3& position,
                                   const GameCore::Damage::DamageAmount damage,
                                   NanamiEngine::Module::GameObject::IGameObject& attacker)
    {
        SpawnDealDamageText(prefab, position, damage);

        const auto attackerId = Network::NetworkObjectIdOf(attacker);
        if (attackerId != NanamiEngine::Core::Network::NetworkObjectId::Invalid())
            GameCore::Network::DealDamageTextRpc::Send(attackerId, NanamiEngine::Core::Network::DeliveryMode::Reliable, prefab.GetGuid(), position, damage);
    }

    float DealDamageTextBillBoard::LogRate(const GameCore::Damage::DamageAmount damage, const GameCore::Damage::DamageAmount from, const GameCore::Damage::DamageAmount to)
    {
        const int value     = damage.AsPrimitive();
        const int minDamage = (std::max)(from.AsPrimitive(), 1);
        if (to.AsPrimitive() <= minDamage)
            return damage >= to ? 1.0f : 0.0f;

        const float lo = std::log(static_cast<float>(minDamage));
        const float hi = std::log(static_cast<float>(to.AsPrimitive()));
        return glm::clamp((std::log(static_cast<float>((std::max)(value, 1))) - lo) / (hi - lo), 0.0f, 1.0f);
    }

    float DealDamageTextBillBoard::ScaleForDamage(const GameCore::Damage::DamageAmount damage) const
    {
        constexpr auto one = GameCore::Damage::DamageAmount(1);
        const auto maxDamage = (std::max)(maxScaleDamage_, (std::max)(minScaleDamage_, one) + one);
        return glm::mix(minScale_, maxScale_, LogRate(damage, minScaleDamage_, maxDamage));
    }

    NanamiEngine::Color32 DealDamageTextBillBoard::ColorForDamage(const GameCore::Damage::DamageAmount damage) const
    {
        if (damage < heavyDamage_)
        {
            const float t = LogRate(damage, minScaleDamage_, heavyDamage_);
            return NanamiEngine::Color32::FromVec3(glm::mix(lowColor_.ToVec3(), heavyColor_.ToVec3(), t));
        }

        const float t = LogRate(damage, heavyDamage_, maxScaleDamage_);
        return NanamiEngine::Color32::FromVec3(glm::mix(heavyColor_.ToVec3(), maxColor_.ToVec3(), t));
    }

    void DealDamageTextBillBoard::Play(const GameCore::Damage::DamageAmount damage)
    {
        const auto textRenderer = RequireComponent<NanamiEngine::Module::NanamiUi::TextRenderer>();
        textRenderer->SetText(std::to_string(damage.AsPrimitive()));

        textRenderer->SetTextColor(ColorForDamage(damage));

        const bool isHeavy = damage >= heavyDamage_;

        baseScale_ = Transform().GetLocalScale() * ScaleForDamage(damage);
        Transform().SetLocalScale(baseScale_);

        if (isHeavy)
        {
            Transform().SetLocalScale(baseScale_ * popScaleRate_);
            popTween_.Play(tweeny::from(popScaleRate_)
                .to(1.0f).during(LibCore::Tween::Ms(popTime_secs_))
                .via(LibCore::Tween::Ease(LibCore::EaseType::OutCubic)));
        }

        startPos_ = Transform().GetLocalPos();
        heightTween_.Play(tweeny::from(0.0f)
            .to(riseAmount_).during(LibCore::Tween::Ms(riseTime_))
            .to(riseAmount_ - fallAmount_).during(LibCore::Tween::Ms(fallTime_)));
    }

    void DealDamageTextBillBoard::OnAwake()
    {
        startPos_ = Transform().GetLocalPos();
    }

    void DealDamageTextBillBoard::OnUpdate()
    {
        if (popTween_.IsPlaying())
        {
            popTween_.Tick(NanamiEngine::Time::DeltaTime());
            Transform().SetLocalScale(baseScale_ * popTween_.Value());
        }

        if (!heightTween_.IsPlaying())
            return;

        const bool finished = heightTween_.Tick(NanamiEngine::Time::DeltaTime());

        glm::vec3 pos = startPos_;
        pos.y += heightTween_.Value();
        Transform().SetLocalPos(pos);

        if (finished)
            Entity().lock()->OnDestroy();
    }

    void DealDamageTextBillBoard::OnDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("riseTime_",   riseTime_);
        LibCore::ImGuiHelper::OnDrawInputField("fallTime_",   fallTime_);
        LibCore::ImGuiHelper::OnDrawInputField("riseAmount_", riseAmount_);
        LibCore::ImGuiHelper::OnDrawInputField("fallAmount_", fallAmount_);
        LibCore::ImGuiHelper::OnDrawInputField("minScaleDamage_", minScaleDamage_);
        LibCore::ImGuiHelper::OnDrawInputField("maxScaleDamage_", maxScaleDamage_);
        LibCore::ImGuiHelper::OnDrawInputField("minScale_",       minScale_);
        LibCore::ImGuiHelper::OnDrawInputField("maxScale_",       maxScale_);
        LibCore::ImGuiHelper::OnDrawInputField("heavyDamage_",    heavyDamage_);
        LibCore::ImGuiHelper::OnDrawInputField("lowColor_",       lowColor_);
        LibCore::ImGuiHelper::OnDrawInputField("heavyColor_",     heavyColor_);
        LibCore::ImGuiHelper::OnDrawInputField("maxColor_",       maxColor_);
        LibCore::ImGuiHelper::OnDrawInputField("popScaleRate_",   popScaleRate_);
        LibCore::ImGuiHelper::OnDrawInputField("popTime_secs_",   popTime_secs_);
    }
}

#pragma region SerializationMacro
ENGINE_REGISTER_COMPONENT(GamePlay::Ui::DealDamageTextBillBoard);
#pragma endregion
