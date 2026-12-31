#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include <string>

#include "Engine/Core/Object/IObject.h"

namespace NanamiEngine::Module::Scriptable
{
    class NANAMI_API NullContextFile final : public Object::IObject
    {
    public:
        explicit NullContextFile(std::string filePath = "");
        ~NullContextFile() override = default;

        [[nodiscard]]
        const Guid& GetGuid() const override { return guid_; }
        void OnSave() const;
        void OnDrawGui() override;

    private:
        std::string filePath_;
        Guid guid_;
    };
}
