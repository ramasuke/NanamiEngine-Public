#pragma once
#include <optional>

#include <glm/vec2.hpp>
#include "Scripts/Core/Game/PlayerAvatar/SwordMan/State/Transition/SwordManControlGuideFocus.h"

namespace GameCore::PlayerAvatar::SwordMan
{
    // NOTE: 指示を受けて描く操作ガイドの側
    class IControlGuideFocusPresentation
    {
    public:
        virtual ~IControlGuideFocusPresentation() = default;

        [[nodiscard]] virtual const SwordManControlGuideFocusState& Current() const = 0;
        virtual void ReportFocusAnchor(const std::optional<glm::vec2>& anchor) = 0;
    };
}
