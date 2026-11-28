#pragma once
#include "Engine/Core/Api/NanamiApi.h"

namespace NanamiEngine::R4
{
    // NOTE: R3 の Unit にあたる、値なしの通知用構造体
    struct NANAMI_API Unit final
    {
        friend constexpr bool operator==(Unit, Unit) { return true; }
    };
}
