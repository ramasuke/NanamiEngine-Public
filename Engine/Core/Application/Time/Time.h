#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include <cstdint>

namespace NanamiEngine
{
    class NANAMI_API Time final
    {
    public:
        static void Update();
        static float DeltaTime();
        // NOTE: 前のフレームからの実際の秒数。timeScale も SkipNextFrame もかからないので、ロード中や時間を止めている間に動かす UI に使う
        static float UnscaledDeltaTime();
        static float CurrentTime();
        // NOTE: 起動してからの実際の経過秒。timeScale にもフレームにも縛られず、呼んだ瞬間の値を返す。スレッドセーフ
        static double RealtimeSinceStartup();
        // NOTE: Update() が呼ばれた回数。同じフレームかどうかの判定に使う
        static std::uint64_t FrameCount();
        static void SetTimeScale(float scale);
        static void SkipNextFrame();
        static float GetTimeScale();
        static float GetFixedAlpha();
        static void  SetFixedAlpha(float alpha);
        // NOTE: 物理の固定ステップ1回分の秒数。OnFixedUpdate / OnBeginPhysics 中はこちらを使う
        static float FixedDeltaTime();
        static void  SetFixedDeltaTime(float fixedDeltaTime);

    private:
        static long long lastTime_;
        static float deltaTime_;
        static float unscaledDeltaTime_;
        static float timeScale_;
        static float currentTime_;
        static int   isSkipNextFrame_;
        static float fixedAlpha_;
        static float fixedDeltaTime_;
        static std::uint64_t frameCount_;
    };
}
