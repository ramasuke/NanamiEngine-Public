#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include "Engine/Core/Object/IObject.h"

namespace NanamiEngine::Module::Asset
{
    class NANAMI_API AssetBase : public Object::IObject
    {
    public:
        ~AssetBase() override = default;

        template <class Archive>
        void save(Archive& archive, const std::uint32_t version) const
        {
            
        }
        template <class Archive>
        void load(Archive& archive, const std::uint32_t version)
        {
            
        }

        [[nodiscard]] virtual std::string GetContentPath() const = 0;
        virtual void OnDoubleClick() {}
        virtual void OnSaveCallback() {}
        virtual void CopiedInit() {}
        virtual void OnRenamed(const std::string& newContentPath) {}
    };
}
CEREAL_CLASS_VERSION(NanamiEngine::Module::Asset::AssetBase, 0);
