#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include "Engine/Module/Asset/Sprite/SpriteFile.h"
#include "Engine/Core/Object/Field/Field.h"
#include "Engine/Core/Platform/Handle/DxHandle.h"

namespace NanamiEngine::Module::Asset
{
    constexpr auto SPRITE_ANIMATION_FILE_EXTENSION_LABEL = ".spriteAnimation";
    
    class NANAMI_API SpriteAnimationFile final : public AssetBase,
                                      public LifeCycleCallback::IEnablableAsset
    {
    public:
        enum class AnimationSourceType : int
        {
            Individual, // 1枚ずつ
            SpriteSheet // 1枚から分割
        };

        explicit SpriteAnimationFile(std::string contentPath = "");
        ~SpriteAnimationFile() override;
        SpriteAnimationFile(const SpriteAnimationFile&)            = delete;
        SpriteAnimationFile& operator=(const SpriteAnimationFile&) = delete;
        [[nodiscard]] const std::vector<Platform::GraphHandle>& GetSpritesHandle() const { return spritesDxlibHandle_; }
        [[nodiscard]] std::string GetContentPath() const override { return contentPath_; }
        [[nodiscard]] const Guid& GetGuid() const override { return guid_; }

    private:
        void OnEnableAsset() override;
        void OnSaveCallback() override;
        void OnRenamed(const std::string& newContentPath) override { contentPath_ = newContentPath; }
        void LoadSprite();
        void ReleaseSprites();

        
        [[serialize(0)]] std::vector<Platform::GraphHandle> spritesDxlibHandle_;
        [[serialize(0)]] AnimationSourceType sourceType_ = AnimationSourceType::Individual;
        [[serialize(0)]] std::vector<FIELD(SpriteFile)> sprites_;
        
        // NOTE: SpriteSheet のときだけ使う
        [[serialize(0)]] FIELD(SpriteFile) sprite_;
        [[serialize(0)]] int splitCount_  = 1;
        [[serialize(0)]] int splitXCount_ = 1;
        [[serialize(0)]] int splitYCount_ = 1;
        [[serialize(0)]] int splitSizeX_  = 100;
        [[serialize(0)]] int splitSizeY_  = 100;

        std::string contentPath_;
        Guid guid_;
        
#pragma region Serialization Function
        public:
        void OnDrawGui() override;

        template<class Archive>
        void save(Archive& archive, const std::uint32_t version) const {
            archive(cereal::base_class<AssetBase>(this));
            archive(CEREAL_NVP(sourceType_));
            archive(cereal::make_nvp("sprites_", static_cast<uint32_t>(sprites_.size())));
            for (size_t i = 0; i < sprites_.size(); ++i)
            {
                archive(cereal::make_nvp("sprites_" + std::to_string(i), sprites_[i]));
            }
            archive(CEREAL_NVP(sprite_));
            archive(CEREAL_NVP(splitCount_));
            archive(CEREAL_NVP(splitXCount_));
            archive(CEREAL_NVP(splitYCount_));
            archive(CEREAL_NVP(splitSizeX_));
            archive(CEREAL_NVP(splitSizeY_));
            archive(CEREAL_NVP(contentPath_));
            archive(CEREAL_NVP(guid_));
        }

        template<class Archive>
        void load(Archive& archive, const std::uint32_t version) {
            archive(cereal::base_class<AssetBase>(this));
            if (version >= 0) archive(CEREAL_NVP(sourceType_));
            if (version >= 0) archive(cereal::make_nvp("sprites_", static_cast<uint32_t>(sprites_.size())));
            for (size_t i = 0; i < sprites_.size(); ++i)
            {
                if (version >= 0) archive(cereal::make_nvp("sprites_" + std::to_string(i), sprites_[i]));
            }
            if (version >= 0) archive(CEREAL_NVP(sprite_));
            if (version >= 0) archive(CEREAL_NVP(splitCount_));
            if (version >= 0) archive(CEREAL_NVP(splitXCount_));
            if (version >= 0) archive(CEREAL_NVP(splitYCount_));
            if (version >= 0) archive(CEREAL_NVP(splitSizeX_));
            if (version >= 0) archive(CEREAL_NVP(splitSizeY_));
            if (version >= 0) archive(CEREAL_NVP(contentPath_));
            if (version >= 0) archive(CEREAL_NVP(guid_));
        }
#pragma endregion
    };
}

#pragma region SerializationMacro
CEREAL_CLASS_VERSION(NanamiEngine::Module::Asset::SpriteAnimationFile, 0);
#pragma endregion
