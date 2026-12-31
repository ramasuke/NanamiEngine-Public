#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include "Engine/Module/Component/ComponentBase.h"
#include "Engine/Core/Object/Field/Field.h"
#include "Engine/Module/Asset/Sprite/AnimationFile/SpriteAnimationFile.h"
#include "Engine/Module/LifeCycleCallback/InitRenderable/IInitRenderable.h"
#include "Engine/Module/LifeCycleCallback/UserInterfaceRenderable/IUserInterfaceRenderable.h"

namespace NanamiEngine::Module::NanamiUi
{
    class NANAMI_API ImageAnimationRenderer final : public Component::ComponentBase,
                                         public LifeCycleCallback::IInitRenderable,
                                         public LifeCycleCallback::IUserInterfaceRenderable
    {
    private:
        void InitRenderer() override;
        void OnUserInterfaceRender() override;
        [[nodiscard]] int GetRenderOrder() const override;

        [[serialize(0)]] FIELD(Asset::SpriteAnimationFile) animationFile_;
        [[serialize(0)]] bool isLoop_ = true;
        [[serialize(0)]] int currentFrame_ = 0;
        [[serialize(0)]] float animationDuration_secs_ = 0.1f;
        [[serialize(0)]] float timer_ = 0.0f;
        [[serialize(0)]] int renderPriority_ = 0;
        [[serialize(1)]] float cooldownSecs_ = 0.0f;
        bool wasEnabled_ = false;
        float cooldownRemaining_ = 0.0f;

#pragma region Serialization Function
public:
void OnDrawGui() override;

template<class Archive>
void save(Archive& archive, const std::uint32_t version) const {
    archive(cereal::base_class<ComponentBase>(this));
    archive(CEREAL_NVP(animationFile_));
    archive(CEREAL_NVP(renderPriority_));
    archive(CEREAL_NVP(animationDuration_secs_));
    archive(CEREAL_NVP(isLoop_));
    archive(CEREAL_NVP(cooldownSecs_));
}

template<class Archive>
void load(Archive& archive, const std::uint32_t version) {
    archive(cereal::base_class<ComponentBase>(this));
    if (version >= 0) archive(CEREAL_NVP(animationFile_));
    if (version >= 0) archive(CEREAL_NVP(renderPriority_));
    if (version >= 0) archive(CEREAL_NVP(animationDuration_secs_));
    if (version >= 0) archive(CEREAL_NVP(isLoop_));
    if (version >= 1) archive(CEREAL_NVP(cooldownSecs_));
}
#pragma endregion
    };
}

CEREAL_CLASS_VERSION(NanamiEngine::Module::NanamiUi::ImageAnimationRenderer, 1);
