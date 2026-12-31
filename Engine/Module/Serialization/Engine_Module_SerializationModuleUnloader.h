#pragma once
#include <cstddef>

#include "Engine/Core/Api/NanamiApi.h"
#include "Engine/Core/Api/NanamiModule.h"

// NOTE: ゲーム DLL が cereal に登録した多相型を表から消す
// WARNING: 順序はインスタンス破棄 → Unregister → FreeLibrary → ClearClassVersions
namespace NanamiEngine::Module::Serialization
{
    struct NANAMI_API ModuleUnloadReport
    {
        std::size_t inputBindings  = 0; // JSON と PortableBinary の InputBindingMap から消した数
        std::size_t outputBindings = 0; // JSON と PortableBinary の OutputBindingMap から消した数
        std::size_t casters        = 0; // PolymorphicCasters::map から消した base と derived の組の数
        std::size_t sweptCasters   = 0; // 記録に無かったが vtable がその DLL にあったので消した数
        std::size_t records        = 0; // SerializationTypeRegistry から消した記録の数
        std::size_t sharedStatics  = 0; // その DLL が作った cereal::StaticObject の実体で捨てた数
    };

    class NANAMI_API SerializationModuleUnloader final
    {
    public:
        static ModuleUnloadReport Unregister(Core::ModuleHandle module);
        static void               ClearClassVersions();
        // NOTE: PolymorphicCasters に vtable が module にある caster が残っている数
        [[nodiscard]] static std::size_t CountLeftoverCasters(Core::ModuleHandle module);
    };
}
