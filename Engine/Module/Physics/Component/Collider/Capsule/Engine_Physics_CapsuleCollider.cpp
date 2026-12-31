#include "Engine_Physics_CapsuleCollider.h"

#include "Engine/Module/3DRender/Shapes/Shapes.h"
#include "Engine/Module/GameObject/Transform/Transform.h"
#include "Engine/Module/Physics/JoltUtility/Engine_Physics_JoltUtility.h"
#include "Engine/Module/Serialization/Engine_Module_SerializationRegistration.h"

namespace NanamiEngine::Module::Component
{
    void CapsuleCollider::OnDebugDraw() const
    {
        const auto drawPosition = CalcColliderWorldPos();
        const glm::quat offsetRot  = glm::quat(glm::radians(offsetRotation_));
        const glm::quat drawRotation = Transform().GetWorldRot() * offsetRot;

        Render3D::Shapes::DrawCapsule3D(
            drawPosition,
            radius_ * Transform().GetWorldScale().z,
            height_ * 0.5f * Transform().GetWorldScale().y,
            drawRotation,
            DebugDrawColor(GetColor(0, 200, 0))
        );
    }

    glm::vec3 CapsuleCollider::CalcColliderWorldPos() const
    {
        return Transform().GetWorldPos() + Transform().GetWorldRot() * (offset_ * Transform().GetWorldScale());
    }

    JPH::RefConst<JPH::Shape> CapsuleCollider::CreateColliderShape() const
    {
        const float halfHeight = height_ * 0.5f * Transform().GetWorldScale().y;
        const float radius     = radius_        * Transform().GetWorldScale().z;

        return Physics::CreateCapsuleShape(halfHeight, radius);
    }

    void CapsuleCollider::OnDrawGui()
    {
        ImGui::Checkbox("isTrigger_", &isSensor_);

        ImGui::DragFloat("Radius", &radius_, 0.01f, 0.01f, 1000.0f);
        ImGui::DragFloat("Height", &height_, 0.01f, 0.01f, 1000.0f);

        glm::vec3 offset = offset_;
        if (ImGui::DragFloat3("Offset", &offset.x, 0.01f))
            offset_ = offset;

        glm::vec3 offsetRot = offsetRotation_;
        if (ImGui::DragFloat3("OffsetRotation", &offsetRot.x, 0.1f))
            offsetRotation_ = offsetRot;

        {
            Physics::Layer currentLayer = layer_;
            if (Physics::PhysicsLayers::DrawChoiceGui("Layer", currentLayer))
                SetLayer(currentLayer);
        }

        OnDebugDraw();
    }
}

#pragma region SerializationMacro
ENGINE_REGISTER_COMPONENT(NanamiEngine::Module::Component::CapsuleCollider);
#pragma endregion
