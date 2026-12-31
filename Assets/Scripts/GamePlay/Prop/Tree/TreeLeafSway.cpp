#include "TreeLeafSway.h"

#include <Engine/Core/Platform/Render/Shader.h>
#include <Engine/Core/Platform/Render/Environment.h>

#include <Engine/Core/Application/Time/Time.h>
#include "Scripts/GamePlay/Weather/WindZone.h"
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace GamePlay::Prop
{
    namespace
    {
        void SetTreeFloat4(float (&dst)[4], const float x, const float y, const float z, const float w)
        {
            dst[0] = x;
            dst[1] = y;
            dst[2] = z;
            dst[3] = w;
        }
    }

    NanamiEngine::Platform::ConstantBufferHandle TreeLeafSway::GetOrCreateShaderConstantBufferHandle()
    {
        if (!vsFile_ || !psFile_)
            return NanamiEngine::Platform::ConstantBufferHandle::Invalid();
        if (!vsFile_->GetVsHandle().IsValid() || !psFile_->GetPsHandle().IsValid())
            return NanamiEngine::Platform::ConstantBufferHandle::Invalid();

        if (!cbHandle_.IsValid())
        {
            // NOTE: 読み込み中のハンドルになると GetBuffer/Set で完了待ちに入って固まるので同期で作る
            cbHandle_ = NanamiEngine::Platform::Render::ConstantBuffer::Create(NanamiEngine::Module::Component::CUSTOM_SHADER_CB_SIZE);
        }

        return cbHandle_;
    }

    void TreeLeafSway::WriteConstantBuffer(const NanamiEngine::Platform::ConstantBufferHandle cbHandle) const
    {
        auto* cb = static_cast<TreeWindCB*>(NanamiEngine::Platform::Render::ConstantBuffer::Map(cbHandle));
        if (!cb)
            return;

        const glm::vec2 windDirection  = Weather::WindZone::GetDirection();
        const glm::vec3 lightDirection = NanamiEngine::Platform::Render::Environment::GetLightDirection();
        const glm::vec3 lightColor     = NanamiEngine::Platform::Render::Environment::GetLightDiffuseColor();

        SetTreeFloat4(cb->wind,           NanamiEngine::Time::CurrentTime(),
                                          swayAmplitude_ * Weather::WindZone::GetStrength01(),
                                          Weather::WindZone::GetSpeed(),
                                          Weather::WindZone::GetFrequency());
        SetTreeFloat4(cb->windDirection,  windDirection.x, 0.0f, windDirection.y, 0.0f);
        SetTreeFloat4(cb->lightDirection, lightDirection.x, lightDirection.y, lightDirection.z, 0.0f);
        SetTreeFloat4(cb->lightColor,     lightColor.r, lightColor.g, lightColor.b, ambient_);

        NanamiEngine::Platform::Render::ConstantBuffer::Update(cbHandle);
    }

    bool TreeLeafSway::IsLeafMaterial(const std::string& materialName) const
    {
        return !leafMaterialSuffix_.empty() && materialName.ends_with(leafMaterialSuffix_);
    }

    bool TreeLeafSway::TryGetMaterialShaderPass(const std::string& materialName, NanamiEngine::Module::Component::MaterialShaderPass& outPass)
    {
        if (!IsLeafMaterial(materialName))
            return false;

        const NanamiEngine::Platform::ConstantBufferHandle cbHandle = GetOrCreateShaderConstantBufferHandle();
        if (!cbHandle.IsValid())
            return false;

        WriteConstantBuffer(cbHandle);

        outPass.vsHandle       = vsFile_->GetVsHandle();
        outPass.psHandle       = psFile_->GetPsHandle();
        outPass.cbHandle       = cbHandle;
        outPass.blendMode      = LibCore::Dxlib::BlendMode::NoBlend; // 葉は PS の clip() で抜くのでブレンドしない
        outPass.blendParam     = 0;
        outPass.disableZWrite  = false;
        outPass.disableCulling = true;                 // 葉カードは裏からも見える
        return true;
    }

    bool TreeLeafSway::ShouldDrawShadow(const std::string&)
    {
        return true;
    }

    void TreeLeafSway::OnDestroy()
    {
        if (cbHandle_.IsValid())
        {
            NanamiEngine::Platform::Render::ConstantBuffer::Delete(cbHandle_);
            cbHandle_ = NanamiEngine::Platform::ConstantBufferHandle::Invalid();
        }
    }

    void TreeLeafSway::OnDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("vsFile_",            vsFile_);
        LibCore::ImGuiHelper::OnDrawInputField("psFile_",            psFile_);
        LibCore::ImGuiHelper::OnDrawInputField("leafMaterialSuffix_", leafMaterialSuffix_);
        LibCore::ImGuiHelper::OnDrawInputField("swayAmplitude_",     swayAmplitude_);
        LibCore::ImGuiHelper::OnDrawInputField("ambient_",           ambient_);
    }
}

#pragma region SerializationMacro
ENGINE_REGISTER_COMPONENT(GamePlay::Prop::TreeLeafSway);
#pragma endregion
