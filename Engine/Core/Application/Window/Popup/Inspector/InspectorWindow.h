#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include "Engine/Module/GameObject/Interface/IGameObject.h"
#include "Engine/Core/Application/Window/Popup/Interface/IPopupWindow.h"
#include "Engine/Core/Application/Window/Popup/Factory/PopupWindowFactory.h"

namespace NanamiEngine::Core::PopupWindow
{
    class NANAMI_API InspectorWindow final : public IPopupWindow
    {
    public:
        InspectorWindow();
        ::Guid& Guid()  override { return guid_; }
        PopupWindowState OnDraw(PopupWindowDrawGuiContext context)   override;
        void TryAddDisplayObject(const std::weak_ptr<Module::Object::IObject>& gameObject);

        [[nodiscard]] std::weak_ptr<Module::Object::IObject> DisplayObject()   const { return displayGameObject_; }
        [[nodiscard]] int                                    SelectionOrder() const { return selectionOrder_; }

    private:
        static int counter_;
        static int selectionCounter_;
        int id_;
        int selectionOrder_ = 0;
        ::Guid guid_;
        std::weak_ptr<Module::Object::IObject> displayGameObject_;
        bool isLockedContent_ = false;
    };
    
    REGISTER_POPUP_WINDOW(InspectorWindow, "General");
}
