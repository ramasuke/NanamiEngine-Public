#include "Friendly_Behaviour_TickContext.h"

#include "Scripts/Core/Game/Game.h"
#include <Engine/Module/Component/Animator/Animator.h>
#include "Scripts/GamePlay/Ui/NpcChatting/Ui_NpcChatting.h"
#include "Scripts/Core/Game/PlayerAvatar/PlayerAvatar.h"
#include "Scripts/Core/Game/Scene/Main/Group/Main_GameSceneGroup.h"
#include "Scripts/Core/Game/Scene/Sub/Content/ChattingUI/ChattingUIScene.h"
#include "Scripts/Core/Game/Scene/Sub/Group/Sub_GameSceneGroup.h"
#include "Scripts/Core/Game/Scene/Sub/Type/SubSceneType.h"
#include <Engine/Module/Physics/Component/RigidBody/Engine_Physics_RigidBody.h>

namespace GameCore::Npc::Friendly::Behaviour::Action
{
    TickContext::TickContext(
        std::string npcName,
        const std::weak_ptr<NanamiEngine::Module::GameObject::IGameObject>& ownGameObject,
        const std::weak_ptr<GamePlay::Ui::BillBoardNpcChatIcon>& ownChatIcon,
        bool& isChatting,
        const std::unique_ptr<NanamiEngine::Module::BlackBoard::ParameterGroup>& parameters)
        : npcName_      (std::move(npcName))
        , ownGameObject_(ownGameObject   )
        , ownChatIcon_  (ownChatIcon)
        , npcAnimator_  (ownGameObject.lock()->Components().Catch<NanamiEngine::Module::Component::Animator>())
        , npcRigidBody_ (ownGameObject.lock()->Components().Catch<NanamiEngine::Module::Component::RigidBody>())
        , isChatting_   (isChatting        )
        , parameters_   (parameters        )
    {
        
    }

    TickContext::~TickContext() = default;

    NanamiEngine::Module::GameObject::Transform& TickContext::NpcTransform() const
    {
        return ownGameObject_.lock()->Transform();
    }

    const GamePlay::Ui::NpcChatting& TickContext::ChatUi() const
    {
        const auto& subScenes = Game::Instance().SubScenes();
        const auto& chattingUIScene = subScenes.Catch<Scene::Sub::ChattingUIScene>(Scene::Sub::SceneType::ChattingUI);
        return chattingUIScene->Context().Npc();
    }

    std::shared_ptr<IPlayerAvatar> TickContext::Player() const
    {
        return PlayerAvatar::Owner();
    }

    const PlayerAvatar::IQuestGroup& TickContext::PlayerQuest() const
    {
        return Player()->PlayerStatus().Quest();
    }

    const PlayerAvatar::Quest::ICompleteQuestGroup& TickContext::PlayerCompleteQuest() const
    {
        return Player()->PlayerStatus().CompletedQuest();
    }
}
