#include "QuadRenderer.h"

#include <vector>

#include "Engine/Module/GameObject/Transform/Transform.h"
#include "Engine/Module/Serialization/Engine_Module_SerializationRegistration.h"
#include "Engine/LibCore/DxLib/DxMath.h"

namespace NanamiEngine::Module::Component
{
    namespace
    {
        VERTEX3D MakeVertex(const VECTOR& pos, const VECTOR& normal, const COLOR_U8& color, const float u, const float v)
        {
            VERTEX3D vert{};
            vert.pos  = pos;
            vert.norm = normal;
            vert.dif  = color;
            vert.spc  = color;
            vert.u    = u;
            vert.v    = v;
            vert.su   = 0.0f;
            vert.sv   = 0.0f;
            return vert;
        }

        // NOTE: カリング方向に依存せず両面から見えるよう、裏面は巻き順を反転した三角形を積む
        std::vector<VERTEX3D> BuildQuadVertices(const float width, const float height, const bool doubleSided)
        {
            const float hw = width  * 0.5f;
            const float hh = height * 0.5f;

            const VECTOR topLeft     = VGet(-hw,  hh, 0.0f);
            const VECTOR topRight    = VGet( hw,  hh, 0.0f);
            const VECTOR bottomLeft  = VGet(-hw, -hh, 0.0f);
            const VECTOR bottomRight = VGet( hw, -hh, 0.0f);

            const COLOR_U8 white = GetColorU8(255, 255, 255, 255);
            const VECTOR   frontNormal = VGet(0.0f, 0.0f, -1.0f);

            std::vector<VERTEX3D> verts;
            verts.reserve(doubleSided ? 12 : 6);

            verts.push_back(MakeVertex(topLeft,     frontNormal, white, 0.0f, 0.0f));
            verts.push_back(MakeVertex(topRight,    frontNormal, white, 1.0f, 0.0f));
            verts.push_back(MakeVertex(bottomLeft,  frontNormal, white, 0.0f, 1.0f));
            verts.push_back(MakeVertex(topRight,    frontNormal, white, 1.0f, 0.0f));
            verts.push_back(MakeVertex(bottomRight, frontNormal, white, 1.0f, 1.0f));
            verts.push_back(MakeVertex(bottomLeft,  frontNormal, white, 0.0f, 1.0f));

            if (doubleSided)
            {
                const VECTOR backNormal = VGet(0.0f, 0.0f, 1.0f);
                verts.push_back(MakeVertex(topLeft,     backNormal, white, 0.0f, 0.0f));
                verts.push_back(MakeVertex(bottomLeft,  backNormal, white, 0.0f, 1.0f));
                verts.push_back(MakeVertex(topRight,    backNormal, white, 1.0f, 0.0f));
                verts.push_back(MakeVertex(topRight,    backNormal, white, 1.0f, 0.0f));
                verts.push_back(MakeVertex(bottomLeft,  backNormal, white, 0.0f, 1.0f));
                verts.push_back(MakeVertex(bottomRight, backNormal, white, 1.0f, 1.0f));
            }

            return verts;
        }
    }

    bool QuadRenderer::HasCustomShader() const
    {
        return vsFile_ && psFile_
            && vsFile_->GetVsHandle().IsValid()
            && psFile_->GetPsHandle().IsValid();
    }

    Platform::ConstantBufferHandle QuadRenderer::GetOrCreateShaderConstantBufferHandle()
    {
        if (!HasCustomShader())
            return Platform::ConstantBufferHandle::Invalid();

        if (!cbHandle_.IsValid())
        {
            // WARNING: 非同期読み込みのまま作ると GetBuffer/Set で完了待ちに入って固まるので、同期で作る
            const int useASyncLoad = GetUseASyncLoadFlag();
            SetUseASyncLoadFlag(FALSE);
            cbHandle_ = Platform::ConstantBufferHandle(CreateShaderConstantBuffer(CUSTOM_SHADER_CB_SIZE));
            SetUseASyncLoadFlag(useASyncLoad);
        }

        return cbHandle_;
    }

    void QuadRenderer::OnRender()
    {
        if (!IsEnable() || !HasCustomShader())
            return;

        const MATRIX worldMat = LibCore::Dxlib::ToDxMatrix(Transform().GetWorldMatrix());
        SetTransformToWorld(&worldMat);

        const Platform::ConstantBufferHandle cbHandle = GetOrCreateShaderConstantBufferHandle();

        SetUseVertexShader(vsFile_->GetVsHandle().AsPrimitive());
        SetUsePixelShader (psFile_->GetPsHandle().AsPrimitive());
        if (cbHandle.IsValid())
        {
            SetShaderConstantBuffer(cbHandle.AsPrimitive(), DX_SHADERTYPE_VERTEX, CUSTOM_SHADER_CB_SLOT);
            SetShaderConstantBuffer(cbHandle.AsPrimitive(), DX_SHADERTYPE_PIXEL,  CUSTOM_SHADER_CB_SLOT);
        }

        SetDrawBlendMode (DX_BLENDMODE_ALPHA, 255);
        SetUseZBuffer3D  (TRUE);
        SetWriteZBuffer3D(FALSE);

        const std::vector<VERTEX3D> verts = BuildQuadVertices(width_, height_, doubleSided_);
        DrawPrimitive3DToShader2(verts.data(), static_cast<int>(verts.size()), DX_PRIMTYPE_TRIANGLELIST);

        SetWriteZBuffer3D(TRUE);
        SetDrawBlendMode (DX_BLENDMODE_NOBLEND, 0);
        SetUseVertexShader(-1);
        SetUsePixelShader (-1);
    }

    void QuadRenderer::OnDestroy()
    {
        if (cbHandle_.IsValid())
        {
            DeleteShaderConstantBuffer(cbHandle_.AsPrimitive());
            cbHandle_ = Platform::ConstantBufferHandle::Invalid();
        }
    }

    void QuadRenderer::OnDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("width_",       width_);
        LibCore::ImGuiHelper::OnDrawInputField("height_",      height_);
        LibCore::ImGuiHelper::OnDrawInputField("doubleSided_", doubleSided_);
        LibCore::ImGuiHelper::OnDrawInputField("vsFile_",      vsFile_);
        LibCore::ImGuiHelper::OnDrawInputField("psFile_",      psFile_);
        if (ImGui::Button("OnUpdateShaderConstantBuffer"))
        {
            if (cbHandle_.IsValid())
            {
                DeleteShaderConstantBuffer(cbHandle_.AsPrimitive());
                cbHandle_ = Platform::ConstantBufferHandle::Invalid();
            }
            GetOrCreateShaderConstantBufferHandle();
        }
        ImGui::Text("cbHandle_: %d  (slot b%d)", cbHandle_.AsPrimitive(), CUSTOM_SHADER_CB_SLOT);
    }
}

#pragma region SerializationMacro
ENGINE_REGISTER_COMPONENT(NanamiEngine::Module::Component::QuadRenderer);
#pragma endregion
