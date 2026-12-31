#include "Prop_IslandPedestial.h"

#include <Engine/Module/Scene/GameObject/Helper/GameObject.h>
#include "Scripts/Core/Game/PlayerAvatar/IPlayerAvatar.h"
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace GamePlay::Prop
{
    void IslandPedestial::OnAwake()
    {
        
    }

    void IslandPedestial::OnStart()
    {
        collisionListener_->OnTriggerEnterAsObservable().Subscribe(
            [this](const NanamiEngine::Module::Component::CollisionListener::CollisionEnter collision)
        {
            const auto gameObject = collision.second;
            const auto weakPlayerAvatar = gameObject->Components().Catch<GameCore::IPlayerAvatar>();
                
            const auto playerAvatar = weakPlayerAvatar.lock();
            if (!playerAvatar || !playerAvatar->IsOwner())
                return;

            NanamiEngine::Scene::GameObject::Instantiate(stageSelectUiPrefab_.get(), glm::vec3(0.0f, 0.0f, 0.0f));
        }).AddTo(this);
    }

    void IslandPedestial::OnDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("stageSelectUiPrefab_", stageSelectUiPrefab_);
        LibCore::ImGuiHelper::OnDrawInputField("collisionListener_", collisionListener_);
    }
}

#pragma region SerializationMacro
ENGINE_REGISTER_COMPONENT(GamePlay::Prop::IslandPedestial);
#pragma endregion
