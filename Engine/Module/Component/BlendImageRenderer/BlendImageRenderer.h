#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include "Engine/Module/Component/ComponentBase.h"
#include "Engine/LibCore/DxLib/BlendMode.h"
#include "Engine/Core/Object/Field/Field.h"
#include "Engine/Module/Asset/Sprite/SpriteFile.h"
#include "Engine/Module/NanamiUI/NanamiUi_IInteractivableRenderer.h"

namespace NanamiEngine::Module::NanamiUi
{
    class NANAMI_API BlendImageRenderer final : public Component::ComponentBase,
                                     public LifeCycleCallback::IInitRenderable,
                                     public LifeCycleCallback::IUserInterfaceRenderable,
                                     public IInteractivableRenderer
    {
    public:
        void SetBlendRate(int blendRate);
        [[nodiscard]] int GetBlendRate() const { return blendRate_; }
        void SetSprite(const std::weak_ptr<Asset::SpriteFile>& sprite) override;

    private:
        void InitRenderer         () override;
        void OnUserInterfaceRender() override;
        [[nodiscard]] int GetRenderOrder() const override { return renderOrder_; }

        [[serialize(0)]] LibCore::Dxlib::BlendMode blendMode_ = LibCore::Dxlib::BlendMode::Alpha;
        [[serialize(0)]] int blendRate_; 
        [[serialize(0)]] FIELD(Asset::SpriteFile) spriteFile_;
        [[serialize(0)]] int renderOrder_ = 0;
        
#pragma region Serialization Function
    public:
        void OnDrawGui() override;

        template<class Archive>
        void save(Archive& archive, const std::uint32_t version) const {
            archive(cereal::base_class<ComponentBase>(this));
            archive(cereal::base_class<LifeCycleCallback::IInitRenderable>(this));
            archive(cereal::base_class<LifeCycleCallback::IUserInterfaceRenderable>(this));
            archive(CEREAL_NVP(blendMode_));
            archive(CEREAL_NVP(blendRate_));
            archive(CEREAL_NVP(spriteFile_));
            archive(CEREAL_NVP(renderOrder_));
        }

        template<class Archive>
        void load(Archive& archive, const std::uint32_t version) {
            archive(cereal::base_class<ComponentBase>(this));
            archive(cereal::base_class<LifeCycleCallback::IInitRenderable>(this));
            archive(cereal::base_class<LifeCycleCallback::IUserInterfaceRenderable>(this));
            if (version >= 0) archive(CEREAL_NVP(blendMode_));
            if (version >= 0) archive(CEREAL_NVP(blendRate_));
            if (version >= 0) archive(CEREAL_NVP(spriteFile_));
            if (version >= 0) archive(CEREAL_NVP(renderOrder_));
        }
#pragma endregion
    };
}

CEREAL_CLASS_VERSION(NanamiEngine::Module::NanamiUi::BlendImageRenderer, 0);
