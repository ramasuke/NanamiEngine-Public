#include "FriendlyNpc.h"

#include <Engine/Core/Application/ApplicationBase.h>
#include <Engine/Module/Component/LookAtBone/LookAtBone.h>
#include <Engine/Module/Scene/GameObject/Helper/GameObject.h>
#include "Scripts/Core/Game/Npc/Friendly/Behaviour/Friendly_BehaviourTree.h"
#include "Scripts/Editor/Npc/Friendly/Behaviour/Window/RunningFriendlyBehaviourTreeWindow.h"
#include "Scripts/GamePlay/PlayerAvatar/HitShakeReceiver/PlayerHitShakeReceiver.h"
#include "Scripts/GamePlay/Npc/Friendly/Reaction/FriendlyNpcReaction.h"
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace GamePlay::Npc::Friendly
{
    FriendlyNpc::FriendlyNpc () = default;
    FriendlyNpc::~FriendlyNpc() = default;

    void FriendlyNpc::OnAwake()
    {
        reaction_ = RequireComponent<FriendlyNpcReaction>();
        RequireComponent<NanamiEngine::Module::Component::LookAtBone>();
        RequireComponent<PlayerAvatar::PlayerHitShakeReceiver>();

        if (friendlyNpcBehaviourFile_)
            behaviour_ = friendlyNpcBehaviourFile_->OnLoadCopyContent();
    }

    void FriendlyNpc::OnUpdate()
    {
        // NOTE: BehaviourTree が未設定か読み込みに失敗していれば何もしない
        if (!behaviour_)
            return;

        // NOTE: 驚いている間は歩きや会話の進行を止める
        if (const auto reaction = reaction_.lock(); reaction && reaction->IsReacting())
            return;

        behaviour_->Tick(name_,
                         Entity(),
                         billboardNpcChatIcon_.get(),
                        isChatting_);
    }

    void FriendlyNpc::OnInteractable()
    {
        billboardNpcChatIcon_->OnChattable();
    }

    void FriendlyNpc::OnExitInteractable()
    {
        billboardNpcChatIcon_->OnExitChattable();
    }

    void FriendlyNpc::OnInteract()
    {
        isChatting_ = true;
    }

    const NanamiEngine::Module::GameObject::Transform& FriendlyNpc::InteractableTransform() const
    {
        return Transform();
    }

    void FriendlyNpc::OnDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("name_"                    , name_                    );
        LibCore::ImGuiHelper::OnDrawInputField("friendlyNpcBehaviourFile_", friendlyNpcBehaviourFile_);
        LibCore::ImGuiHelper::OnDrawInputField("baseStatus_"              , baseStatus_              );
        LibCore::ImGuiHelper::OnDrawInputField("billboardNpcChatIcon_"    , billboardNpcChatIcon_    );

        if (behaviour_ && ImGui::Button("実行中のBehaviourTreeを表示"))
        {
            for (auto* window : NanamiEngine::Core::Application::ApplicationBase::PopupWindows().Catch<Editor::Npc::Friendly::RunningFriendlyBehaviourTreeWindow>())
                window->TryAddTarget(behaviour_);
        }
    }
}

#pragma region SerializationMacro
ENGINE_REGISTER_COMPONENT(GamePlay::Npc::Friendly::FriendlyNpc);
#pragma endregion
