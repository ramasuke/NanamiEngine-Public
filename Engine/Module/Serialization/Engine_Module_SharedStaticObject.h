#pragma once
#include <cstddef>

#include "Engine/Core/Api/NanamiApi.h"
#include "Engine/Core/Api/NanamiModule.h"

// NOTE: cereal の StaticObject<T> を全モジュールで共有する表の、モジュール単位の破棄口
// NOTE: CEREAL_NANAMI_SHARED_STATIC_OBJECT が無いビルドでは表は空
namespace NanamiEngine::Module::Serialization
{
    class NANAMI_API SharedStaticObjects final
    {
    public:
        // NOTE: module がまだロードされているうちに、module が作った実体を破棄して表から外す。戻り値は捨てた数
        static std::size_t ReleaseOwnedBy(Core::ModuleHandle module);
        // NOTE: アンロード前の取り残し確認に使う、module が作った実体の数
        [[nodiscard]] static std::size_t CountOwnedBy(Core::ModuleHandle module);
        [[nodiscard]] static std::size_t Count();
    };
}
