#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include "Engine/Module/Component/ComponentBase.h"
#include "Engine/Core/Object/Field/Field.h"
#include "Engine/Module/Asset/Sprite/SpriteFile.h"
#include "Engine/Module/LifeCycleCallback/InitRenderable/IInitRenderable.h"
#include "Engine/Module/LifeCycleCallback/UserInterfaceRenderable/IUserInterfaceRenderable.h"
#include "Engine/Module/NanamiUI/NanamiUi_IInteractivableRenderer.h"

namespace NanamiEngine::Module::Component
{
    class NANAMI_API ImageRenderer final : public ComponentBase,
                                public LifeCycleCallback::IInitRenderable,
                                public LifeCycleCallback::IUserInterfaceRenderable,
                                public NanamiUi::IInteractivableRenderer
    {
    public:
        [[nodiscard]] const std::weak_ptr<Asset::SpriteFile>& GetSprite() const { return spriteFile_.get(); }
        void SetSprite(const std::weak_ptr<Asset::SpriteFile>& sprite) override;
        
    private:
        void InitRenderer         ()       override;
        void OnUserInterfaceRender()       override;
        [[nodiscard]] int GetRenderOrder() const override { return renderPriority_; }
        
        [[serialize(0)]] FIELD(Asset::SpriteFile) spriteFile_;
        [[serialize(2)]] int renderPriority_ = 0;
#pragma region Serialization Function
public:
void OnDrawGui() override;

template<class Archive>
void save(Archive& archive, const std::uint32_t version) const {
    archive(cereal::base_class<ComponentBase>(this));
    archive(cereal::base_class<LifeCycleCallback::IInitRenderable>(this));
    archive(cereal::base_class<LifeCycleCallback::IUserInterfaceRenderable>(this));
    archive(CEREAL_NVP(spriteFile_));
    archive(CEREAL_NVP(renderPriority_));
}

template<class Archive>
void load(Archive& archive, const std::uint32_t version) {
    archive(cereal::base_class<ComponentBase>(this));
    archive(cereal::base_class<LifeCycleCallback::IInitRenderable>(this));
    archive(cereal::base_class<LifeCycleCallback::IUserInterfaceRenderable>(this));
    if (version >= 0) archive(CEREAL_NVP(spriteFile_));
    if (version >= 2) archive(CEREAL_NVP(renderPriority_));
}
#pragma endregion
};
}

CEREAL_CLASS_VERSION(NanamiEngine::Module::Component::ImageRenderer, 2);
