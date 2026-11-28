#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include <functional>
#include <memory>

#include "GraphEditor.h"
#include "../../../../Core/Object/IObject.h"

namespace NanamiEngine::Module::Gui::Graph
{
    // NOTE: ImGuizmo の GraphEditor を 1 枚のキャンバスとして描画するホスト
    // NOTE: パン・ズームの ViewState はセッション中だけ保持し、保存しない
    class NANAMI_API GraphEditorHost final
    {
    public:
        GraphEditorHost();

        // NOTE: ツールバーとキャンバスを現在のウィンドウの残り領域に描画する
        // NOTE: readOnly ならノードの移動・リンク編集を禁止する
        void Draw(GraphEditor::Delegate& delegate, bool readOnly);

        // NOTE: 直前の Draw 時点の表示で、スクリーン座標をノード位置と同じグラフ座標に変換する
        [[nodiscard]] ImVec2 ScreenToGraph(const ImVec2& screenPosition) const;

        // NOTE: 次の Draw で全ノードか、selectedOnly なら選択中ノードが収まるように表示を合わせる
        void RequestFit(bool selectedOnly = false);

        // NOTE: 子ウィンドウを含むキャンバスのウィンドウがフォーカスされているか。キーボードショートカットの判定用
        [[nodiscard]] bool IsFocused() const { return isFocused_; }

        [[nodiscard]] GraphEditor::Options& Options() { return options_; }

        [[nodiscard]] float Zoom() const { return viewState_.mFactor; }

        // NOTE: 次の Draw だけ、ツールバーの右端に描くもの。readOnly では描かない
        void SetToolbarExtra(std::function<void()> drawExtra) { toolbarExtra_ = std::move(drawExtra); }

    private:
        void DrawToolbar(bool readOnly);

        GraphEditor::Options     options_;
        GraphEditor::ViewState   viewState_;
        GraphEditor::FitOnScreen fit_ = GraphEditor::Fit_AllNodes;
        ImVec2                   canvasOrigin_ = ImVec2(0, 0);
        bool                     showMinimap_  = true;
        bool                     isFocused_    = false;
        std::function<void()>    toolbarExtra_;
    };

    // NOTE: 入出力スロット名を持たない、ノードの見た目テンプレートを作る
    [[nodiscard]] NANAMI_API GraphEditor::Template MakeNodeTemplate(ImU32 headerColor, ImU8 inputCount, ImU8 outputCount);

    // NOTE: その大きさで描く文字のフォント。既定フォントより大きければ大きいフォントを返す
    [[nodiscard]] NANAMI_API ImFont* FontForSize(float pixelSize);

    // NOTE: 開いている全 InspectorWindow に対象を表示させる
    NANAMI_API void ShowInInspector(const std::weak_ptr<Object::IObject>& object);
}
