#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include "Engine/Module/Asset/AssetBase.h"
#include "Engine/Module/LifeCycleCallback/EnableAsset/IEnablableAsset.h"
#include "Engine/Module/Asset/Factory/AssetFactory.h"
#include "Engine/Core/Platform/Handle/DxHandle.h"

namespace NanamiEngine::Module::Asset
{
    
    class NANAMI_API MovieFile final : public AssetBase
    {
    public:
        explicit MovieFile(const std::string& contentPath = "");
        [[nodiscard]] const Guid& GetGuid       () const override;
        [[nodiscard]] Platform::GraphHandle LoadDxLibHandle() const;
        [[nodiscard]] std::string GetContentPath() const override;

    private:
        void OnRenamed(const std::string& newContentPath) override { contentPath_ = newContentPath; }

        std::string contentPath_;
        Guid guid_;

#pragma region Serialization Function
    public:
    void OnDrawGui() override;

    template<class Archive>
    void save(Archive& archive, const std::uint32_t version) const {
        archive(cereal::base_class<AssetBase>(this));
        archive(CEREAL_NVP(contentPath_));
        archive(CEREAL_NVP(guid_));
    }
    
    template<class Archive>
    void load(Archive& archive, const std::uint32_t version) {
        archive(cereal::base_class<AssetBase>(this));
        if (version >= 0) archive(CEREAL_NVP(contentPath_));
        if (version >= 0) archive(CEREAL_NVP(guid_));
    }
#pragma endregion
};
}

#pragma region SerializationMacro
CEREAL_CLASS_VERSION(NanamiEngine::Module::Asset::MovieFile, 0);
#pragma endregion
