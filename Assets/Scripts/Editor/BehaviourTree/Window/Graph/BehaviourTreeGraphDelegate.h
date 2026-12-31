#pragma once
#include <cstdint>
#include <memory>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include <Engine/Module/Gui/Graph/Editor/GraphDelegateBase.h>
#include "Scripts/Editor/BehaviourTree/Window/Node/Npc_BehaviourNodeBase.h"

namespace NanamiEngine::Module::Gui::Graph
{
    class GraphEditorHost;
}

namespace Editor::Npc::Behaviour
{
    // NOTE: 敵と友好 NPC に共通の BehaviourTree を ImGuizmo GraphEditor に見せるアダプタ
    // NOTE: 切り離したサブツリーは浮きノードとして残す
    class BehaviourTreeGraphDelegate final : public NanamiEngine::Module::Gui::Graph::GraphDelegateBase
    {
    public:
        // NOTE: グラフを 1 フレーム描画する。detachedNodes は浮きノードの一覧で、作成・貼り付け・切り離しで増える
        // NOTE: readOnly なら選択と Inspector 表示だけで編集しない
        void Draw(const std::shared_ptr<NodeBase>& entryNode,
                  std::vector<std::shared_ptr<NodeBase>>& detachedNodes,
                  NanamiEngine::Module::Gui::Graph::GraphEditorHost& host,
                  bool readOnly);

        // NOTE: GraphEditor::Delegate の実装
        bool AllowedLink(GraphEditor::NodeIndex from, GraphEditor::NodeIndex to) override;
        void MoveSelectedNodes(ImVec2 delta) override;
        void AddLink(GraphEditor::NodeIndex inputNodeIndex, GraphEditor::SlotIndex inputSlotIndex,
                     GraphEditor::NodeIndex outputNodeIndex, GraphEditor::SlotIndex outputSlotIndex) override;
        void DelLink(GraphEditor::LinkIndex linkIndex) override;
        void CustomDraw(ImDrawList* drawList, ImRect rectangle, GraphEditor::NodeIndex nodeIndex) override;
        const size_t GetTemplateCount() override;
        const GraphEditor::Template GetTemplate(GraphEditor::TemplateIndex index) override;
        const size_t GetNodeCount() override;
        const GraphEditor::Node GetNode(GraphEditor::NodeIndex index) override;
        const size_t GetLinkCount() override;
        const GraphEditor::Link GetLink(GraphEditor::LinkIndex index) override;
        void NodeDoubleClicked(GraphEditor::NodeIndex nodeIndex) override;

    protected:
        // NOTE: GraphDelegateBase の実装
        void Rebuild() override;
        [[nodiscard]] Guid NodeGuid(GraphEditor::NodeIndex nodeIndex) const override;
        [[nodiscard]] std::weak_ptr<NanamiEngine::Module::Object::IObject> InspectTarget(GraphEditor::NodeIndex nodeIndex) const override;
        void OnRightClickNode(GraphEditor::NodeIndex nodeIndex) override;
        void OnRightClickLink(GraphEditor::LinkIndex linkIndex) override;
        void DrawBackgroundMenu() override;
        void DrawToolbarItems() override;
        void DrawNodeMenu() override;
        void DrawLinkMenu() override;
        void DeleteSelection() override;

    private:
        static constexpr GraphEditor::NodeIndex INVALID_INDEX = static_cast<GraphEditor::NodeIndex>(-1);

        struct NodeEntry
        {
            std::shared_ptr<NodeBase> node;
            std::string               title;
            std::string               detail;
            ImVec2                    size;
            // NOTE: 葉だけの Sequence を畳んだときにリスト表示している子
            std::vector<std::shared_ptr<NodeBase>> rows;
            GraphEditor::NodeIndex    parent      = INVALID_INDEX;
            std::size_t               childOrder  = 0;
            std::size_t               siblingCount = 0;
            bool                      isDetached  = false;
        };

        struct LinkEntry
        {
            GraphEditor::NodeIndex parent;
            GraphEditor::NodeIndex child;
        };

        // NOTE: 直前に切り離した子。同じ親へ繋ぎ直したら元の順番と重みに戻す
        struct LastDetached
        {
            std::weak_ptr<NodeBase> parent;
            std::weak_ptr<NodeBase> child;
            ChildSlot               slot;
        };

        // NOTE: ノードの親子関係からリンク列と親情報を作り直す。ノード列と index は変えない
        void RebuildLinks();

        // NOTE: child を今の親か浮きノード一覧から外して浮きノードにする
        void Detach(const std::shared_ptr<NodeBase>& child);
        // NOTE: 浮きノードの child を parent に繋ぐ。子を 1 つしか持てない親の既存の子は浮きノードへ移す
        void Attach(const std::shared_ptr<NodeBase>& parent, const std::shared_ptr<NodeBase>& child);
        // NOTE: ノードを消す。keepChildren なら子は浮きノードとして残し、false ならサブツリーごと消す
        void DeleteNode(const std::shared_ptr<NodeBase>& node, bool keepChildren);
        void AddChildNode(const std::shared_ptr<NodeBase>& parent, const std::shared_ptr<NodeBase>& child);
        void AddDetachedNode(const std::shared_ptr<NodeBase>& node, const glm::vec2& position);

        // NOTE: 左→右のツリーに並べ直す。深さで X を決め、兄弟は上から実行順に並べる
        void AutoLayout();
        // NOTE: node をサブツリーごと (x, y) から並べ、次の兄弟を置ける y を返す
        float LayoutSubtree(const std::shared_ptr<NodeBase>& node, float x, float y, std::unordered_set<const NodeBase*>& visited);
        [[nodiscard]] ImVec2 NodeSize(const NodeBase* node) const;
        // NOTE: サブツリーの一番下にあるノードの下端の y
        [[nodiscard]] float SubtreeBottom(const std::shared_ptr<NodeBase>& root) const;

        // NOTE: 既定で畳んでリスト表示する、子が全部アクションの Sequence
        [[nodiscard]] static bool IsListSequence(const NodeBase& node);
        [[nodiscard]] bool IsFolded(const NodeBase& node) const;
        void ToggleFold(const NodeBase& node);
        // NOTE: 畳まれたノードの子へは降りずに集める
        void CollectVisible(const std::shared_ptr<NodeBase>& root,
                            std::vector<std::shared_ptr<NodeBase>>& out,
                            std::unordered_set<const NodeBase*>& visited) const;

        [[nodiscard]] GraphEditor::NodeIndex IndexOf(const NodeBase* node) const;
        [[nodiscard]] std::shared_ptr<NodeBase> ParentOf(const NodeBase* node) const;
        [[nodiscard]] bool IsEntry(const NodeBase* node) const { return node == entryNode_.get(); }

        std::shared_ptr<NodeBase>               entryNode_;
        std::vector<std::shared_ptr<NodeBase>>* detachedNodes_ = nullptr;

        std::vector<NodeEntry>                                        nodes_;
        std::unordered_map<const NodeBase*, GraphEditor::NodeIndex>   indexOf_;
        std::vector<LinkEntry>                                        links_;

        // NOTE: GraphEditor はドラッグ中ノード index を覚えるので、並び順は初めて見た順で固定する
        std::unordered_map<const NodeBase*, std::uint64_t> firstSeenOrder_;
        std::uint64_t                                      nextSeenOrder_ = 0;

        // NOTE: 既定の開閉を反転したノード
        std::unordered_set<Guid, GuidHash> toggled_;
        bool                               pendingLayout_ = false;

        LastDetached            lastDetached_;
        std::weak_ptr<NodeBase> menuNode_;
        std::weak_ptr<NodeBase> menuLinkChild_;
    };
}
