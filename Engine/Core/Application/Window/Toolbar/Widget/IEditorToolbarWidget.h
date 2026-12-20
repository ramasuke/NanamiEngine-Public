#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include "EditorToolbarWidgetContext.h"

namespace NanamiEngine::Core::Toolbar
{
    // NOTE: エディタのツールバーに並ぶ 1 要素。REGISTER_EDITOR_TOOLBAR_WIDGET で登録する
    class NANAMI_API IEditorToolbarWidget
    {
    public:
        virtual ~IEditorToolbarWidget() = default;

        // NOTE: false の間は OnDraw を呼ばず、場所も詰める
        [[nodiscard]] virtual bool IsVisible() const { return true; }
        // NOTE: 毎フレーム OnDraw より前に呼ぶ。IsVisible に関係なく呼ぶので、隠れていても進めたい処理はここに置く
        virtual void OnUpdate() {}
        virtual void OnDraw(EditorToolbarWidgetContext& context) = 0;
    };
}
