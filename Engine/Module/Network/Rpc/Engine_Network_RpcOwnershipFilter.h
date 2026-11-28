#pragma once

namespace NanamiEngine::Module::Network
{
    // NOTE: 対象NetworkObjectIdの所有者を基準に、ハンドラを呼ぶかどうかを決める
    enum class RpcOwnershipFilter
    {
        None,        // 全クライアントへの通知用に、所有者判定を行わず常に呼ぶ
        SkipIfOwner, // 所有者以外への通知用に、自分が所有者の場合は無視する
        OnlyIfOwner, // 所有者への要求用に、自分が所有者の場合のみ呼ぶ
    };
}
