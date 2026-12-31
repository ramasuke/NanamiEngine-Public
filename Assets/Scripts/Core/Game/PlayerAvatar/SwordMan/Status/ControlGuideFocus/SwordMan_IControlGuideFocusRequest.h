#pragma once
#include <optional>

#include <glm/vec2.hpp>
#include "Scripts/Core/Game/PlayerAvatar/SwordMan/State/Transition/SwordManControlGuideFocus.h"

namespace GameCore::PlayerAvatar::SwordMan
{
    // NOTE: 操作ガイドに「次に押させたい操作」を指示するチュートリアルの側
    class IControlGuideFocusRequest
    {
    public:
        virtual ~IControlGuideFocusRequest() = default;

        virtual void SetFocus(SwordManControlGuideFocus target) = 0;
        virtual void MarkCleared() = 0;
        virtual void ClearFocus () = 0;
        // NOTE: ガイドが報告した強調中の行の画面座標。行が出ていなければ空
        [[nodiscard]] virtual const std::optional<glm::vec2>& FocusAnchor() const = 0;
    };
}
