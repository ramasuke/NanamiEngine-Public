#pragma once
#include "Engine/LibCore/Tween/Ease/Functor/EaseFunctor.h"

namespace LibCore::Tween
{
    inline EaseFunctor Ease(const EaseType easing)
    {
        return EaseFunctor{ easing };
    }

    // NOTE: Back系の行き過ぎ量を変える
    inline EaseFunctor Ease(const EaseType easing, const float overshoot)
    {
        return EaseFunctor{ easing, overshoot };
    }
}
