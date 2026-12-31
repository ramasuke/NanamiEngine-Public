#pragma once
#include <memory>
#include <optional>

#include <glm/gtc/quaternion.hpp>
#include <Engine/Core/Object/Field/Field.h>
#include <Engine/Module/Asset/PrefabGameObject/PrefabGameObjectFile.h>
#include <Engine/Module/Asset/Sound/SoundFile.h>
#include <Engine/Module/Component/ComponentBase.h>
#include <Engine/Module/GameObject/Interface/IGameObject.h>
#include <Engine/Module/LifeCycleCallback/Update/IUpdatable.h>
#include "Scripts/Core/Game/Damage/Amount/Game_Damage_DamageAmount.h"

namespace GamePlay::Prop
{
    // NOTE: 突進してきた敵の頭が刺さると折れて倒れる柱。ChargeStuckObstacle と同じ GameObject に付ける
    // NOTE: 倒れた後は ChargeStuckObstacle を無効にし、standingCollider_ を破棄して通れるようにする
    class ChargeBreakPillar final : public NanamiEngine::Module::Component::ComponentBase,
                                    public NanamiEngine::Module::LifeCycleCallback::IUpdatable
    {
    public:
        // NOTE: コライダーは子に付いているので、当たった GameObject から親をさかのぼって探す
        [[nodiscard]] static std::shared_ptr<ChargeBreakPillar> FindFrom(NanamiEngine::Module::GameObject::IGameObject& hitObject);
        // NOTE: position に一番近い柱。RPC の受信側が同じ柱を特定するのに使う
        [[nodiscard]] static std::shared_ptr<ChargeBreakPillar> FindNear(const glm::vec3& position);
        // NOTE: position に一番近い、まだ立っている登場演出用の柱
        [[nodiscard]] static std::shared_ptr<ChargeBreakPillar> FindIntroTarget(const glm::vec3& position);
        // NOTE: center から radius 以内の立っている柱を揺らす
        static void TrembleAll(const glm::vec3& center, float radius);

        // NOTE: fallDirection へ倒す。今回倒れたなら true で、2 回目以降は何もしない
        bool Collapse(const glm::vec3& fallDirection);
        // NOTE: 上半分をぐらつかせ、小石と砂ぼこりを落とす。倒れた後は何もしない
        void Tremble();
        [[nodiscard]] bool IsCollapsed() const { return isCollapsed_; }
        [[nodiscard]] GameCore::Damage::DamageAmount CollapseDamage() const { return collapseDamage_; }

    private:
        void OnUpdate() override;
        void UpdateFall();
        void UpdateTremble();
        [[nodiscard]] glm::vec3 DustPosition() const;

        // NOTE: 折れる位置が原点の上半分。倒れる向きに回す
        [[serialize(0)]] FIELD(NanamiEngine::Module::GameObject::IGameObject) top_;
        // NOTE: 立っている間だけの当たり。倒れたら破棄する
        [[serialize(0)]] FIELD(NanamiEngine::Module::GameObject::IGameObject) standingCollider_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::GameObject::IGameObject) dustPoint_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::PrefabGameObjectFile) breakParticle_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::PrefabGameObjectFile) landParticle_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::SoundFile) breakSound_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::SoundFile) landSound_;
        // NOTE: 刺さった敵に入れるダメージ。0 なら入れない
        [[serialize(0)]] GameCore::Damage::DamageAmount collapseDamage_ = GameCore::Damage::DamageAmount(30);
        [[serialize(0)]] float fallAngle_deg_     = 84.0f;
        [[serialize(0)]] float fallDuration_secs_ = 1.1f;
        // NOTE: 敵の登場演出で最初に突進される柱
        [[serialize(1)]] bool  isIntroTarget_     = false;
        [[serialize(1)]] FIELD(NanamiEngine::Module::Asset::PrefabGameObjectFile) trembleParticle_;
        [[serialize(1)]] FIELD(NanamiEngine::Module::Asset::SoundFile) trembleSound_;
        [[serialize(1)]] float trembleAngle_deg_  = 2.5f;
        [[serialize(1)]] float tremble_secs_      = 0.9f;

        std::optional<glm::quat> topStandingRot_;
        glm::vec3 fallAxis_          = glm::vec3(1.0f, 0.0f, 0.0f);
        float     fallElapsed_secs_  = 0.0f;
        bool      isCollapsed_       = false;
        bool      isLanded_          = false;
        glm::vec3 trembleAxis_         = glm::vec3(1.0f, 0.0f, 0.0f);
        float     trembleElapsed_secs_ = 0.0f;
        bool      isTrembling_         = false;

#pragma region Serialization Function
    public:
        void OnDrawGui() override;

        template<class Archive>
        void save(Archive& archive, const std::uint32_t version) const
        {
            archive(cereal::base_class<ComponentBase>(this));
            archive(CEREAL_NVP(top_));
            archive(CEREAL_NVP(standingCollider_));
            archive(CEREAL_NVP(dustPoint_));
            archive(CEREAL_NVP(breakParticle_));
            archive(CEREAL_NVP(landParticle_));
            archive(CEREAL_NVP(breakSound_));
            archive(CEREAL_NVP(landSound_));
            archive(CEREAL_NVP(collapseDamage_));
            archive(CEREAL_NVP(fallAngle_deg_));
            archive(CEREAL_NVP(fallDuration_secs_));
            archive(CEREAL_NVP(isIntroTarget_));
            archive(CEREAL_NVP(trembleParticle_));
            archive(CEREAL_NVP(trembleSound_));
            archive(CEREAL_NVP(trembleAngle_deg_));
            archive(CEREAL_NVP(tremble_secs_));
        }

        template<class Archive>
        void load(Archive& archive, const std::uint32_t version)
        {
            archive(cereal::base_class<ComponentBase>(this));
            if (version >= 0) archive(CEREAL_NVP(top_));
            if (version >= 0) archive(CEREAL_NVP(standingCollider_));
            if (version >= 0) archive(CEREAL_NVP(dustPoint_));
            if (version >= 0) archive(CEREAL_NVP(breakParticle_));
            if (version >= 0) archive(CEREAL_NVP(landParticle_));
            if (version >= 0) archive(CEREAL_NVP(breakSound_));
            if (version >= 0) archive(CEREAL_NVP(landSound_));
            if (version >= 0) archive(CEREAL_NVP(collapseDamage_));
            if (version >= 0) archive(CEREAL_NVP(fallAngle_deg_));
            if (version >= 0) archive(CEREAL_NVP(fallDuration_secs_));
            if (version >= 1) archive(CEREAL_NVP(isIntroTarget_));
            if (version >= 1) archive(CEREAL_NVP(trembleParticle_));
            if (version >= 1) archive(CEREAL_NVP(trembleSound_));
            if (version >= 1) archive(CEREAL_NVP(trembleAngle_deg_));
            if (version >= 1) archive(CEREAL_NVP(tremble_secs_));
        }
#pragma endregion
    };
}

CEREAL_CLASS_VERSION(GamePlay::Prop::ChargeBreakPillar, 1);
