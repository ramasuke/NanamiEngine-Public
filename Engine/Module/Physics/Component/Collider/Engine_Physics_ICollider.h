#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include <optional>
#include <utility>
#include <glm/vec3.hpp>

namespace NanamiEngine::Module::Physics
{
    class NANAMI_API ICollider
    {
    public:
        virtual ~ICollider() = default;
        // NOTE: この Collider の形状のワールド空間AABB(first=min, second=max)。Body が無ければ nullopt
        [[nodiscard]] virtual std::optional<std::pair<glm::vec3, glm::vec3>> WorldBounds() const = 0;
        [[nodiscard]] virtual std::optional<glm::vec3> CenterOfMassPosition() const = 0;
    };
}
