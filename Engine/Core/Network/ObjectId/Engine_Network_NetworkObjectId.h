#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include <cstdint>
#include <string>

#include <auto_unit/marker.h>
#include <cereal/cereal.hpp>
#include "Engine/Core/Network/PlayerId/PlayerId.h"

namespace NanamiEngine::Core::Network
{
    // NOTE: ネットワーク上で共有されるオブジェクトの識別子。bit16-23 が採番したピア、下位16bit がピア内インデックス
    // NOTE: 上位バイトは採番の衝突避けだけで、所有者を表さない
    struct NANAMI_API NetworkObjectId final
    {
        AUTO_UNIT_OF(NetworkObjectId, uint32_t, Comparable)

        static NetworkObjectId Invalid();

        template<typename Archive>
        void serialize(Archive& archive)
        {
            // NOTE: 保存済みのデータが持つ名前のまま読み書きする
            archive(cereal::make_nvp("networkObjectId_", value_));
        }

        [[nodiscard]] std::string ToString() const;

        void OnDrawGui();
    };
}
