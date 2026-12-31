#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include "Engine/Core/Application/Window/Toolbar/Widget/IEditorToolbarWidget.h"

namespace NanamiEngine::Core::Toolbar
{
    // NOTE: LocalPrefs を subPath ごとにまとめて編集するメニュー
    class NANAMI_API LocalPrefsToolbarWidget final : public IEditorToolbarWidget
    {
    public:
        void OnDraw(EditorToolbarWidgetContext& context) override;
    };
}
