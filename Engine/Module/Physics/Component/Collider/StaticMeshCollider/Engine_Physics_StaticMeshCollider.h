#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include "Engine/Module/Physics/Component/Collider/Engine_Physics_ColliderBase.h"
#include "Engine/Module/Component/ComponentBase.h"
#include "Engine/Module/Asset/MV1/MV1File.h"
#include "Engine/Core/Object/Field/Field.h"
#include <Jolt/Jolt.h>
#include <Jolt/Physics/Collision/Shape/Shape.h>

namespace NanamiEngine::Module::Component
{
    class NANAMI_API StaticMeshCollider final : public ColliderBase,
                                     public LifeCycleCallback::IStartable
    {
    public:
        glm::vec3 scale_ = {1.0f, 1.0f, 1.0f};
        // NOTE: maxSimplifyError_ はワールド単位の距離、minTriangleRatio_ は元の数に対する割合で表した、残す三角形数の下限
        bool  simplifyEnabled_   = true;
        float maxSimplifyError_  = 5.0f;
        float minTriangleRatio_  = 0.05f;
        // NOTE: 設定すると ModelRenderer の見た目ではなくこのモデルから判定を作る
        FIELD(Asset::Mv1File) collisionMv1File_;

    private:
        void OnAwake    () override;
        void OnStart    () override;
        void OnDebugDraw() const override;
        [[nodiscard]] JPH::RefConst<JPH::Shape> CreateColliderShape() const override;
        [[nodiscard]] Physics::ColliderShapeKind ShapeKind() const override { return Physics::ColliderShapeKind::StaticMesh; }
        [[nodiscard]] std::pair<JPH::Vec3, JPH::Quat> CalcWorldTransformInternal() const override;
        [[nodiscard]] bool BuildShape() const;

        // NOTE: エディタでは OnAwake が呼ばれないため、OnDebugDraw から遅延生成できるよう mutable にしている
        mutable JPH::RefConst<JPH::Shape> shape_;
        mutable size_t sourceTriangleCount_ = 0;
        mutable size_t shapeTriangleCount_  = 0;
        mutable bool   shapeBuildAttempted_ = false;

#pragma region Serialization Function
    public:
        void OnDrawGui() override;

        template<class Archive>
        void save(Archive& archive, const std::uint32_t version) const {
            archive(cereal::base_class<ColliderBase>(this));
            archive(CEREAL_NVP(scale_));
            archive(CEREAL_NVP(simplifyEnabled_));
            archive(CEREAL_NVP(maxSimplifyError_));
            archive(CEREAL_NVP(minTriangleRatio_));
            archive(CEREAL_NVP(collisionMv1File_));
        }

        template<class Archive>
        void load(Archive& archive, const std::uint32_t version) {
            if (version >= 3) {
                archive(cereal::base_class<ColliderBase>(this));
                archive(CEREAL_NVP(scale_));
                if (version >= 4) {
                    archive(CEREAL_NVP(simplifyEnabled_));
                    archive(CEREAL_NVP(maxSimplifyError_));
                    archive(CEREAL_NVP(minTriangleRatio_));
                }
                if (version >= 5) archive(CEREAL_NVP(collisionMv1File_));
            } else {
                archive(cereal::base_class<ComponentBase>(this));
                glm::vec3 tmpOffset;
                archive(tmpOffset);
                offset_ = tmpOffset;
                archive(layer_);
                if (version >= 1) archive(scale_);
                if (version >= 2) {
                    glm::vec3 tmpRotation;
                    archive(tmpRotation);
                    offsetRotation_ = tmpRotation;
                }
            }
        }
#pragma endregion
    };
}

CEREAL_CLASS_VERSION(NanamiEngine::Module::Component::StaticMeshCollider, 5);
