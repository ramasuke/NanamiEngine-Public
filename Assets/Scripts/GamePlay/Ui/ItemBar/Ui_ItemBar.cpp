#include "Ui_ItemBar.h"

#include <algorithm>
#include <string>

#include "Ui_ItemBarSource.h"
#include "Ui_ItemSlot.h"
#include <Engine/Core/Application/Time/Time.h>
#include <Engine/Module/GameObject/ComponentGroup/ComponentGroup.h>
#include <Engine/Module/GameObject/Interface/IGameObject.h>
#include <Engine/Module/GameObject/Transform/Transform.h>
#include <Engine/Module/Scene/GameObject/Helper/GameObject.h>
#include <Engine/LibCore/Tween/Ease/Ease.h>
#include "Scripts/GamePlay/Sound/UiSoundBank.h"
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace GamePlay::Ui
{
    namespace
    {
        using GameCore::PlayerAvatar::PlayerAvatarInputDevice;
        using GameCore::PlayerAvatar::PlayerAvatarControlAcceptance;

        using LibCore::EaseType;
        using LibCore::Tween::Ease;
        using LibCore::Tween::Ms;

        constexpr float ITEM_BAR_PI = 3.14159265f;

        int ItemBarToBlendRate(const float alpha)
        {
            return std::clamp(static_cast<int>(alpha), 0, 255);
        }
    }

    void ItemBar::Initialize(const std::shared_ptr<IItemBarSource>& source)
    {
        source_ = source;
        barFade_.Set(tweeny::from(0.0f).to(1.0f).during(LibCore::Tween::Ms(fadeDuration_secs_)));

        if (const auto* pouch = source_ ? source_->Pouch() : nullptr)
            SpawnSlots(*pouch);
    }

    void ItemBar::SpawnSlots(const GameCore::PlayerAvatar::ItemPouch& pouch)
    {
        if (!slotPrefab_ || !slots_)
            return;

        const std::size_t limit = static_cast<std::size_t>(std::max(maxVisibleSlots_, 0));
        const std::size_t wantedCount = std::min(limit, pouch.Slots().size());
        if (wantedCount <= visibleCount_)
            return;

        const auto slotsObject = slots_.get();
        while (slotViews_.size() < wantedCount)
        {
            const auto slotObject = NanamiEngine::Scene::GameObject::Instantiate(*slotPrefab_.get(), slotsObject).lock();
            slotViews_.push_back(slotObject ? slotObject->Components().Catch<ItemSlot>() : std::weak_ptr<ItemSlot>{});
        }
        visibleCount_ = wantedCount;

        // NOTE: HorizontalLayoutGroup は原点から右へ並べるので、枠の数だけ帯を左へずらして右端を固定する
        stripBaseX_ = -static_cast<float>(visibleCount_ - 1) * slotPitch_px_;
        ApplyStripSlide();

        // NOTE: 名前は選択中の枠の真上に出す
        const float centreX = (static_cast<float>(CenterSlotIndex()) - static_cast<float>(visibleCount_ - 1)) * slotPitch_px_;
        if (namePlate_)
        {
            const glm::vec3 platePos = namePlate_->Transform().GetLocalPos();
            namePlate_->Transform().SetLocalPos(glm::vec3(centreX, platePos.y, platePos.z));
        }
        if (nameText_)
        {
            const glm::vec3 textPos = nameText_->Transform().GetLocalPos();
            nameText_->Transform().SetLocalPos(glm::vec3(centreX, textPos.y, textPos.z));
        }
    }

    std::size_t ItemBar::PouchIndexOf(const GameCore::PlayerAvatar::ItemPouch& pouch, const std::size_t slotIndex) const
    {
        const auto size = static_cast<long long>(pouch.Slots().size());
        if (size <= 0)
            return 0;

        const long long offset = static_cast<long long>(slotIndex) - static_cast<long long>(CenterSlotIndex());
        const long long raw = static_cast<long long>(pouch.SelectedIndex()) + offset;
        return static_cast<std::size_t>((raw % size + size) % size);
    }

    void ItemBar::RefreshContent(const GameCore::PlayerAvatar::ItemPouch& pouch)
    {
        for (std::size_t i = 0; i < visibleCount_ && i < slotViews_.size(); ++i)
        {
            const auto view = slotViews_[i].lock();
            if (!view)
                continue;

            const auto& slot = pouch.Slots()[PouchIndexOf(pouch, i)];
            const auto icon = slot.item ? slot.item->IconSprite() : nullptr;
            view->SetContent(std::weak_ptr<NanamiEngine::Module::Asset::SpriteFile>(icon), std::to_string(slot.count));
            view->SetSelected(i == CenterSlotIndex());
        }

        if (nameText_)
        {
            const auto* selected = pouch.Selected();
            nameText_->SetText(selected != nullptr && selected->item ? selected->item->DisplayName() : std::string());
        }
    }

    void ItemBar::PresentSlots(const GameCore::PlayerAvatar::ItemPouch& pouch) const
    {
        const float usableRate = isUsableDeclared_ ? 1.0f : unusableAlphaRate_;
        const float barAlpha = barFade_.Value();
        const float groupAlpha = 255.0f * barAlpha * usableRate;
        const float slide = slideTween_.Value();
        const float dimRate = static_cast<float>(dimAlpha_) / 255.0f;
        const float lastSlotPos = static_cast<float>(visibleCount_ - 1);
        // NOTE: 選ばれた瞬間に 0 から 1 へ膨らんで 0 へ戻る
        const float pop = selectPopRate_ * std::sin(ITEM_BAR_PI * (1.0f - selectPulse_.Value()));

        for (std::size_t i = 0; i < visibleCount_ && i < slotViews_.size(); ++i)
        {
            const auto view = slotViews_[i].lock();
            if (!view)
                continue;

            // NOTE: 帯がずれている間は、枠の見た目上の位置と中央との距離で選択中らしさを補間する
            const float slotPos = static_cast<float>(i) + slide;
            const float selectedRate = 1.0f - std::min(std::abs(slotPos - static_cast<float>(CenterSlotIndex())), 1.0f);
            // NOTE: 回り込んで入ってくる、帯の端からはみ出している枠は薄くする
            const float overflow = std::max(-slotPos, slotPos - lastSlotPos);
            const float edgeRate = 1.0f - std::clamp(overflow, 0.0f, 1.0f);

            const auto& slot = pouch.Slots()[PouchIndexOf(pouch, i)];
            const float emptyRate = slot.count > 0 ? 1.0f : emptyAlphaRate_;
            const float bodyAlpha = groupAlpha * edgeRate * std::lerp(dimRate, 1.0f, selectedRate);
            const float scale = std::lerp(unselectedScale_, selectedScale_, selectedRate) * (1.0f + pop * selectedRate);

            view->Apply(ItemSlot::Appearance{
                .scale              = scale,
                .bodyAlpha          = ItemBarToBlendRate(bodyAlpha),
                .iconAlpha          = ItemBarToBlendRate(bodyAlpha * emptyRate),
                .frameAlpha         = ItemBarToBlendRate(bodyAlpha * (1.0f - selectedRate)),
                .selectedFrameAlpha = ItemBarToBlendRate(bodyAlpha * selectedRate),
                .selectGlowAlpha    = ItemBarToBlendRate(static_cast<float>(selectGlowMaxAlpha_) * selectPulse_.Value() * barAlpha * selectedRate),
                .countAlpha         = ItemBarToBlendRate(bodyAlpha * emptyRate),
            });
        }

        const int groupBlendRate = ItemBarToBlendRate(groupAlpha);
        // NOTE: 名前は帯が止まるにつれて浮かび上がらせる
        const float nameRate = 1.0f - std::min(std::abs(slide), 1.0f);
        if (namePlate_)  namePlate_ ->SetBlendRate(groupBlendRate);
        if (nameText_)   nameText_  ->SetBlendRate(ItemBarToBlendRate(groupAlpha * nameRate));
        if (cycleGlyph_) cycleGlyph_->SetBlendRate(groupBlendRate);
        if (cycleLabel_) cycleLabel_->SetBlendRate(groupBlendRate);
        if (useGlyph_)   useGlyph_  ->SetBlendRate(groupBlendRate);
        if (useLabel_)   useLabel_  ->SetBlendRate(groupBlendRate);
    }

    void ItemBar::FadeOutSlots() const
    {
        for (const auto& weakView : slotViews_)
        {
            if (const auto view = weakView.lock())
                view->Apply(ItemSlot::Appearance{});
        }

        if (namePlate_)  namePlate_ ->SetBlendRate(0);
        if (nameText_)   nameText_  ->SetBlendRate(0);
        if (cycleGlyph_) cycleGlyph_->SetBlendRate(0);
        if (cycleLabel_) cycleLabel_->SetBlendRate(0);
        if (useGlyph_)   useGlyph_  ->SetBlendRate(0);
        if (useLabel_)   useLabel_  ->SetBlendRate(0);
    }

    void ItemBar::ApplyStripSlide() const
    {
        if (!slots_)
            return;

        const auto slotsObject = slots_.get();
        const glm::vec3 slotsPos = slotsObject->Transform().GetLocalPos();
        const float slideX = stripBaseX_ + slideTween_.Value() * slotPitch_px_;
        slotsObject->Transform().SetLocalPos(glm::vec3(slideX, slotsPos.y, slotsPos.z));
    }

    int ItemBar::SelectionStep(const GameCore::PlayerAvatar::ItemPouch& pouch) const
    {
        const auto size = static_cast<int>(pouch.Slots().size());
        if (size <= 0)
            return 0;

        int step = (static_cast<int>(pouch.SelectedIndex()) - static_cast<int>(lastSelectedIndex_)) % size;
        if (step > size / 2)
            step -= size;
        else if (step < -size / 2)
            step += size;
        return step;
    }

    void ItemBar::ApplyDeviceGlyphs() const
    {
        const bool isPad = device_ == PlayerAvatarInputDevice::Gamepad;

        if (cycleGlyph_) cycleGlyph_->SetSprite((isPad ? padCycleSprite_ : keyCycleSprite_).get());
        if (useGlyph_)   useGlyph_  ->SetSprite((isPad ? padUseSprite_   : keyUseSprite_  ).get());
    }

    void ItemBar::OnUpdate()
    {
        const float deltaTime = NanamiEngine::Time::DeltaTime();
        auto* const pouchPtr = source_ ? source_->Pouch() : nullptr;
        if (!pouchPtr)
        {
            barFade_.PlayBackward();
            barFade_.Tick(deltaTime);
            FadeOutSlots();
            return;
        }

        const auto device = source_->CurrentDevice();
        if (isDeviceDirty_ || device != device_)
        {
            device_ = device;
            isDeviceDirty_ = false;
            ApplyDeviceGlyphs();
        }

        const auto declaration = source_->Declaration();
        const auto acceptance = declaration.acceptance;
        // NOTE: Momentary は一瞬で終わるので、直前に宣言された内容をそのまま引き継ぐ
        if (acceptance == PlayerAvatarControlAcceptance::Accept)
        {
            isShownDeclared_  = declaration.isShown;
            isUsableDeclared_ = declaration.isUsable;
        }

        auto& pouch = *pouchPtr;
        if (isContentDirty_ || pouch.Revision() != lastRevision_)
        {
            if (!isContentDirty_ && pouch.SelectedIndex() != lastSelectedIndex_)
            {
                Sound::UiSoundBank::Play(uiSounds_, Sound::UiSe::HudSelect);
                if (selectPulseDuration_secs_ > 0.0f)
                    selectPulse_.Play(tweeny::from(1.0f).to(0.0f).during(LibCore::Tween::Ms(selectPulseDuration_secs_)));
            }

            // NOTE: 中身は即座に回るので、帯を前の位置へずらしておいて中央へ戻す
            if (const int step = isContentDirty_ ? 0 : SelectionStep(pouch); step != 0 && slideDuration_secs_ > 0.0f)
                slideTween_.Play(tweeny::from(static_cast<float>(step)).to(0.0f).during(Ms(slideDuration_secs_)).via(Ease(EaseType::OutCubic)));

            lastRevision_ = pouch.Revision();
            lastSelectedIndex_ = pouch.SelectedIndex();
            isContentDirty_ = false;
            // NOTE: 拾ったアイテムでポーチの枠が増えることがある
            SpawnSlots(pouch);
            RefreshContent(pouch);
        }

        const bool isShown = acceptance != PlayerAvatarControlAcceptance::None && isShownDeclared_ && visibleCount_ > 0;
        if (isShown)
            barFade_.PlayForward();
        else
            barFade_.PlayBackward();
        barFade_.Tick(deltaTime);
        selectPulse_.Tick(deltaTime);
        slideTween_.Tick(deltaTime);
        ApplyStripSlide();

        PresentSlots(pouch);
    }

    void ItemBar::OnDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("slots_", slots_);
        LibCore::ImGuiHelper::OnDrawInputField("slotPrefab_", slotPrefab_);
        LibCore::ImGuiHelper::OnDrawInputField("namePlate_", namePlate_);
        LibCore::ImGuiHelper::OnDrawInputField("nameText_", nameText_);
        LibCore::ImGuiHelper::OnDrawInputField("cycleGlyph_", cycleGlyph_);
        LibCore::ImGuiHelper::OnDrawInputField("cycleLabel_", cycleLabel_);
        LibCore::ImGuiHelper::OnDrawInputField("useGlyph_", useGlyph_);
        LibCore::ImGuiHelper::OnDrawInputField("useLabel_", useLabel_);
        LibCore::ImGuiHelper::OnDrawInputField("padCycleSprite_", padCycleSprite_);
        LibCore::ImGuiHelper::OnDrawInputField("keyCycleSprite_", keyCycleSprite_);
        LibCore::ImGuiHelper::OnDrawInputField("padUseSprite_", padUseSprite_);
        LibCore::ImGuiHelper::OnDrawInputField("keyUseSprite_", keyUseSprite_);
        LibCore::ImGuiHelper::OnDrawInputField("maxVisibleSlots_", maxVisibleSlots_);
        LibCore::ImGuiHelper::OnDrawInputField("slotPitch_px_", slotPitch_px_);
        LibCore::ImGuiHelper::OnDrawInputField("selectedScale_", selectedScale_);
        LibCore::ImGuiHelper::OnDrawInputField("unselectedScale_", unselectedScale_);
        LibCore::ImGuiHelper::OnDrawInputField("dimAlpha_", dimAlpha_);
        LibCore::ImGuiHelper::OnDrawInputField("emptyAlphaRate_", emptyAlphaRate_);
        LibCore::ImGuiHelper::OnDrawInputField("unusableAlphaRate_", unusableAlphaRate_);
        LibCore::ImGuiHelper::OnDrawInputField("fadeDuration_secs_", fadeDuration_secs_);
        LibCore::ImGuiHelper::OnDrawInputField("selectPulseDuration_secs_", selectPulseDuration_secs_);
        LibCore::ImGuiHelper::OnDrawInputField("selectGlowMaxAlpha_", selectGlowMaxAlpha_);
        LibCore::ImGuiHelper::OnDrawInputField("uiSounds_", uiSounds_);
    }
}

#pragma region SerializationMacro
ENGINE_REGISTER_COMPONENT(GamePlay::Ui::ItemBar);
#pragma endregion
