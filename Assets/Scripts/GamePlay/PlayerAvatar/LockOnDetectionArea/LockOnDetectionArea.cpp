#include "LockOnDetectionArea.h"

#include "Scripts/Core/Game/PlayerAvatar/LockOnTarget/ILockOnTarget.h"
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace GamePlay::PlayerAvatar
{
    void LockOnDetectionArea::OnTriggerEnter(
        const NanamiEngine::Module::Physics::Manifold& contactManifold,
        const std::shared_ptr<NanamiEngine::Module::GameObject::IGameObject>& gameObject)
    {
        if (gameObject->Components().Catch<GameCore::PlayerAvatar::ILockOnTarget>().expired())
            return;

        candidates_.push_back(gameObject);
    }

    void LockOnDetectionArea::OnTriggerExit(const std::shared_ptr<NanamiEngine::Module::GameObject::IGameObject>& gameObject)
    {
        // NOTE: 相手が先に破棄されていると null で届く
        if (!gameObject)
            return;

        std::erase_if(candidates_, [&](const std::weak_ptr<NanamiEngine::Module::GameObject::IGameObject>& w)
        {
            return w.lock() == gameObject;
        });
    }

    const std::vector<std::weak_ptr<NanamiEngine::Module::GameObject::IGameObject>>& LockOnDetectionArea::Candidates() const
    {
        auto& candidates = const_cast<std::vector<std::weak_ptr<NanamiEngine::Module::GameObject::IGameObject>>&>(candidates_);
        std::erase_if(candidates, [](const std::weak_ptr<NanamiEngine::Module::GameObject::IGameObject>& w) { return w.expired(); });
        return candidates_;
    }

    void LockOnDetectionArea::OnDrawGui()
    {
        ImGui::TextUnformatted("Lock On Detection Area");
        ImGui::Text("Candidates: %d", static_cast<int>(candidates_.size()));
        ImGui::Separator();
    }
}

#pragma region SerializationMacro
ENGINE_REGISTER_COMPONENT(GamePlay::PlayerAvatar::LockOnDetectionArea);
#pragma endregion
