#pragma once

namespace GameCore::Npc::Friendly::Behaviour
{
    enum class TickStatus : int
    {
        Failure,   // ノードは失敗した
        Running,   // ノードはまだ処理中
        Success,   // ノードは成功した
        Abort      // 即座に止める強制中断
    };
}