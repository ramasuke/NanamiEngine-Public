#include "BlendImageRenderer.h"

#include "Engine/Module/GameObject/Transform/Transform.h"
#include "Engine/Module/Serialization/Engine_Module_SerializationRegistration.h"

namespace NanamiEngine::Module::NanamiUi
{
    void BlendImageRenderer::InitRenderer()
    {
        
    }

    void BlendImageRenderer::OnUserInterfaceRender()
    {
        if (!IsEnable() || !spriteFile_)
            return;
        
        const auto renderPos    = Transform().GetWorldPos  ();
        const auto renderRot    = Transform().GetWorldRot  ();
        const auto renderScale  = Transform().GetWorldScale();

        const float angle = glm::eulerAngles(renderRot).z;
        const float scale = renderScale.x;
        
        SetDrawBlendMode(static_cast<int>(blendMode_), blendRate_);
        DrawRotaGraphF(
            renderPos.x,
            renderPos.y,     
            scale,                        
            angle,                        
            spriteFile_->GetDxLibHandle().AsPrimitive(),
            TRUE                          
        );
        SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 255);
    }

    void BlendImageRenderer::SetBlendRate(const int blendRate)
    {
        blendRate_ = blendRate;
    }

    void BlendImageRenderer::SetSprite(const std::weak_ptr<Asset::SpriteFile>& sprite)
    {
        spriteFile_ = sprite;
    }

    void BlendImageRenderer::OnDrawGui()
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
    }
}

#pragma region SerializationMacro
ENGINE_REGISTER_COMPONENT(NanamiEngine::Module::NanamiUi::BlendImageRenderer);
#pragma endregion
