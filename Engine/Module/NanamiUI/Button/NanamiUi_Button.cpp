#include "NanamiUi_Button.h"
#include <DxLib.h>

#include "Engine/Module/NanamiUI/NanamiUi_IInteractivableRenderer.h"
#include "Engine/Module/GameObject/Transform/Transform.h"
#include "Engine/Module/Serialization/Engine_Module_SerializationRegistration.h"

namespace
{
    NanamiEngine::Module::NanamiUi::Button::InputGate buttonInputGate = nullptr;
}

namespace NanamiEngine::Module
{
    void NanamiUi::Button::OnAwake()
    {
        renderer_ = Components().Catch<IInteractivableRenderer>();  
    }

    void NanamiUi::Button::SetInputGate(const InputGate gate)
    {
        buttonInputGate = gate;
    }

    void NanamiUi::Button::ReleaseInput()
    {
        isPressing_ = false;
        if (!isHovering_)
            return;

        isHovering_ = false;
        onHoverExit.OnNext(R4::Unit{});
        if (const auto renderer = renderer_.lock(); renderer && onIdleSprite_)
            renderer->SetSprite(onIdleSprite_.get());
    }

    void NanamiUi::Button::OnUpdate()
    {
        if (buttonInputGate && !buttonInputGate(*this))
        {
            ReleaseInput();
            return;
        }

        TryHover();
        TryClick();
        TryRelease();
    }

    void NanamiUi::Button::TryClick()
    {
        if (!CheckInnerMousePointer() || isPressing_)
            return;

        MouseState state{};
        bool isClick = false;

        switch (GetMouseInput())
        {
        case MOUSE_INPUT_LEFT:
            state = MouseState::LeftClick;
            isClick = true;
            break;
        case MOUSE_INPUT_MIDDLE:
            state = MouseState::MiddleClick;
            isClick = true;
            break;
        case MOUSE_INPUT_RIGHT:
            state = MouseState::RightClick;
            isClick = true;
            break;
        default:
            break;
        }

        if (!isClick)
            return;

        isPressing_ = true;
        onClick.OnNext(state);
    }
    
    void NanamiUi::Button::TryHover()
    {
        bool isInside = CheckInnerMousePointer();

        if (isInside && !isHovering_)
        {
            isHovering_ = true;
            onHover.OnNext(R4::Unit{});
            if (const auto renderer = renderer_.lock(); renderer && onHoverSprite_)
                renderer->SetSprite(onHoverSprite_.get());
        }
        else if (!isInside && isHovering_)
        {
            isHovering_ = false;
            onHoverExit.OnNext(R4::Unit{});
            if (const auto renderer = renderer_.lock(); renderer && onIdleSprite_)
                renderer->SetSprite(onIdleSprite_.get());
        }
    }

    void NanamiUi::Button::TryRelease()
    {
        if (!isPressing_)
            return;

        if (GetMouseInput() != 0)
            return;

        isPressing_ = false;
        onRelease.OnNext(R4::Unit{});
    }

    void NanamiUi::Button::OnDrawGui()
    {
        float evevntArea[2] = { eventAreaSize_.x, eventAreaSize_.y };
        if (ImGui::InputFloat2("eventAreaSize", evevntArea))
        {
            eventAreaSize_.x = evevntArea[0];
            eventAreaSize_.y = evevntArea[1];
        }
        const auto& position = Transform().GetWorldPos();
        DrawBox(
            position.x - eventAreaSize_.x,
            position.y - eventAreaSize_.y,
            position.x + eventAreaSize_.x,
            position.y + eventAreaSize_.y,
            GetColor(0, 255, 0),
            false
        );
        LibCore::ImGuiHelper::OnDrawInputField("onIdleSprite_", onIdleSprite_);
        LibCore::ImGuiHelper::OnDrawInputField("onHoverSprite_", onHoverSprite_);
    }

    bool NanamiUi::Button::CheckInnerMousePointer() const
    {
        int mouseX, mouseY;
        GetMousePoint(&mouseX, &mouseY);

        const auto& position = Transform().GetWorldPos();

        return position.x - eventAreaSize_.x < mouseX &&
               position.x + eventAreaSize_.x > mouseX &&
               position.y - eventAreaSize_.y < mouseY &&
               position.y + eventAreaSize_.y > mouseY;
    }
}

#pragma region SerializationMacro
// NOTE: 登録名は保存済みファイルに型名として残るので綴りを変えず、ここで名前を見えるようにする
namespace NanamiUi = NanamiEngine::Module::NanamiUi;
ENGINE_REGISTER_COMPONENT(NanamiUi::Button);
#pragma endregion
