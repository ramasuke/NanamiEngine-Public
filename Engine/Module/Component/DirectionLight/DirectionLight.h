#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include "Engine/Module/Component/ComponentBase.h"
#include "Engine/Module/LifeCycleCallback/InitRenderable/IInitRenderable.h"

namespace NanamiEngine::Module::Component
{
    class NANAMI_API DirectionLight final : public ComponentBase,
                                 public LifeCycleCallback::IInitRenderable,
                                 public LifeCycleCallback::IRenderable
    {
    private:
        void InitRenderer() override;
        void OnRender    () override;
    
#pragma region Serialization Function
public:
void OnDrawGui() override
{
}

template<class Archive>
void save(Archive& archive, const std::uint32_t version) const {
    archive(cereal::base_class<ComponentBase>(this));
    archive(cereal::base_class<LifeCycleCallback::IInitRenderable>(this));
    archive(cereal::base_class<LifeCycleCallback::IRenderable>(this));
}

template<class Archive>
void load(Archive& archive, const std::uint32_t version) {
    archive(cereal::base_class<ComponentBase>(this));
    if (version >= 1) archive(cereal::base_class<LifeCycleCallback::IInitRenderable>(this));
    archive(cereal::base_class<LifeCycleCallback::IRenderable>(this));
}
#pragma endregion
};
}

CEREAL_CLASS_VERSION(NanamiEngine::Module::Component::DirectionLight, 1);
