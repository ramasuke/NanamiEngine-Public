#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include "Engine/Module/Component/ComponentBase.h"
#include "Engine/Core/Object/Field/Field.h"
#include "Engine/Module/Asset/Movie/MovieFile.h"
#include "Engine/LibCore/DxLib/BlendMode.h"
#include "Engine/Core/Platform/Handle/DxHandle.h"

namespace NanamiEngine::Module::NanamiUi
{
    class NANAMI_API MovieRenderer final : public Component::ComponentBase,
                                public LifeCycleCallback::IInitRenderable,
                                public LifeCycleCallback::IUserInterfaceRenderable
    {
    public:
        void SetBlendRate(int blendRate);
        [[nodiscard]] int GetBlendRate() const { return blendRate_; }

    private:
        void InitRenderer         () override;
        void OnUserInterfaceRender() override;
        void OnDestroy() override;
        void TryDeleteResource();
        void UpdateRenderHandle();
        [[nodiscard]] int GetRenderOrder() const override { return renderOrder_; }

        [[serialize(0)]] FIELD(Asset::MovieFile) movieFile_;
        [[serialize(0)]] bool isRoop_      = true;
        [[serialize(0)]] int  renderOrder_ = 0;
        [[serialize(1)]] LibCore::Dxlib::BlendMode blendMode_ = LibCore::Dxlib::BlendMode::Alpha;
        [[serialize(1)]] int blendRate_ = 255;
        Platform::GraphHandle   movieHandle_ = Platform::GraphHandle::Invalid();

#pragma region Serialization Function
    public:
        void OnDrawGui() override;

        template<class Archive>
        void save(Archive& archive, const std::uint32_t version) const {
            archive(cereal::base_class<ComponentBase>(this));
            archive(CEREAL_NVP(movieFile_));
            archive(CEREAL_NVP(isRoop_));
            archive(CEREAL_NVP(renderOrder_));
            archive(CEREAL_NVP(blendMode_));
            archive(CEREAL_NVP(blendRate_));
        }
        template<class Archive>
        void load(Archive& archive, const std::uint32_t version) {
            archive(cereal::base_class<ComponentBase>(this));
            if (version >= 0) archive(CEREAL_NVP(movieFile_));
            if (version >= 0) archive(CEREAL_NVP(isRoop_));
            if (version >= 0) archive(CEREAL_NVP(renderOrder_));
            if (version >= 1) archive(CEREAL_NVP(blendMode_));
            if (version >= 1) archive(CEREAL_NVP(blendRate_));
        }
#pragma endregion
    };
}

CEREAL_CLASS_VERSION(NanamiEngine::Module::NanamiUi::MovieRenderer, 1);
