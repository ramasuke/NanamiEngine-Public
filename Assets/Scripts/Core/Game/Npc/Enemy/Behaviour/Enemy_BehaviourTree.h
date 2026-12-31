#pragma once
#include <Engine/Core/Network/Object/Creator/NetworkParamCreator.h>
#include <Engine/Core/Object/IObject.h>
#include "Scripts/Core/Game/Npc/Enemy/Behaviour/Action/TickContext/Enemy_Behaviour_TickContext.h"

namespace NanamiEngine::Module::BlackBoard
{
    class ParameterGroup;
}

namespace NanamiEngine::Module::Gui::Graph
{
    class GraphEditorHost;
}

namespace Editor::Npc::Behaviour
{
    class EntryNode;
    class NodeBase;
    class BehaviourTreeGraphDelegate;
}

namespace GameCore::Npc::Enemy
{
    class BehaviourTree final : public NanamiEngine::Module::Object::IObject
    {
    public:
        explicit BehaviourTree(std::string filePath = "");
        ~BehaviourTree() override;

        void Tick(const std::weak_ptr<NanamiEngine::Module::GameObject::IGameObject>& enemyGameObject,
                  NanamiEngine::Core::Network::SyncParam<EnemyStatus>& enemyStatus,
                  const std::shared_ptr<std::queue<std::unique_ptr<IDamage>>>& onDamagedStack,
                  IShowHealthGaugeProvider* showHealthGaugeProvider,
                  NanamiEngine::Core::Network::NetworkObjectId networkObjectId,
                  bool isNetworkAuthority,
                  std::optional<Damage::FlinchPower>& pendingFlinchPower) const;
        void OnSave();
        void OnDrawGraphEditorGui(bool readOnly = false);
        void OnDrawGui() override;
        [[nodiscard]] const Guid& GetGuid() const override { return guid_; }
        [[nodiscard]] const std::string& GetFilePath() const { return filePath_; }
        [[nodiscard]] NanamiEngine::Module::BlackBoard::ParameterGroup& Parameters() const { return *parameters_; }
        
        
    private:
        std::string filePath_;
        Guid guid_;

        std::shared_ptr<Editor::Npc::Behaviour::EntryNode> entryNode_;
        std::vector<std::shared_ptr<Editor::Npc::Behaviour::NodeBase>> detachedNodes_;
        std::unique_ptr<NanamiEngine::Module::BlackBoard::ParameterGroup> parameters_;

        std::shared_ptr<NanamiEngine::Module::Gui::Graph::GraphEditorHost> graphHost_;
        std::shared_ptr<Editor::Npc::Behaviour::BehaviourTreeGraphDelegate> graphDelegate_;
        mutable std::uint64_t tickIndex_ = 0;
    };
}
