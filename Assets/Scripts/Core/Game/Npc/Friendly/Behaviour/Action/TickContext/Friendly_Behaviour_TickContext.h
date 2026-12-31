#pragma once
#include <memory>
#include <string>

namespace GameCore::PlayerAvatar::Quest
{
    class ICompleteQuestGroup;
}

namespace NanamiEngine::Module::Component
{
    class RigidBody;
}

namespace GamePlay::Ui
{
    class BillBoardNpcChatIcon;
}

namespace GameCore
{
    class IPlayerAvatar;
}

namespace GameCore::PlayerAvatar
{
    class IQuestGroup;
}

namespace NanamiEngine::Module::GameObject
{
    class Transform;
}

namespace NanamiEngine::Module::Component
{
    class Animator;
}

namespace NanamiEngine::Module::BlackBoard
{
    class ParameterGroup;
}

namespace GamePlay::Ui
{
    class NpcChatting;
}

namespace NanamiEngine::Module::GameObject
{
    class IGameObject;
}

namespace GameCore::Npc::Friendly::Behaviour::Action
{
    struct TickContext final
    {
        explicit TickContext(
            std::string npcName,
            const std::weak_ptr<NanamiEngine::Module::GameObject::IGameObject>& ownGameObject,
            const std::weak_ptr<GamePlay::Ui::BillBoardNpcChatIcon>& ownChatIcon,
            bool& isChatting,
            const std::unique_ptr<NanamiEngine::Module::BlackBoard::ParameterGroup>& parameters);
        ~TickContext();

        [[nodiscard]] bool&                                  IsChatting   () const { return isChatting_;      }
        [[nodiscard]] GamePlay::Ui::BillBoardNpcChatIcon&    OwnChatIcon  () const { return *ownChatIcon_  .lock(); }
        [[nodiscard]] NanamiEngine::Module::GameObject::IGameObject&         NpcGameObject() const { return *ownGameObject_.lock(); }
        [[nodiscard]] NanamiEngine::Module::GameObject::Transform&           NpcTransform () const;
        [[nodiscard]] NanamiEngine::Module::Component::Animator&             NpcAnimator  () const { return *npcAnimator_.lock(); }
        [[nodiscard]] NanamiEngine::Module::Component::RigidBody&            NpcRigidBody () const { return *npcRigidBody_.lock(); }
        [[nodiscard]] const std::string              & NpcName      () const { return npcName_;             }
        [[nodiscard]] const GamePlay::Ui::NpcChatting& ChatUi   () const;
        [[nodiscard]] const std::unique_ptr<NanamiEngine::Module::BlackBoard::ParameterGroup>& Parameter() const { return parameters_; }
        [[nodiscard]] std::shared_ptr<IPlayerAvatar> Player() const;
        [[nodiscard]] const PlayerAvatar::IQuestGroup& PlayerQuest() const;
        [[nodiscard]] const PlayerAvatar::Quest::ICompleteQuestGroup& PlayerCompleteQuest() const;
        
    private:
        const std::string npcName_;
        const std::weak_ptr<NanamiEngine::Module::GameObject::IGameObject> ownGameObject_;
        const std::weak_ptr<GamePlay::Ui::BillBoardNpcChatIcon> ownChatIcon_;
        const std::weak_ptr<NanamiEngine::Module::Component::Animator> npcAnimator_;
        const std::weak_ptr<NanamiEngine::Module::Component::RigidBody> npcRigidBody_;
        bool& isChatting_;
        const std::unique_ptr<NanamiEngine::Module::BlackBoard::ParameterGroup>& parameters_;
    };
}
