#include "MovieRenderer.h"

#include <DxLib.h>
#include "Engine/Module/GameObject/Transform/Transform.h"
#include "Engine/Module/Serialization/Engine_Module_SerializationRegistration.h"

namespace NanamiEngine::Module::NanamiUi
{
    void MovieRenderer::InitRenderer()
    {
        if (movieFile_)
        {
            movieHandle_ = movieFile_->LoadDxLibHandle();
            PlayMovieToGraph(movieHandle_.AsPrimitive(), isRoop_ ? DX_PLAYTYPE_LOOP : DX_PLAYTYPE_BACK);
            SetMovieVolumeToGraph(0, movieHandle_.AsPrimitive());
        }
    }

    void MovieRenderer::OnUserInterfaceRender()
    {
        if (!IsEnable() || !movieHandle_.IsValid())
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
            movieHandle_.AsPrimitive(),
            TRUE
        );
        SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 255);
    }

    void MovieRenderer::OnDestroy()
    {
        TryDeleteResource();
    }

    void MovieRenderer::TryDeleteResource()
    {
        if (!movieHandle_.IsValid())
            return;

        DeleteGraph(movieHandle_.AsPrimitive());
        movieHandle_ = Platform::GraphHandle::Invalid();
    }

    void MovieRenderer::UpdateRenderHandle()
    {
        TryDeleteResource();
        InitRenderer();
    }

    void MovieRenderer::SetBlendRate(const int blendRate)
    {
        blendRate_ = blendRate;
    }

    void MovieRenderer::OnDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("movieFile_", movieFile_);
        LibCore::ImGuiHelper::OnDrawInputField("isRoop_", isRoop_);
        LibCore::ImGuiHelper::OnDrawInputField("renderOrder_", renderOrder_);
        int mode = static_cast<int>(blendMode_);
        if (ImGui::Combo("BlendMode", &mode, LibCore::Dxlib::BlendModeLabelNames, IM_ARRAYSIZE(LibCore::Dxlib::BlendModeLabelNames)))
        {
            blendMode_ = static_cast<LibCore::Dxlib::BlendMode>(mode);
        }
        ImGui::InputInt("BlendRate", &blendRate_);
        blendRate_ = std::clamp(blendRate_, 0, 255);
        ImGui::Text("movieHandle_: %d", movieHandle_.AsPrimitive());
        if (ImGui::Button("UpdateRenderHandle"))
        {
            UpdateRenderHandle();
        }
    }
}

#pragma region SerializationMacro
ENGINE_REGISTER_COMPONENT(NanamiEngine::Module::NanamiUi::MovieRenderer);
#pragma endregion
