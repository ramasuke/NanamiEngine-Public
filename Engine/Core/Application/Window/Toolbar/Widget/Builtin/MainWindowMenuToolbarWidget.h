#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include "Engine/Core/Application/Window/Toolbar/Widget/IEditorToolbarWidget.h"

namespace NanamiEngine::Core::Toolbar
{
    // NOTE: 登録済みの MainWindow に切り替えるメニュー
    class NANAMI_API MainWindowMenuToolbarWidget final : public IEditorToolbarWidget
    {
    public:
        void OnDraw(EditorToolbarWidgetContext& context) override;
    };
}
