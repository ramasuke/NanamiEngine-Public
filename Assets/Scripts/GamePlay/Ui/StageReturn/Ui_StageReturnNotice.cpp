#include "Ui_StageReturnNotice.h"

#include <algorithm>

#include <Engine/Core/Application/Time/Time.h>
#include <Engine/Module/GameObject/Transform/Transform.h>
#include <Engine/LibCore/Tween/Ease/Ease.h>
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace GamePlay::Ui
{
    namespace
    {
        using LibCore::EaseType;
        using LibCore::Tween::Ease;
        using LibCore::Tween::Ms;
    }

    void StageReturnNoticeUi::OnStart()
    {
        EnsureStarted();
    }

    void StageReturnNoticeUi::EnsureStarted()
    {
        if (isStarted_)
            return;
        isStarted_ = true;

        if (const auto notice = noticeRoot_.get())
            noticeBasePos_ = notice->Transform().GetLocalPos();
        if (phase_ == Phase::Hidden)
        {
            if (const auto root = visualRoot_.get())
                root->SetEnable(false);
        }
    }

    void StageReturnNoticeUi::Open(const bool isHostLeaving, const int selection)
    {
        EnsureStarted();
        if (const auto root = visualRoot_.get())
            root->SetEnable(true);
        if (const auto notice = soloNotice_.get())
            notice->SetEnable(!isHostLeaving);
        if (const auto notice = hostNotice_.get())
            notice->SetEnable(isHostLeaving);
        if (const auto note = hostNoteText_.get())
            note->SetEnable(isHostLeaving);

        phase_ = Phase::Entering;
        enterTween_.Play(tweeny::from(0.0f).to(1.0f).during(Ms(enterDuration_secs_)).via(Ease(EaseType::OutCubic)));
        UpdateEnter(0.0f);

        // NOTE: 開いたときの行には判子を押し直さず、最初から押してある
        SetSelection(selection);
        stampScaleTween_.Stop();
        if (const auto stamp = pressingStamp_.lock())
        {
            stamp->Transform().SetLocalScale(stampBaseScale_);
            stamp->SetBlendRate(255);
        }
    }

    void StageReturnNoticeUi::Hide()
    {
        if (phase_ == Phase::Hidden)
            return;

        phase_ = Phase::Hidden;
        if (const auto stamp = pressingStamp_.lock(); stamp && stampScaleTween_.IsPlaying())
            stamp->Transform().SetLocalScale(stampBaseScale_);
        stampScaleTween_.Stop();
        if (const auto notice = noticeRoot_.get())
            notice->Transform().SetLocalPos(noticeBasePos_);
        if (const auto root = visualRoot_.get())
            root->SetEnable(false);
    }

    void StageReturnNoticeUi::SetSelection(const int index)
    {
        struct Row
        {
            std::shared_ptr<NanamiEngine::Module::NanamiUi::TextRenderer> label;
            std::shared_ptr<NanamiEngine::Module::NanamiUi::BlendImageRenderer> underline;
            std::shared_ptr<NanamiEngine::Module::NanamiUi::BlendImageRenderer> stamp;
        };
        const Row rows[ROW_COUNT] = {
            {returnLabel_.get(), returnUnderline_.get(), returnStamp_.get()},
            {stayLabel_.get(), stayUnderline_.get(), stayStamp_.get()},
            {settingsLabel_.get(), settingsUnderline_.get(), settingsStamp_.get()},
        };

        for (int i = 0; i < ROW_COUNT; ++i)
        {
            const bool isSelected = i == index;
            if (rows[i].label)
                rows[i].label->SetTextColor(isSelected ? selectedColor_ : unselectedColor_);
            if (rows[i].underline)
                rows[i].underline->SetEnable(isSelected);
            if (rows[i].stamp)
                rows[i].stamp->SetEnable(false);
        }

        PressStamp(index >= 0 && index < ROW_COUNT ? rows[index].stamp : nullptr);
    }

    void StageReturnNoticeUi::PressStamp(const std::shared_ptr<NanamiEngine::Module::NanamiUi::BlendImageRenderer>& stamp)
    {
        // NOTE: 押している途中の判子は大きさを戻してから次を押す
        if (const auto pressing = pressingStamp_.lock(); pressing && stampScaleTween_.IsPlaying())
            pressing->Transform().SetLocalScale(stampBaseScale_);
        stampScaleTween_.Stop();
        pressingStamp_ = stamp;
        if (!stamp)
            return;

        stamp->SetEnable(true);
        stamp->SetBlendRate(0);
        stampBaseScale_ = stamp->Transform().GetLocalScale();
        stampScaleTween_.Play(tweeny::from(stampStartScale_).to(1.0f)
            .during(Ms(stampDuration_secs_)).via(Ease(EaseType::OutCubic)));
        // NOTE: 朱は押す時間の前半で乗り切る
        stampAlphaTween_.Play(tweeny::from(0.0f).to(1.0f).during(Ms(stampDuration_secs_ * 0.5f)));
        UpdateStamp(0.0f);
    }

    void StageReturnNoticeUi::OnUpdate()
    {
        if (phase_ == Phase::Hidden)
            return;

        const float deltaSecs = NanamiEngine::Time::DeltaTime();
        UpdateEnter(deltaSecs);
        UpdateStamp(deltaSecs);
    }

    void StageReturnNoticeUi::UpdateEnter(const float deltaSecs)
    {
        if (phase_ != Phase::Entering)
            return;

        const bool isFinished = enterTween_.Tick(deltaSecs);
        const float rate = enterTween_.Value();
        if (const auto notice = noticeRoot_.get())
            notice->Transform().SetLocalPos(noticeBasePos_ + glm::vec3(0.0f, -dropDistance_px_ * (1.0f - rate), 0.0f));
        ApplyVeil(rate);
        if (isFinished)
            phase_ = Phase::Shown;
    }

    void StageReturnNoticeUi::UpdateStamp(const float deltaSecs)
    {
        const auto stamp = pressingStamp_.lock();
        if (!stamp || !stampScaleTween_.IsPlaying())
            return;

        const bool isFinished = stampScaleTween_.Tick(deltaSecs);
        stampAlphaTween_.Tick(deltaSecs);
        stamp->Transform().SetLocalScale(stampBaseScale_ * stampScaleTween_.Value());
        stamp->SetBlendRate(static_cast<int>(255.0f * stampAlphaTween_.Value()));

        if (isFinished)
        {
            stamp->Transform().SetLocalScale(stampBaseScale_);
            stamp->SetBlendRate(255);
        }
    }

    void StageReturnNoticeUi::ApplyVeil(const float rate) const
    {
        const float clamped = std::clamp(rate, 0.0f, 1.0f);
        if (const auto veil = veil_.get())
            veil->SetBlendRate(static_cast<int>(static_cast<float>(veilBlendRate_) * clamped));
        if (const auto veil = veilBlack_.get())
            veil->SetBlendRate(static_cast<int>(static_cast<float>(veilBlackBlendRate_) * clamped));
    }

    void StageReturnNoticeUi::OnDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("visualRoot_", visualRoot_);
        LibCore::ImGuiHelper::OnDrawInputField("noticeRoot_", noticeRoot_);
        LibCore::ImGuiHelper::OnDrawInputField("veilBlack_", veilBlack_);
        LibCore::ImGuiHelper::OnDrawInputField("veil_", veil_);
        LibCore::ImGuiHelper::OnDrawInputField("soloNotice_", soloNotice_);
        LibCore::ImGuiHelper::OnDrawInputField("hostNotice_", hostNotice_);
        LibCore::ImGuiHelper::OnDrawInputField("hostNoteText_", hostNoteText_);
        LibCore::ImGuiHelper::OnDrawInputField("returnLabel_", returnLabel_);
        LibCore::ImGuiHelper::OnDrawInputField("returnUnderline_", returnUnderline_);
        LibCore::ImGuiHelper::OnDrawInputField("returnStamp_", returnStamp_);
        LibCore::ImGuiHelper::OnDrawInputField("stayLabel_", stayLabel_);
        LibCore::ImGuiHelper::OnDrawInputField("stayUnderline_", stayUnderline_);
        LibCore::ImGuiHelper::OnDrawInputField("stayStamp_", stayStamp_);
        LibCore::ImGuiHelper::OnDrawInputField("settingsLabel_", settingsLabel_);
        LibCore::ImGuiHelper::OnDrawInputField("settingsUnderline_", settingsUnderline_);
        LibCore::ImGuiHelper::OnDrawInputField("settingsStamp_", settingsStamp_);
        LibCore::ImGuiHelper::OnDrawInputField("confirmButton_", confirmButton_);
        LibCore::ImGuiHelper::OnDrawInputField("cancelButton_", cancelButton_);
        LibCore::ImGuiHelper::OnDrawInputField("selectedColor_", selectedColor_);
        LibCore::ImGuiHelper::OnDrawInputField("unselectedColor_", unselectedColor_);
        LibCore::ImGuiHelper::OnDrawInputField("veilBlendRate_", veilBlendRate_);
        LibCore::ImGuiHelper::OnDrawInputField("veilBlackBlendRate_", veilBlackBlendRate_);
        LibCore::ImGuiHelper::OnDrawInputField("dropDistance_px_", dropDistance_px_);
        LibCore::ImGuiHelper::OnDrawInputField("enterDuration_secs_", enterDuration_secs_);
        LibCore::ImGuiHelper::OnDrawInputField("stampDuration_secs_", stampDuration_secs_);
        LibCore::ImGuiHelper::OnDrawInputField("stampStartScale_", stampStartScale_);
    }
}

#pragma region SerializationMacro
ENGINE_REGISTER_COMPONENT(GamePlay::Ui::StageReturnNoticeUi);
#pragma endregion
