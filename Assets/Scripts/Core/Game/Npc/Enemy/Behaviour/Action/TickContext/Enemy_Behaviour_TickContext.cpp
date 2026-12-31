#include "Enemy_Behaviour_TickContext.h"

#include <Engine/Module/Component/Animator/Animator.h>
#include <Engine/Module/Physics/Component/RigidBody/Engine_Physics_RigidBody.h>
#include "Scripts/Core/Game/Game.h"
#include "Scripts/GamePlay/Ui/NpcChatting/Ui_NpcChatting.h"
#include "Scripts/Core/Game/PlayerAvatar/IPlayerAvatar.h"
#include "Scripts/Core/Game/PlayerAvatar/PlayerAvatar.h"
#include "Scripts/Core/Game/PlayerAvatar/Quest/Completed/PlayerAvatar_IComplteQuestGroup.h"
#include "Scripts/Core/Game/PlayerAvatar/Status/IPlayerAvatarStatus.h"
#include "Scripts/Core/Game/Scene/Main/Group/Main_GameSceneGroup.h"
#include "Scripts/Core/Game/Scene/Sub/Content/ChattingUI/ChattingUIScene.h"
#include "Scripts/Core/Game/Scene/Sub/Group/Sub_GameSceneGroup.h"
#include "Scripts/Core/Game/Scene/Sub/Type/SubSceneType.h"
#include "Scripts/Core/Game/Npc/Enemy/Status/EnemyStatus.h"

namespace GameCore::Npc::Enemy::Behaviour::Action
{
    TickContext::TickContext(
        const std::weak_ptr<NanamiEngine::Module::GameObject::IGameObject>& enemyGameObject,
        NanamiEngine::Core::Network::SyncParam<class EnemyStatus>& enemyStatus,
        const std::unique_ptr<NanamiEngine::Module::BlackBoard::ParameterGroup>& parameters,
        const std::shared_ptr<std::queue<std::unique_ptr<IDamage>>>& onDamagedStack,
        IShowHealthGaugeProvider* const showHealthGaugeProvider,
        const NanamiEngine::Core::Network::NetworkObjectId networkObjectId,
        const bool isNetworkAuthority,
        std::optional<Damage::FlinchPower>& pendingFlinchPower,
        const std::uint64_t tickIndex)
            : enemyGameObject_  (enemyGameObject)
            , enemyAnimator_    (enemyGameObject.lock()->Components().Catch<NanamiEngine::Module::Component::Animator>())
            , enemyRigidBody_   (enemyGameObject.lock()->Components().Catch<NanamiEngine::Module::Component::RigidBody>())
            , enemyStatus_      (enemyStatus       )
            , parameters_       (parameters        )
            , onDamagedStack_   (onDamagedStack    )
            , showHealthGaugeProvider_(showHealthGaugeProvider)
            , networkObjectId_  (networkObjectId   )
            , isNetworkAuthority_(isNetworkAuthority)
            , pendingFlinchPower_(pendingFlinchPower)
            , tickIndex_        (tickIndex         )
    {
        
    }

    TickContext::~TickContext() = default;

    NanamiEngine::Module::GameObject::Transform& TickContext::EnemyTransform() const
    {
        return enemyGameObject_ .lock()->Transform();
    }

    std::shared_ptr<IPlayerAvatar> TickContext::Player() const
    {
        return PlayerAvatar::Owner();
    }

    const std::vector<std::weak_ptr<IPlayerAvatar>>& TickContext::AllPlayer()
    {
        return IPlayerAvatar::PlayerAvatars();
    }

    bool TickContext::NearestPlayerPosition(const glm::vec3& from, glm::vec3& out) const
    {
        bool  found     = false;
        float nearestSq = 0.0f;
        for (const auto& weakPlayer : AllPlayer())
        {
            const auto player = weakPlayer.lock();
            if (!player)
                continue;

            const glm::vec3 pos = player->PlayerTransform().GetWorldPos();
            const float dx = pos.x - from.x;
            const float dz = pos.z - from.z;
            const float distSq = dx * dx + dz * dz;
            if (found && distSq >= nearestSq)
                continue;

            found     = true;
            nearestSq = distSq;
            out       = pos;
        }
        return found;
    }

    const PlayerAvatar::IQuestGroup& TickContext::PlayerQuest() const
    {
        return Player()->PlayerStatus().Quest();
    }

    const PlayerAvatar::Quest::ICompleteQuestGroup& TickContext::PlayerCompleteQuest() const
    {
        return Player()->PlayerStatus().CompletedQuest();
    }

    const GamePlay::Ui::NpcChatting& TickContext::ChatUi() const
    {
        const auto& subScenes = Game::Instance().SubScenes();
        const auto& chattingUIScene = subScenes.Catch<Scene::Sub::ChattingUIScene>(Scene::Sub::SceneType::ChattingUI);
        return chattingUIScene->Context().Npc();
    }
}
