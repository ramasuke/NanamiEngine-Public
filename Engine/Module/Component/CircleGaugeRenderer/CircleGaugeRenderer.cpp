#include "CircleGaugeRenderer.h"

#include <algorithm>

#include "Engine/Module/GameObject/Transform/Transform.h"
#include "Engine/Module/Serialization/Engine_Module_SerializationRegistration.h"

namespace NanamiEngine::Module::NanamiUi
{
    void CircleGaugeRenderer::InitRenderer()
    {
    }

    void CircleGaugeRenderer::OnUserInterfaceRender()
    {
        if (!IsEnable() || !spriteFile_ || fillRate_ <= 0.0f || blendRate_ <= 0)
            return;

        const auto renderPos   = Transform().GetWorldPos  ();
        const auto renderScale = Transform().GetWorldScale();
        const Platform::GraphHandle  handle      = spriteFile_->GetDxLibHandle();

        const double start = startPercent_;
        const double end   = start + static_cast<double>(spanPercent_) * std::clamp(fillRate_, 0.0f, 1.0f);

        SetDrawBlendMode(static_cast<int>(blendMode_), blendRate_);
        if (end <= 100.0)
        {
            DrawCircleGaugeF(renderPos.x, renderPos.y, end, handle.AsPrimitive(), start, renderScale.x, FALSE, FALSE);
        }
        else
        {
            DrawCircleGaugeF(renderPos.x, renderPos.y, 100.0, handle.AsPrimitive(), start, renderScale.x, FALSE, FALSE);
            DrawCircleGaugeF(renderPos.x, renderPos.y, end - 100.0, handle.AsPrimitive(), 0.0, renderScale.x, FALSE, FALSE);
        }
        SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 255);
    }

    void CircleGaugeRenderer::SetBlendRate(const int blendRate)
    {
        blendRate_ = blendRate;
    }

    void CircleGaugeRenderer::SetSprite(const std::weak_ptr<Asset::SpriteFile>& sprite)
    {
        spriteFile_ = sprite;
    }

    void CircleGaugeRenderer::SetFillRate(const float fillRate)
    {
        fillRate_ = fillRate;
    }

    void CircleGaugeRenderer::OnDrawGui()
    {
        int mode = static_cast<int>(blendMode_);
        if (ImGui::Combo("BlendMode", &mode, LibCore::Dxlib::BlendModeLabelNames, IM_ARRAYSIZE(LibCore::Dxlib::BlendModeLabelNames)))
        {
            blendMode_ = static_cast<LibCore::Dxlib::BlendMode>(mode);
        }
        ImGui::InputInt("BlendRate", &blendRate_);
        blendRate_ = std::clamp(blendRate_, 0, 255);
        LibCore::ImGuiHelper::OnDrawInputField("spriteFile_", spriteFile_);
        LibCore::ImGuiHelper::OnDrawInputField("renderOrder_", renderOrder_);
        LibCore::ImGuiHelper::OnDrawInputField("startPercent_", startPercent_);
        LibCore::ImGuiHelper::OnDrawInputField("spanPercent_", spanPercent_);
        ImGui::SliderFloat("fillRate_", &fillRate_, 0.0f, 1.0f);
    }
}

#pragma region SerializationMacro
ENGINE_REGISTER_COMPONENT(NanamiEngine::Module::NanamiUi::CircleGaugeRenderer);
#pragma endregion
