#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include <cstdint>
#include <string>
#include <vector>

#include "Engine/Core/Network/Packet/NetworkSystem_Packet.h"

namespace NanamiEngine::Module::Network
{
    enum class PacketDirection
    {
        Send,
        Receive,
    };

    struct NANAMI_API PacketLogRecord
    {
        PacketDirection direction;
        Core::Network::PacketType rawType;
        std::string typeName;
        Core::Network::DeliveryMode delivery;
        std::size_t byteSize;
        double timestamp;
    };

    // NOTE: 以下はすべてスレッドセーフ

    // NOTE: パケットの送受信を記録し、同じ内容を Module::Log で EngineLog にも流す
    NANAMI_API void LogPacket(PacketDirection direction, Core::Network::PacketType rawType,
                   Core::Network::DeliveryMode delivery, std::size_t byteSize);

    // NOTE: ログ履歴のスナップショットを返す
    NANAMI_API std::vector<PacketLogRecord> PacketLogHistory();
    NANAMI_API void ClearPacketLogHistory();
}
