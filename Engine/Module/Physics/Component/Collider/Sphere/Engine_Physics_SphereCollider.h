#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include "Engine/Module/Physics/Component/Collider/Engine_Physics_ColliderBase.h"
#include "Engine/Module/Physics/Component/Collider/Engine_Physics_Constraints.h"
#include "Engine/Module/Component/ComponentBase.h"
#include <Jolt/Jolt.h>

namespace NanamiEngine::Module::Component
{
    class NANAMI_API SphereCollider final : public ColliderBase
    {
    private:
        void OnDrawGui       () override;
        void OnDebugDraw() const override;
        [[nodiscard]] JPH::RefConst<JPH::Shape> CreateColliderShape() const override;
        [[nodiscard]] Physics::ColliderShapeKind ShapeKind() const override { return Physics::ColliderShapeKind::Sphere; }

        float radius_ = 5.0f;

    public:
        template<class Archive>
        void save(Archive& archive, const std::uint32_t version) const
        {
            archive(cereal::base_class<ColliderBase>(this));
            archive(cereal::base_class<LifeCycleCallback::IAwakable>(this));
            archive(cereal::base_class<LifeCycleCallback::IBeginPhysics>(this));
            archive(cereal::base_class<LifeCycleCallback::IEndPhysics>(this));
            archive(CEREAL_NVP(radius_));
        }

        template<class Archive>
        void load(Archive& archive, const std::uint32_t version)
        {
            // NOTE: 旧版はベースクラスの項目をここで保存していたので読み分ける
            if (version >= 1)
                archive(cereal::base_class<ColliderBase>(this));
            else
                archive(cereal::base_class<ComponentBase>(this));
            archive(cereal::base_class<LifeCycleCallback::IAwakable>(this));
            archive(cereal::base_class<LifeCycleCallback::IBeginPhysics>(this));
            archive(cereal::base_class<LifeCycleCallback::IEndPhysics>(this));
            archive(CEREAL_NVP(radius_));
            if (version < 1) {
                // NOTE: motion 系は RigidBody に移ったので一時変数に読む
                Physics::MotionType  legacyMotionType  = Physics::MotionType::Static;
                Physics::Constraints legacyConstraints = Physics::Constraints::None;
                archive(CEREAL_NVP(offset_));
                archive(cereal::make_nvp("emotionType_", legacyMotionType));
                archive(CEREAL_NVP(layer_));
                archive(cereal::make_nvp("constraints_", legacyConstraints));
                archive(CEREAL_NVP(isSensor_));
                SetLegacyMotion(legacyMotionType, legacyConstraints);
            }
        }
    };
}

CEREAL_CLASS_VERSION(NanamiEngine::Module::Component::SphereCollider, 1);
