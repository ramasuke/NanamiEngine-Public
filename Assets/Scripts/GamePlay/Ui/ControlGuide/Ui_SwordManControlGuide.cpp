#include "Ui_SwordManControlGuide.h"

#include <optional>

#include "Scripts/Core/Game/PlayerAvatar/Interactable/IPlayerInteractable.h"
#include "Scripts/Core/Game/PlayerAvatar/SwordMan/Status/ControlGuideFocus/SwordMan_IControlGuideFocusPresentation.h"
#include "Scripts/GamePlay/PlayerAvatar/SwordMan/SwordManAvatar.h"
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace GamePlay::Ui
{
    namespace
    {
        using GameCore::PlayerAvatar::PlayerAvatarInputDevice;
        using GameCore::PlayerAvatar::PlayerAvatarControlAcceptance;
        using GameCore::PlayerAvatar::SwordMan::SwordManAvatarInput;
        using GameCore::PlayerAvatar::PlayerAvatarInputPhase;
        using GameCore::PlayerAvatar::PlayerInteractKind;
        using GameCore::PlayerAvatar::SwordMan::SwordManAvatarStateAction;
        using GameCore::PlayerAvatar::SwordMan::SwordManAvatarStateType;
        using GameCore::PlayerAvatar::SwordMan::SwordManControlGuideFocus;
        using GameCore::PlayerAvatar::SwordMan::SwordManControlGuideFocusState;
    }

    class SwordManControlGuide::RequestCollector final : public GameCore::PlayerAvatar::SwordMan::ISwordManAvatarTransitionVisitor
    {
    public:
        [[nodiscard]] const RowRequests& Requests() const { return requests_; }

        void OnInput(const SwordManAvatarStateType to, const SwordManAvatarInput input, const PlayerAvatarInputPhase phase, const bool isUsable, bool) override
        {
            if (const auto label = TransitionLabel(to, phase))
                Offer(InputGlyph(input), *label, isUsable);
        }

        void Action(const SwordManAvatarStateAction action, const bool isUsable) override
        {
            switch (action)
            {
            case SwordManAvatarStateAction::Move:          Offer(Glyph::Move,           Label::Move,          isUsable); return;
            case SwordManAvatarStateAction::ComboAttack:   Offer(Glyph::Attack,         Label::Attack,        isUsable); return;
            case SwordManAvatarStateAction::LockOn:        Offer(Glyph::LockOn,         Label::LockOn,        isUsable); return;
            case SwordManAvatarStateAction::LockOnRelease: Offer(Glyph::LockOn,         Label::LockOnRelease, isUsable); return;
            case SwordManAvatarStateAction::CannonTurn:    Offer(Glyph::MoveHorizontal, Label::CannonTurn,    isUsable); return;
            case SwordManAvatarStateAction::CannonFire:    Offer(Glyph::Attack,         Label::CannonFire,    isUsable); return;
            // NOTE: アイテムの切替/使用は専用のアイテム欄が出すので、操作ガイドには行を持たない
            case SwordManAvatarStateAction::CycleItem:
            case SwordManAvatarStateAction::UseItem:       return;
            }
        }

        [[nodiscard]] static Row RowOf(const Label label)
        {
            switch (label)
            {
            case Label::Move:
            case Label::CannonTurn:          return Row::Move;
            case Label::Attack:
            case Label::DashAttack:
            case Label::JumpAttack:
            case Label::CannonFire:          return Row::Attack;
            case Label::ChargeAttackHold:
            case Label::ChargeAttackRelease: return Row::ChargeAttack;
            case Label::Run:                 return Row::Run;
            case Label::Jump:                return Row::Jump;
            case Label::AvoidRolling:        return Row::AvoidRolling;
            case Label::LockOn:
            case Label::LockOnRelease:       return Row::LockOn;
            case Label::Chat:
            case Label::WakeUp:
            case Label::Open:
            case Label::Gather:
            case Label::Read:
            case Label::Board:               return Row::Interact;
            }
            return Row::Move;
        }

    private:
        // NOTE: 同じ行に複数届いたら、先に届いた使える方を出す
        void Offer(const Glyph glyph, const Label label, const bool isUsable)
        {
            if (!isUsable && IsHiddenWhenUnusable(label))
                return;

            auto& request = requests_[static_cast<std::size_t>(RowOf(label))];
            if (request.isShown && (request.isUsable || !isUsable))
                return;
            request = RowRequest{ true, isUsable, glyph, label };
        }

        [[nodiscard]] static std::optional<Label> TransitionLabel(const SwordManAvatarStateType to, const PlayerAvatarInputPhase phase)
        {
            switch (to)
            {
            case SwordManAvatarStateType::Walk:
            case SwordManAvatarStateType::InjuredWalk:
                return phase == PlayerAvatarInputPhase::Holding ? std::optional(Label::Move) : std::nullopt;
            case SwordManAvatarStateType::Run:
            case SwordManAvatarStateType::InjuredRun:
                return phase == PlayerAvatarInputPhase::Holding ? std::optional(Label::Run) : std::nullopt;
            case SwordManAvatarStateType::Jump:                 return Label::Jump;
            case SwordManAvatarStateType::AvoidRolling:         return Label::AvoidRolling;
            case SwordManAvatarStateType::NormalAttack:
            case SwordManAvatarStateType::CounterAttack:
                return phase == PlayerAvatarInputPhase::Pressed ? std::optional(Label::Attack) : std::nullopt;
            case SwordManAvatarStateType::JumpAttackAir:
                return phase == PlayerAvatarInputPhase::Pressed ? std::optional(Label::JumpAttack) : std::nullopt;
            case SwordManAvatarStateType::DashAttack:           return Label::DashAttack;
            // NOTE: 押下で溜めへ入るのは攻撃ボタンそのもの。溜めの案内は押し続ける操作にだけ出す
            case SwordManAvatarStateType::ChargeAttackCharging:
                return phase == PlayerAvatarInputPhase::Pressed ? Label::Attack : Label::ChargeAttackHold;
            case SwordManAvatarStateType::ChargeAttackRelease:  return Label::ChargeAttackRelease;
            case SwordManAvatarStateType::Chatting:             return Label::Chat;
            case SwordManAvatarStateType::WakeUp:               return Label::WakeUp;
            default:                                            return std::nullopt;
            }
        }

        [[nodiscard]] static Glyph InputGlyph(const SwordManAvatarInput input)
        {
            switch (input)
            {
            case SwordManAvatarInput::Move:         return Glyph::Move;
            case SwordManAvatarInput::Run:          return Glyph::Run;
            case SwordManAvatarInput::Jump:         return Glyph::Jump;
            case SwordManAvatarInput::AvoidRolling: return Glyph::AvoidRolling;
            case SwordManAvatarInput::NormalAttack:
            case SwordManAvatarInput::DashAttack:   return Glyph::Attack;
            case SwordManAvatarInput::Chat:         return Glyph::Interact;
            }
            return Glyph::Move;
        }

        // NOTE: 条件が揃ったときにだけ現れる操作
        [[nodiscard]] static bool IsHiddenWhenUnusable(const Label label)
        {
            return label == Label::Chat || label == Label::WakeUp || label == Label::LockOn || label == Label::LockOnRelease;
        }

        RowRequests requests_{};
    };

    void SwordManControlGuide::Initialize(const std::weak_ptr<GamePlay::PlayerAvatar::SwordMan::SwordManAvatar>& swordManAvatar)
    {
        swordManAvatar_ = swordManAvatar;
        if (controlGuide_)
            controlGuide_->SpawnRows(static_cast<std::size_t>(Row::Count));
    }

    SwordManControlGuide::Row SwordManControlGuide::FocusRow(const SwordManControlGuideFocus target)
    {
        switch (target)
        {
        case SwordManControlGuideFocus::Move:         return Row::Move;
        case SwordManControlGuideFocus::Attack:       return Row::Attack;
        case SwordManControlGuideFocus::ChargeAttack: return Row::ChargeAttack;
        case SwordManControlGuideFocus::Run:          return Row::Run;
        case SwordManControlGuideFocus::Jump:         return Row::Jump;
        case SwordManControlGuideFocus::AvoidRolling: return Row::AvoidRolling;
        case SwordManControlGuideFocus::LockOn:       return Row::LockOn;
        case SwordManControlGuideFocus::Interact:     return Row::Interact;
        case SwordManControlGuideFocus::None:         break;
        }
        return Row::Count;
    }

    void SwordManControlGuide::ApplyFocusRequest(const SwordManControlGuideFocus target)
    {
        const Row row = FocusRow(target);
        if (row == Row::Count)
            return;

        auto& request = requests_[static_cast<std::size_t>(row)];
        if (request.isShown)
            return;

        // NOTE: State が出していない操作でも、指された行は「まだ使えない」姿で見せる
        switch (row)
        {
        case Row::Move:         request = RowRequest{ true, false, Glyph::Move,         Label::Move             }; return;
        case Row::Attack:       request = RowRequest{ true, false, Glyph::Attack,       Label::Attack           }; return;
        case Row::ChargeAttack: request = RowRequest{ true, false, Glyph::Attack,       Label::ChargeAttackHold }; return;
        case Row::Run:          request = RowRequest{ true, false, Glyph::Run,          Label::Run              }; return;
        case Row::Jump:         request = RowRequest{ true, false, Glyph::Jump,         Label::Jump             }; return;
        case Row::AvoidRolling: request = RowRequest{ true, false, Glyph::AvoidRolling, Label::AvoidRolling     }; return;
        case Row::LockOn:       request = RowRequest{ true, false, Glyph::LockOn,       Label::LockOn           }; return;
        case Row::Interact:     request = RowRequest{ true, false, Glyph::Interact,     Label::Chat             }; return;
        case Row::Count:        return;
        }
    }

    void SwordManControlGuide::OnUpdate()
    {
        const auto swordManAvatar = swordManAvatar_.lock();
        const auto state = swordManAvatar ? swordManAvatar->GetStateMachine().CurrentStateValue() : nullptr;
        const auto acceptance = state ? state->ControlAcceptance() : PlayerAvatarControlAcceptance::None;
        if (swordManAvatar)
            device_ = swordManAvatar->GetInputAction().CurrentDevice();

        if (acceptance == PlayerAvatarControlAcceptance::Accept)
        {
            RequestCollector collector;
            state->VisitTransitions(collector);
            requests_ = collector.Requests();
            ApplyInteractLabel(swordManAvatar);
        }

        const SwordManControlGuideFocusState focus =
            swordManAvatar ? swordManAvatar->PlayerStatus().GuideFocusPresentation().Current() : SwordManControlGuideFocusState{};
        const Row focusedRow = FocusRow(focus.target);
        if (focusedRow != Row::Count)
            ApplyFocusRequest(focus.target);

        if (controlGuide_)
        {
            std::array<ControlGuide::RowRequest, static_cast<std::size_t>(Row::Count)> rows{};
            for (std::size_t i = 0; i < rows.size(); ++i)
            {
                const RowRequest& request = requests_[i];
                rows[i] = ControlGuide::RowRequest{ request.isShown, request.isUsable, GlyphSprite(request.glyph), LabelText(request.label) };
            }
            controlGuide_->Present(
                acceptance != PlayerAvatarControlAcceptance::None,
                rows,
                focusedRow == Row::Count ? std::nullopt : std::optional(static_cast<std::size_t>(focusedRow)),
                focus.isCleared);
        }

        ReportFocusAnchor(swordManAvatar, focusedRow);
    }

    void SwordManControlGuide::ApplyInteractLabel(const std::shared_ptr<GamePlay::PlayerAvatar::SwordMan::SwordManAvatar>& swordManAvatar)
    {
        auto& request = requests_[static_cast<std::size_t>(Row::Interact)];
        if (!request.isShown || request.label != Label::Chat)
            return;

        const GameCore::IPlayerAvatar& playerAvatar = *swordManAvatar;
        const auto target = playerAvatar.InteractableArea().CatchInteractTarget().lock();
        if (!target)
            return;

        switch (target->InteractKind())
        {
        case PlayerInteractKind::Talk:   request.label = Label::Chat;   return;
        case PlayerInteractKind::Open:   request.label = Label::Open;   return;
        case PlayerInteractKind::Gather: request.label = Label::Gather; return;
        case PlayerInteractKind::Read:   request.label = Label::Read;   return;
        case PlayerInteractKind::Board:  request.label = Label::Board;  return;
        }
    }

    void SwordManControlGuide::ReportFocusAnchor(
        const std::shared_ptr<GamePlay::PlayerAvatar::SwordMan::SwordManAvatar>& swordManAvatar,
        const Row focusedRow) const
    {
        if (!swordManAvatar)
            return;

        auto& presentation = swordManAvatar->PlayerStatus().GuideFocusPresentation();
        if (focusedRow == Row::Count || !controlGuide_)
        {
            presentation.ReportFocusAnchor(std::nullopt);
            return;
        }
        presentation.ReportFocusAnchor(controlGuide_->RowAnchor(static_cast<std::size_t>(focusedRow)));
    }

    std::shared_ptr<NanamiEngine::Module::Asset::SpriteFile> SwordManControlGuide::GlyphSprite(const Glyph glyph) const
    {
        const bool isPad = device_ == PlayerAvatarInputDevice::Gamepad;
        switch (glyph)
        {
        case Glyph::Move:           return (isPad ? padMoveSprite_           : keyMoveSprite_          ).get();
        case Glyph::MoveHorizontal: return (isPad ? padMoveHorizontalSprite_ : keyMoveHorizontalSprite_).get();
        case Glyph::Attack:         return (isPad ? padAttackSprite_         : keyAttackSprite_        ).get();
        case Glyph::Run:            return (isPad ? padRunSprite_            : keyRunSprite_           ).get();
        case Glyph::Jump:           return (isPad ? padJumpSprite_           : keyJumpSprite_          ).get();
        case Glyph::AvoidRolling:   return (isPad ? padAvoidRollingSprite_   : keyAvoidRollingSprite_  ).get();
        case Glyph::LockOn:         return (isPad ? padLockOnSprite_         : keyLockOnSprite_        ).get();
        case Glyph::Interact:       return (isPad ? padInteractSprite_       : keyInteractSprite_      ).get();
        }
        return nullptr;
    }

    const std::string& SwordManControlGuide::LabelText(const Label label) const
    {
        switch (label)
        {
        case Label::Move:                return moveLabel_;
        case Label::Attack:              return attackLabel_;
        case Label::DashAttack:          return dashAttackLabel_;
        case Label::JumpAttack:          return jumpAttackLabel_;
        case Label::ChargeAttackHold:    return chargeAttackHoldLabel_;
        case Label::ChargeAttackRelease: return chargeAttackReleaseLabel_;
        case Label::Run:                 return runLabel_;
        case Label::Jump:                return jumpLabel_;
        case Label::AvoidRolling:        return avoidRollingLabel_;
        case Label::LockOn:              return lockOnLabel_;
        case Label::LockOnRelease:       return lockOnReleaseLabel_;
        case Label::Chat:                return chatLabel_;
        case Label::WakeUp:              return wakeUpLabel_;
        case Label::CannonTurn:          return cannonTurnLabel_;
        case Label::CannonFire:          return cannonFireLabel_;
        case Label::Open:                return openLabel_;
        case Label::Gather:              return gatherLabel_;
        case Label::Read:                return readLabel_;
        case Label::Board:               return boardLabel_;
        }
        return moveLabel_;
    }

    void SwordManControlGuide::OnDrawGui()
    {
        ImGui::Text("device_: %s", device_ == PlayerAvatarInputDevice::Gamepad ? "Gamepad" : "KeyboardMouse");

        LibCore::ImGuiHelper::OnDrawInputField("controlGuide_", controlGuide_);
        LibCore::ImGuiHelper::OnDrawInputField("keyMoveSprite_", keyMoveSprite_);
        LibCore::ImGuiHelper::OnDrawInputField("keyMoveHorizontalSprite_", keyMoveHorizontalSprite_);
        LibCore::ImGuiHelper::OnDrawInputField("keyAttackSprite_", keyAttackSprite_);
        LibCore::ImGuiHelper::OnDrawInputField("keyRunSprite_", keyRunSprite_);
        LibCore::ImGuiHelper::OnDrawInputField("keyJumpSprite_", keyJumpSprite_);
        LibCore::ImGuiHelper::OnDrawInputField("keyAvoidRollingSprite_", keyAvoidRollingSprite_);
        LibCore::ImGuiHelper::OnDrawInputField("keyLockOnSprite_", keyLockOnSprite_);
        LibCore::ImGuiHelper::OnDrawInputField("keyInteractSprite_", keyInteractSprite_);
        LibCore::ImGuiHelper::OnDrawInputField("padMoveSprite_", padMoveSprite_);
        LibCore::ImGuiHelper::OnDrawInputField("padMoveHorizontalSprite_", padMoveHorizontalSprite_);
        LibCore::ImGuiHelper::OnDrawInputField("padAttackSprite_", padAttackSprite_);
        LibCore::ImGuiHelper::OnDrawInputField("padRunSprite_", padRunSprite_);
        LibCore::ImGuiHelper::OnDrawInputField("padJumpSprite_", padJumpSprite_);
        LibCore::ImGuiHelper::OnDrawInputField("padAvoidRollingSprite_", padAvoidRollingSprite_);
        LibCore::ImGuiHelper::OnDrawInputField("padLockOnSprite_", padLockOnSprite_);
        LibCore::ImGuiHelper::OnDrawInputField("padInteractSprite_", padInteractSprite_);

        LibCore::ImGuiHelper::OnDrawInputField("moveLabel_", moveLabel_);
        LibCore::ImGuiHelper::OnDrawInputField("attackLabel_", attackLabel_);
        LibCore::ImGuiHelper::OnDrawInputField("dashAttackLabel_", dashAttackLabel_);
        LibCore::ImGuiHelper::OnDrawInputField("jumpAttackLabel_", jumpAttackLabel_);
        LibCore::ImGuiHelper::OnDrawInputField("chargeAttackHoldLabel_", chargeAttackHoldLabel_);
        LibCore::ImGuiHelper::OnDrawInputField("chargeAttackReleaseLabel_", chargeAttackReleaseLabel_);
        LibCore::ImGuiHelper::OnDrawInputField("runLabel_", runLabel_);
        LibCore::ImGuiHelper::OnDrawInputField("jumpLabel_", jumpLabel_);
        LibCore::ImGuiHelper::OnDrawInputField("avoidRollingLabel_", avoidRollingLabel_);
        LibCore::ImGuiHelper::OnDrawInputField("lockOnLabel_", lockOnLabel_);
        LibCore::ImGuiHelper::OnDrawInputField("lockOnReleaseLabel_", lockOnReleaseLabel_);
        LibCore::ImGuiHelper::OnDrawInputField("chatLabel_", chatLabel_);
        LibCore::ImGuiHelper::OnDrawInputField("wakeUpLabel_", wakeUpLabel_);
        LibCore::ImGuiHelper::OnDrawInputField("cannonTurnLabel_", cannonTurnLabel_);
        LibCore::ImGuiHelper::OnDrawInputField("cannonFireLabel_", cannonFireLabel_);
        LibCore::ImGuiHelper::OnDrawInputField("openLabel_", openLabel_);
        LibCore::ImGuiHelper::OnDrawInputField("gatherLabel_", gatherLabel_);
        LibCore::ImGuiHelper::OnDrawInputField("readLabel_", readLabel_);
        LibCore::ImGuiHelper::OnDrawInputField("boardLabel_", boardLabel_);
    }
}

#pragma region SerializationMacro
ENGINE_REGISTER_COMPONENT(GamePlay::Ui::SwordManControlGuide);
#pragma endregion
