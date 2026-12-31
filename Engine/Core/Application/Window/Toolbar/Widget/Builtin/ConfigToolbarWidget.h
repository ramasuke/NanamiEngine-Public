#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include "Engine/Core/Application/Window/Toolbar/Widget/IEditorToolbarWidget.h"

namespace NanamiEngine::Core::Toolbar
{
    // NOTE: Config ボタンと、各設定のタブ
    class NANAMI_API ConfigToolbarWidget final : public IEditorToolbarWidget
    {
    public:
        void OnDraw(EditorToolbarWidgetContext& context) override;
    };
}
