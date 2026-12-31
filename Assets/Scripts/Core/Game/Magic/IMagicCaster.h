#pragma once
#include <memory>

#include <glm/vec3.hpp>
#include <glm/gtc/quaternion.hpp>
#include <Engine/Core/Network/ObjectId/Engine_Network_NetworkObjectId.h>

namespace NanamiEngine::Module::GameObject
{
    class IGameObject;
}

namespace NanamiEngine::Module::Asset
{
    class PrefabGameObjectFile;
}

namespace GameCore::Magic
{
    class IMagicCaster
    {
    public:
        virtual ~IMagicCaster() = default;
        [[nodiscard]] virtual std::shared_ptr<NanamiEngine::Module::GameObject::IGameObject> CasterObject() const = 0;
        [[nodiscard]] virtual glm::vec3 CastOrigin() const = 0;
        [[nodiscard]] virtual glm::quat CastRotation() const = 0;
        [[nodiscard]] virtual std::weak_ptr<NanamiEngine::Module::GameObject::IGameObject> AimTarget() const = 0;
        [[nodiscard]] virtual float SpellPowerRate() const = 0;
        [[nodiscard]] virtual NanamiEngine::Core::Network::NetworkObjectId CasterNetworkObjectId() const = 0;
        [[nodiscard]] virtual std::shared_ptr<NanamiEngine::Module::Asset::PrefabGameObjectFile> DealDamageTextPrefab() const = 0;
    };
}
