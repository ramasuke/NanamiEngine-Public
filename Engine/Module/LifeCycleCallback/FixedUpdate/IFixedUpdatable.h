#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include "Engine/Core/Object/IObject.h"
#include <cereal/cereal.hpp>

namespace NanamiEngine::Module::LifeCycleCallback
{
    class NANAMI_API IFixedUpdatable : public virtual Object::IObject
    {
    public:
        virtual ~IFixedUpdatable() = default;
        virtual void OnFixedUpdate() = 0;
        
        template <class Archive>
        void save(Archive& archive, const std::uint32_t version) const
        {
            
        }
        template <class Archive>
        void load(Archive& archive, const std::uint32_t version)
        {
            
        }
    };
}

CEREAL_CLASS_VERSION(NanamiEngine::Module::LifeCycleCallback::IFixedUpdatable, 0);