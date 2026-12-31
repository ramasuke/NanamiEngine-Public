#pragma once
#include <string>

#include <cereal/types/string.hpp>
#include <Engine/Core/Object/Field/Field.h>
#include <Engine/Module/Asset/Hlsl/HlslVsFile.h>
#include <Engine/Module/Asset/Hlsl/HlslPsFile.h>
#include <Engine/Module/Component/ComponentBase.h>
#include <Engine/Module/Component/Shader/IShaderConstantBufferHost.h>
#include <Engine/Module/Component/Shader/IModelMaterialShaderPolicy.h>
#include <Engine/Module/Component/Shader/ShaderConstantBufferSlot.h>
#include <Engine/Core/Platform/Handle/DxHandle.h>

namespace GamePlay::Prop
{
    // NOTE: ModelRenderer の葉のマテリアルだけに風揺れシェーダーを供給する
    // NOTE: 揺れの重みと位相は .mv1 の TEXCOORD1 にベイク済み
    class TreeLeafSway final : public NanamiEngine::Module::Component::ComponentBase,
                               public NanamiEngine::Module::Component::IShaderConstantBufferHost,
                               public NanamiEngine::Module::Component::IModelMaterialShaderPolicy
    {
    public:
        [[nodiscard]] NanamiEngine::Platform::ConstantBufferHandle GetOrCreateShaderConstantBufferHandle() override;
        [[nodiscard]] bool TryGetMaterialShaderPass(const std::string& materialName, NanamiEngine::Module::Component::MaterialShaderPass& outPass) override;
        [[nodiscard]] bool ShouldDrawShadow        (const std::string& materialName) override;

    private:
        // WARNING: Tree_VS.hlsl / Tree_PS.hlsl の TreeWindBuffer と同じ並びにする
        struct TreeWindCB
        {
            float wind[4];
            float windDirection[4];
            float lightDirection[4];
            float lightColor[4];
        };

        void OnDestroy() override;
        void WriteConstantBuffer(NanamiEngine::Platform::ConstantBufferHandle cbHandle) const;
        [[nodiscard]] bool IsLeafMaterial(const std::string& materialName) const;

        FIELD(NanamiEngine::Module::Asset::HlslVsFile) vsFile_;
        FIELD(NanamiEngine::Module::Asset::HlslPsFile) psFile_;

        std::string leafMaterialSuffix_ = "_Leaf"; // .mv1 の材質名は <樹種>_Leaf / <樹種>_Bark
        float       swayAmplitude_      = 8.0f;    // 1ユニットを1cmとするワールド単位での揺れ幅
        float       ambient_            = 0.35f;

        NanamiEngine::Platform::ConstantBufferHandle cbHandle_ = NanamiEngine::Platform::ConstantBufferHandle::Invalid();

#pragma region Serialization Function
    public:
        void OnDrawGui() override;

        template<class Archive>
        void save(Archive& archive, const std::uint32_t version) const {
            archive(cereal::base_class<ComponentBase>(this));
            archive(CEREAL_NVP(vsFile_));
            archive(CEREAL_NVP(psFile_));
            archive(CEREAL_NVP(leafMaterialSuffix_));
            archive(CEREAL_NVP(swayAmplitude_));
            archive(CEREAL_NVP(ambient_));
        }

        template<class Archive>
        void load(Archive& archive, const std::uint32_t version) {
            archive(cereal::base_class<ComponentBase>(this));
            if (version >= 0) archive(CEREAL_NVP(vsFile_));
            if (version >= 0) archive(CEREAL_NVP(psFile_));
            if (version >= 0) archive(CEREAL_NVP(leafMaterialSuffix_));
            if (version >= 0) archive(CEREAL_NVP(swayAmplitude_));
            if (version >= 0) archive(CEREAL_NVP(ambient_));
        }
#pragma endregion
    };
}

CEREAL_CLASS_VERSION(GamePlay::Prop::TreeLeafSway, 0);
