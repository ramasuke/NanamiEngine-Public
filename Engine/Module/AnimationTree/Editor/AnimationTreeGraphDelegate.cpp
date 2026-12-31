#include "AnimationTreeGraphDelegate.h"

#include <algorithm>
#include <cstdio>
#include <ranges>

#include <imgui_internal.h>
#include "Engine/LibCore/ImGui/Helper/ImGuiHelper.h"
#include "Engine/Module/AnimationTree/AnimationTree.h"
#include "Engine/Module/AnimationTree/Node/ClipNode/AnimationClipNode.h"
#include "Engine/Module/Gui/Graph/Editor/GraphEditorHost.h"

namespace NanamiEngine::Module::AnimationTree
{
    namespace
    {
        constexpr ImU32 K_ENTRY_HEADER_COLOR     = IM_COL32(56 , 150, 90 , 255);
        constexpr ImU32 K_ANY_STATE_HEADER_COLOR = IM_COL32(52 , 120, 200, 255);
        constexpr ImU32 K_CLIP_HEADER_COLOR      = IM_COL32(120, 90 , 170, 255);

        constexpr ImU32 K_SELECTED_LINK_COLOR    = IM_COL32(255, 210, 90 , 255);
        constexpr ImU32 K_BLENDING_LINK_COLOR    = IM_COL32(255, 150, 40 , 255);

        constexpr ImU32 K_DETAIL_TEXT_COLOR      = IM_COL32(200, 200, 210, 255);
        constexpr ImU32 K_PLAYING_BORDER_COLOR   = IM_COL32(255, 210, 60 , 255);
        constexpr ImU32 K_FADEOUT_BORDER_COLOR   = IM_COL32(160, 140, 220, 255);
        constexpr ImU32 K_PROGRESS_BG_COLOR      = IM_COL32(20 , 20 , 20 , 230);
        constexpr ImU32 K_PROGRESS_FILL_COLOR    = IM_COL32(80 , 200, 120, 255);
    }

    void AnimationTreeGraphDelegate::Draw(AnimationTree& tree, Gui::Graph::GraphEditorHost& host, const bool readOnly)
    {
        tree_ = &tree;
        DrawFrame(host, readOnly);
    }

    void AnimationTreeGraphDelegate::Rebuild()
    {
        nodes_  .clear();
        names_  .clear();
        sizes_  .clear();
        indexOf_.clear();
        links_  .clear();

        auto addNode = [this](const std::shared_ptr<IAnimationNode>& node)
        {
            if (!node)
                return;
            
            indexOf_[node.get()] = nodes_.size();
            nodes_.push_back(node);
            names_.push_back(node->GraphNodeName());
            sizes_.push_back(MeasureNodeSize(names_.back(), node->GraphNodeDetail(), false));
        };
        addNode(tree_->entryNode_);
        addNode(tree_->visualAnyStateNode_);
        for (const auto& node : tree_->nodes_ | std::views::values)
            addNode(node);

        for (const auto& path : tree_->fromNodeNodePaths_)
            TryAddLinkEntry(path, false);
        for (const auto& path : tree_->fromAnyStateNodeNodePaths_)
            TryAddLinkEntry(path, true);
    }

    void AnimationTreeGraphDelegate::TryAddLinkEntry(const std::shared_ptr<AnimationNodePath>& path, const bool isFromAnyState)
    {
        if (!path)
            return;

        // NOTE: 旧形式のファイルは visualFromNode_ が空なので、実際の遷移元で代用する
        std::shared_ptr<IAnimationNode> from = path->GetVisualFromNode();
        if (!from)
            from = isFromAnyState ? std::static_pointer_cast<IAnimationNode>(tree_->visualAnyStateNode_) : path->GetFromNode();

        const GraphEditor::NodeIndex fromIndex = IndexOf(from);
        const GraphEditor::NodeIndex toIndex   = IndexOf(path->GetTargetNode());
        if (fromIndex == static_cast<GraphEditor::NodeIndex>(-1) || toIndex == static_cast<GraphEditor::NodeIndex>(-1))
            return;

        links_.push_back(LinkEntry{ path, fromIndex, toIndex, isFromAnyState });
    }

    // WARNING: GraphEditor は AllowedLink(遷移先, 遷移元) の順で渡してくる
    bool AnimationTreeGraphDelegate::AllowedLink(const GraphEditor::NodeIndex from, const GraphEditor::NodeIndex to)
    {
        const GraphEditor::NodeIndex target = from;
        const GraphEditor::NodeIndex source = to;
        if (readOnly_ || target == source || KindOf(target) != TEMPLATE_CLIP)
            return false;

        return std::ranges::none_of(links_, [&](const LinkEntry& link) { return link.from == source && link.to == target; });
    }

    Guid AnimationTreeGraphDelegate::NodeGuid(const GraphEditor::NodeIndex nodeIndex) const
    {
        return nodes_[nodeIndex]->GetGuid();
    }

    std::weak_ptr<Object::IObject> AnimationTreeGraphDelegate::InspectTarget(const GraphEditor::NodeIndex nodeIndex) const
    {
        return nodes_[nodeIndex];
    }

    void AnimationTreeGraphDelegate::OnNodeSelected(GraphEditor::NodeIndex)
    {
        selectedPath_.reset();
    }

    void AnimationTreeGraphDelegate::MoveSelectedNodes(const ImVec2 delta)
    {
        if (readOnly_)
            return;

        for (GraphEditor::NodeIndex i = 0; i < nodes_.size(); ++i)
        {
            if (IsSelected(i))
                nodes_[i]->SetPosition(nodes_[i]->Position() + glm::vec2(delta.x, delta.y));
        }
    }

    void AnimationTreeGraphDelegate::AddLink(
        const GraphEditor::NodeIndex inputNodeIndex,
        GraphEditor::SlotIndex,
        const GraphEditor::NodeIndex outputNodeIndex,
        GraphEditor::SlotIndex)
    {
        if (readOnly_ || inputNodeIndex >= nodes_.size() || outputNodeIndex >= nodes_.size())
            return;

        const auto& source = nodes_[inputNodeIndex];
        const auto& target = nodes_[outputNodeIndex];
        const bool isFromAnyState = source == tree_->visualAnyStateNode_;

        const auto path = std::make_shared<AnimationNodePath>();
        path->SetFromNodeForGraphEditorGui(source, source);
        path->SetTargetNode(target);
        (isFromAnyState ? tree_->fromAnyStateNodeNodePaths_ : tree_->fromNodeNodePaths_).push_back(path);

        // NOTE: 同じ Show 呼び出しの中で GetLinkCount / GetLink が続くので、キャッシュにも即反映する
        links_.push_back(LinkEntry{ path, inputNodeIndex, outputNodeIndex, isFromAnyState });
    }

    void AnimationTreeGraphDelegate::DelLink(const GraphEditor::LinkIndex linkIndex)
    {
        if (readOnly_ || linkIndex >= links_.size())
            return;

        const auto path = links_[linkIndex].path;
        links_.erase(links_.begin() + static_cast<std::ptrdiff_t>(linkIndex));
        DeletePath(path);
    }

    void AnimationTreeGraphDelegate::CustomDraw(ImDrawList* drawList, const ImRect rectangle, const GraphEditor::NodeIndex nodeIndex)
    {
        if (nodeIndex >= nodes_.size())
            return;

        const auto&  node     = nodes_[nodeIndex];
        const auto&  options  = host_->Options();
        const float  zoom     = Zoom();
        const float  fontSize = DetailFontSize();
        const ImRect frame    = NodeFrame(rectangle, zoom);
        const ImVec2 nodeMin  = frame.Min;
        const ImVec2 nodeMax  = frame.Max;

        DrawNodeDetail(drawList, rectangle, node->GraphNodeDetail(), K_DETAIL_TEXT_COLOR);

        // NOTE: 実行中の再生状態。末尾がメインで再生中の遷移先、それ以外はブレンドでフェードアウト中
        const auto& currentNodes = tree_->currentNodes_;
        const auto  it = std::ranges::find(currentNodes, node);
        if (it == currentNodes.end())
            return;

        const bool isPlaying = std::next(it) == currentNodes.end();
        const float outline  = 3.0f * zoom;
        drawList->AddRect(nodeMin - ImVec2(outline, outline), nodeMax + ImVec2(outline, outline),
                          isPlaying ? K_PLAYING_BORDER_COLOR : K_FADEOUT_BORDER_COLOR, options.mRounding * zoom, 0, outline);

        const auto* clip = dynamic_cast<const AnimationClipNode*>(node.get());
        if (!clip)
            return;

        const ClipProgress progress = clip->GetClipProgress();
        const ImVec2 barMin = ImVec2(nodeMin.x, nodeMax.y + 4.0f * zoom);
        const ImVec2 barMax = ImVec2(nodeMax.x, barMin.y + 6.0f * zoom);
        drawList->AddRectFilled(barMin, barMax, K_PROGRESS_BG_COLOR, 2.0f * zoom);
        drawList->AddRectFilled(barMin, ImVec2(barMin.x + (barMax.x - barMin.x) * progress.normalizedTime, barMax.y), K_PROGRESS_FILL_COLOR, 2.0f * zoom);

        if (fontSize >= 6.0f)
        {
            char label[64];
            snprintf(label, sizeof(label), "%.2f / %.2fs  blend %.2f", progress.duringSecs, progress.durationSecs, clip->GetBlendRate());
            drawList->AddText(Gui::Graph::FontForSize(fontSize), fontSize, ImVec2(barMin.x, barMax.y + 2.0f * zoom), IM_COL32_WHITE, label);
        }
    }

    void AnimationTreeGraphDelegate::OnRightClickNode(const GraphEditor::NodeIndex nodeIndex)
    {
        menuNode_ = nodes_[nodeIndex];
    }

    const size_t AnimationTreeGraphDelegate::GetTemplateCount()
    {
        return TEMPLATE_COUNT;
    }

    const GraphEditor::Template AnimationTreeGraphDelegate::GetTemplate(const GraphEditor::TemplateIndex index)
    {
        switch (index)
        {
        case TEMPLATE_ENTRY:     return Gui::Graph::MakeNodeTemplate(K_ENTRY_HEADER_COLOR    , 0, 1);
        case TEMPLATE_ANY_STATE: return Gui::Graph::MakeNodeTemplate(K_ANY_STATE_HEADER_COLOR, 0, 1);
        default:                 return Gui::Graph::MakeNodeTemplate(K_CLIP_HEADER_COLOR     , 1, 1);
        }
    }

    const size_t AnimationTreeGraphDelegate::GetNodeCount()
    {
        return nodes_.size();
    }

    const GraphEditor::Node AnimationTreeGraphDelegate::GetNode(const GraphEditor::NodeIndex index)
    {
        const glm::vec2 position = nodes_[index]->Position();
        const ImVec2    min(position.x, position.y);
        return GraphEditor::Node
        {
            names_[index].c_str(),
            KindOf(index),
            ImRect(min, min + sizes_[index]),
            IsSelected(index)
        };
    }

    const size_t AnimationTreeGraphDelegate::GetLinkCount()
    {
        return links_.size();
    }

    const GraphEditor::Link AnimationTreeGraphDelegate::GetLink(const GraphEditor::LinkIndex index)
    {
        const LinkEntry& link = links_[index];
        return GraphEditor::Link{ link.from, 0, link.to, 0 };
    }

    void AnimationTreeGraphDelegate::LinkClicked(const GraphEditor::LinkIndex linkIndex)
    {
        if (linkIndex >= links_.size())
            return;

        ClearNodeSelection();
        selectedPath_ = links_[linkIndex].path;
        Gui::Graph::ShowInInspector(links_[linkIndex].path);
    }

    void AnimationTreeGraphDelegate::OnRightClickLink(const GraphEditor::LinkIndex linkIndex)
    {
        menuPath_ = links_[linkIndex].path;
    }

    ImU32 AnimationTreeGraphDelegate::LinkColor(
        const GraphEditor::LinkIndex linkIndex, 
        const ImU32 defaultColor)
    {
        if (linkIndex >= links_.size())
            return defaultColor;

        const auto& path = links_[linkIndex].path;
        if (path == selectedPath_.lock())
            return K_SELECTED_LINK_COLOR;

        if (tree_->currentNodes_.size() >= 2 && path.get() == tree_->currentNodePath_)
            return K_BLENDING_LINK_COLOR;

        return defaultColor;
    }

    void AnimationTreeGraphDelegate::DrawBackgroundMenu()
    {
        if (readOnly_)
        {
            ImGui::TextDisabled("実行中のツリーは編集できません");
        }
        else if (ImGui::MenuItem("Add AnimationClipNode"))
        {
            const auto newNode = std::make_shared<AnimationClipNode>(glm::vec2(menuGraphPosition_.x, menuGraphPosition_.y));
            tree_->nodes_[newNode->GetGuid()] = newNode;
        }
        DrawFitAllMenuItem();
    }

    void AnimationTreeGraphDelegate::DrawNodeMenu()
    {
        const auto node = menuNode_.lock();
        if (node && ImGui::MenuItem("Show in Inspector"))
            Gui::Graph::ShowInInspector(node);

        // NOTE: Entry / AnyState はツリーに必ず 1つ必要
        const bool isClip = node && dynamic_cast<AnimationClipNode*>(node.get()) != nullptr;
        if (ImGui::MenuItem("Delete Node", "Del", false, !readOnly_ && isClip))
            DeleteNode(node);
        
        if (ImGui::MenuItem("Delete Selected Nodes", nullptr, false, !readOnly_ && !selectedNodes_.empty()))
            DeleteSelection();
    }

    void AnimationTreeGraphDelegate::DrawLinkMenu()
    {
        const auto path = menuPath_.lock();
        if (path && ImGui::MenuItem("Show in Inspector"))
        {
            ClearNodeSelection();
            selectedPath_ = path;
            Gui::Graph::ShowInInspector(path);
        }
        if (ImGui::MenuItem("Delete Transition", nullptr, false, !readOnly_ && path != nullptr))
            DeletePath(path);
    }

    void AnimationTreeGraphDelegate::DeleteSelection()
    {
        if (const auto path = selectedPath_.lock())
        {
            DeletePath(path);
            return;
        }

        std::vector<std::shared_ptr<IAnimationNode>> targets;
        for (GraphEditor::NodeIndex i = 0; i < nodes_.size(); ++i)
        {
            if (IsSelected(i) && KindOf(i) == TEMPLATE_CLIP)
                targets.push_back(nodes_[i]);
        }
        for (const auto& node : targets)
            DeleteNode(node);
    }

    void AnimationTreeGraphDelegate::DeleteNode(const std::shared_ptr<IAnimationNode>& node)
    {
        if (!node || !dynamic_cast<AnimationClipNode*>(node.get()))
            return;

        const Guid guid = node->GetGuid();
        tree_->nodes_.erase(guid);
        selectedNodes_.erase(guid);

        auto referencesNode = [&](const std::shared_ptr<AnimationNodePath>& path)
        {
            if (!path)
                return true;
            
            const auto from   = path->GetFromNode();
            const auto visual = path->GetVisualFromNode();
            const auto target = path->GetTargetNode();
            return !target || target == node || from == node || visual == node;
        };
        std::erase_if(tree_->fromNodeNodePaths_, referencesNode);
        std::erase_if(tree_->fromAnyStateNodeNodePaths_, referencesNode);
    }

    void AnimationTreeGraphDelegate::DeletePath(const std::shared_ptr<AnimationNodePath>& path)
    {
        if (!path)
            return;

        std::erase(tree_->fromNodeNodePaths_, path);
        std::erase(tree_->fromAnyStateNodeNodePaths_, path);
        if (selectedPath_.lock() == path)
            selectedPath_.reset();
    }

    GraphEditor::NodeIndex AnimationTreeGraphDelegate::IndexOf(const std::shared_ptr<IAnimationNode>& node) const
    {
        const auto it = indexOf_.find(node.get());
        return node && it != indexOf_.end() ? it->second : static_cast<GraphEditor::NodeIndex>(-1);
    }

    AnimationTreeGraphDelegate::TemplateKind AnimationTreeGraphDelegate::KindOf(const GraphEditor::NodeIndex nodeIndex) const
    {
        const auto* node = nodes_[nodeIndex].get();
        if (node == tree_->entryNode_.get())
            return TEMPLATE_ENTRY;
        
        if (node == tree_->visualAnyStateNode_.get())
            return TEMPLATE_ANY_STATE;
        
        return TEMPLATE_CLIP;
    }
}
