#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include "Engine/Module/Component/ComponentBase.h"
#include "Engine/Core/Platform/Handle/DxHandle.h"

namespace NanamiEngine::Module::NanamiUi
{
    class NANAMI_API ScreenColorGradeRenderer final : public Component::ComponentBase,
                                           public LifeCycleCallback::IUserInterfaceRenderable
    {
    public:
        void SetSaturation(int saturation);
        void SetBright    (int bright);
        [[nodiscard]] int GetSaturation() const { return saturation_; }
        [[nodiscard]] int GetBright    () const { return bright_;     }

    private:
        void OnUserInterfaceRender() override;
        void OnDestroy() override;
        [[nodiscard]] int GetRenderOrder() const override { return renderOrder_; }

        [[serialize(0)]] int renderOrder_ = -1000;

        int saturation_   = 0;
        int bright_       = 0;
        Platform::GraphHandle screenHandle_ = Platform::GraphHandle::Invalid();
        int screenWidth_  = 0;
        int screenHeight_ = 0;

#pragma region Serialization Function
    public:
        void OnDrawGui() override;

        template<class Archive>
        void save(Archive& archive, const std::uint32_t version) const {
            archive(cereal::base_class<ComponentBase>(this));
            archive(cereal::base_class<LifeCycleCallback::IUserInterfaceRenderable>(this));
            archive(CEREAL_NVP(renderOrder_));
        }

        template<class Archive>
        void load(Archive& archive, const std::uint32_t version) {
            archive(cereal::base_class<ComponentBase>(this));
            archive(cereal::base_class<LifeCycleCallback::IUserInterfaceRenderable>(this));
            if (version >= 0) archive(CEREAL_NVP(renderOrder_));
        }
#pragma endregion
    };
}

CEREAL_CLASS_VERSION(NanamiEngine::Module::NanamiUi::ScreenColorGradeRenderer, 0);
