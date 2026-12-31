#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include <string>

#include "Engine/Module/LifeCycleCallback/EnableAsset/IEnablableAsset.h"
#include "Engine/Module/Asset/AssetBase.h"
#include "Engine/Module/Asset/Factory/AssetFactory.h"
#include "Engine/Core/Platform/Handle/DxHandle.h"

namespace NanamiEngine::Module::Asset
{
    class NANAMI_API HlslPsFile final : public AssetBase,
                             public LifeCycleCallback::IEnablableAsset
    {
    public:
        explicit HlslPsFile(const std::string& contentPath = "");
        ~HlslPsFile() override;
        HlslPsFile(const HlslPsFile&)            = delete;
        HlslPsFile& operator=(const HlslPsFile&) = delete;
        [[nodiscard]] const Guid& GetGuid       () const override;
        [[nodiscard]] Platform::PixelShaderHandle GetPsHandle    () const;
        [[nodiscard]] std::string GetContentPath () const override;

    private:
        void OnEnableAsset() override;
        void OnRenamed(const std::string& newContentPath) override { contentPath_ = newContentPath; }

        std::string contentPath_;
        Guid        guid_;
        Platform::PixelShaderHandle         psHandle_ = Platform::PixelShaderHandle::Invalid();

#pragma region Serialization Function
    public:
        void OnDrawGui() override;

        template<class Archive>
        void save(Archive& archive, const std::uint32_t version) const {
            archive(cereal::base_class<AssetBase>(this));
            archive(cereal::base_class<LifeCycleCallback::IEnablableAsset>(this));
            archive(CEREAL_NVP(contentPath_));
            archive(CEREAL_NVP(guid_));
        }

        template<class Archive>
        void load(Archive& archive, const std::uint32_t version) {
            archive(cereal::base_class<AssetBase>(this));
            archive(cereal::base_class<LifeCycleCallback::IEnablableAsset>(this));
            if (version >= 0) archive(CEREAL_NVP(contentPath_));
            if (version >= 0) archive(CEREAL_NVP(guid_));
        }
#pragma endregion
    };
}

#pragma region SerializationMacro
CEREAL_CLASS_VERSION(NanamiEngine::Module::Asset::HlslPsFile, 0);
#pragma endregion
