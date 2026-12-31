#include "Ui_SpellPalette.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <string>

#include <glm/trigonometric.hpp>
#include "Ui_SpellSlot.h"
#include <Engine/Core/Application/Time/Time.h>
#include <Engine/Module/GameObject/ComponentGroup/ComponentGroup.h>
#include <Engine/Module/GameObject/Interface/IGameObject.h>
#include <Engine/Module/GameObject/Transform/Transform.h>
#include <Engine/Module/Scene/GameObject/Helper/GameObject.h>
#include "Scripts/Core/Game/Magic/IMagicSpell.h"
#include "Scripts/Core/Game/PlayerAvatar/Input/PlayerAvatarInput_void.h"
#include "Scripts/GamePlay/PlayerAvatar/MagicCaster/MagicCasterAvatar.h"
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace GamePlay::Ui
{
    namespace
    {
        using GameCore::PlayerAvatar::PlayerAvatarInputDevice;
        using GameCore::PlayerAvatar::MagicCaster::MagicCasterAvatarStateType;
        using GameCore::PlayerAvatar::MagicCaster::SPELL_LOADOUT_SLOT_COUNT;
        using GameCore::PlayerAvatar::MagicCaster::SPELL_SLOTS_PER_PAGE;

        // NOTE: 0 が上、1 が右、2 が下、3 が左の向きごとの外向きの単位ベクトル。ボタン表示を枠の外側の頂点に置くのに使う
        const std::array<glm::vec2, SPELL_SLOTS_PER_PAGE> SPELL_PALETTE_DIRECTIONS =
        {
            glm::vec2( 0.0f, -1.0f),
            glm::vec2( 1.0f,  0.0f),
            glm::vec2( 0.0f,  1.0f),
            glm::vec2(-1.0f,  0.0f),
        };

        void SpellPaletteFade(LibCore::Tween::TweenPlayer<float>& fade, const bool isOn, const float deltaTime)
        {
            if (isOn)
                fade.PlayForward();
            else
                fade.PlayBackward();
            fade.Tick(deltaTime);
        }

        int SpellPaletteToBlendRate(const float alpha)
        {
            return std::clamp(static_cast<int>(alpha), 0, 255);
        }

        std::string SpellPaletteFormatSeconds(const float seconds)
        {
            char buffer[16];
            std::snprintf(buffer, sizeof(buffer), "%.1f", seconds);
            return buffer;
        }
    }

    void SpellPalette::Initialize(const std::weak_ptr<GamePlay::PlayerAvatar::MagicCaster::MagicCasterAvatar>& avatar)
    {
        avatar_ = avatar;
        visibleFade_.Set(tweeny::from(0.0f).to(1.0f).during(LibCore::Tween::Ms(fadeDuration_secs_)));
        openFade_   .Set(tweeny::from(0.0f).to(1.0f).during(LibCore::Tween::Ms(fadeDuration_secs_)));
        pageSwap_   .Set(tweeny::from(0.0f).to(1.0f).during(LibCore::Tween::Ms(pageSwapDuration_secs_)));
        SpawnSlots();
    }

    void SpellPalette::SpawnSlots()
    {
        if (isSpawned_ || !slotPrefab_ || !slotsRoot_)
            return;
        isSpawned_ = true;

        const auto slotsObject = slotsRoot_.get();
        for (int i = 0; i < SPELL_LOADOUT_SLOT_COUNT; ++i)
        {
            const auto slotObject = NanamiEngine::Scene::GameObject::Instantiate(*slotPrefab_.get(), slotsObject).lock();
            slotViews_[static_cast<size_t>(i)] = slotObject ? slotObject->Components().Catch<SpellSlot>() : std::weak_ptr<SpellSlot>{};
        }
    }

    glm::vec3 SpellPalette::FrontAnchorPos(const int direction) const
    {
        const FIELD(NanamiEngine::Module::GameObject::IGameObject)* anchors[] = { &anchorTop_, &anchorRight_, &anchorBottom_, &anchorLeft_ };
        const auto anchor = anchors[direction]->get();
        return anchor ? anchor->Transform().GetLocalPos() : glm::vec3(0.0f);
    }

    glm::vec3 SpellPalette::BackAnchorPos(const int direction) const
    {
        // NOTE: 奥のページは時計回りに 45° ずらした斜めに置く。入れ替えると陣が回ったように見える
        const FIELD(NanamiEngine::Module::GameObject::IGameObject)* anchors[] = { &anchorTopRight_, &anchorBottomRight_, &anchorBottomLeft_, &anchorTopLeft_ };
        const auto anchor = anchors[direction]->get();
        return anchor ? anchor->Transform().GetLocalPos() : glm::vec3(0.0f);
    }

    void SpellPalette::RefreshSpells()
    {
        const auto avatar = avatar_.lock();
        const auto resources = avatar ? avatar->Resources().lock() : nullptr;
        if (!resources)
            return;

        for (int i = 0; i < SPELL_LOADOUT_SLOT_COUNT; ++i)
        {
            const auto view = slotViews_[static_cast<size_t>(i)].lock();
            if (!view)
                continue;

            const auto spell = resources->LoadoutSpell(i);
            view->SetSpell(spell ? spell->IconSprite() : nullptr,
                           spell ? std::to_string(static_cast<int>(spell->ManaCost().AsPrimitive())) : std::string());
            view->SetManaLack(false);
            shownManaLack_[static_cast<size_t>(i)] = false;
        }
    }

    void SpellPalette::ApplyDeviceGlyphs()
    {
        const bool isPad = device_ == PlayerAvatarInputDevice::Gamepad;
        const FIELD(NanamiEngine::Module::Asset::SpriteFile)* padGlyphs[] = { &padGlyphTop_, &padGlyphRight_, &padGlyphBottom_, &padGlyphLeft_ };
        const FIELD(NanamiEngine::Module::Asset::SpriteFile)* keyGlyphs[] = { &keyGlyphTop_, &keyGlyphRight_, &keyGlyphBottom_, &keyGlyphLeft_ };

        for (int i = 0; i < SPELL_LOADOUT_SLOT_COUNT; ++i)
        {
            const auto view = slotViews_[static_cast<size_t>(i)].lock();
            if (!view)
                continue;

            const int direction = i % SPELL_SLOTS_PER_PAGE;
            const auto& glyph = isPad ? *padGlyphs[direction] : *keyGlyphs[direction];
            view->SetGlyph(glyph.get(), SPELL_PALETTE_DIRECTIONS[static_cast<size_t>(direction)]);
        }

        if (paletteGlyph_) paletteGlyph_->SetSprite((isPad ? padPaletteSprite_ : keyPaletteSprite_).get());
        if (pageGlyph_)    pageGlyph_   ->SetSprite((isPad ? padPageSprite_    : keyPageSprite_   ).get());
    }

    void SpellPalette::PresentSlots(const float groupAlpha)
    {
        const auto avatar = avatar_.lock();
        const auto resources = avatar ? avatar->Resources().lock() : nullptr;
        if (!avatar || !resources)
            return;

        const auto& status = avatar->PlayerStatus();
        const float mana = status.Mana().CurrentValue().AsPrimitive();
        const float pageBlend = pageSwap_.Value();

        for (int i = 0; i < SPELL_LOADOUT_SLOT_COUNT; ++i)
        {
            const auto view = slotViews_[static_cast<size_t>(i)].lock();
            if (!view)
                continue;

            const int page      = i / SPELL_SLOTS_PER_PAGE;
            const int direction = i % SPELL_SLOTS_PER_PAGE;
            const float frontWeight = page == 0 ? 1.0f - pageBlend : pageBlend;

            if (const auto viewObject = view->Entity().lock())
            {
                const glm::vec3 pos = BackAnchorPos(direction) + (FrontAnchorPos(direction) - BackAnchorPos(direction)) * frontWeight;
                viewObject->Transform().SetLocalPos(pos);
            }

            const auto spell = resources->LoadoutSpell(i);
            const bool isLacking = spell && mana < spell->ManaCost().AsPrimitive();
            if (isLacking != shownManaLack_[static_cast<size_t>(i)])
            {
                shownManaLack_[static_cast<size_t>(i)] = isLacking;
                view->SetManaLack(isLacking);
            }

            const float cooldownRate = status.CooldownRemainingRate(i);
            if (cooldownRate > 0.0f)
                view->SetCooldownText(SpellPaletteFormatSeconds(status.CooldownRemaining_secs(i)));

            const float bodyAlpha = groupAlpha * (backAlphaRate_ + (1.0f - backAlphaRate_) * frontWeight);
            const float frontAlpha = bodyAlpha * frontWeight;
            view->Apply(SpellSlot::Appearance{
                .scale         = backScale_ + (1.0f - backScale_) * frontWeight,
                .bodyAlpha     = SpellPaletteToBlendRate(bodyAlpha),
                .iconAlpha     = SpellPaletteToBlendRate(spell ? bodyAlpha * (isLacking ? manaLackIconRate_ : 1.0f) : 0.0f),
                .activeAlpha   = SpellPaletteToBlendRate(frontAlpha * openFade_.Value()),
                .manaLackAlpha = SpellPaletteToBlendRate(isLacking ? bodyAlpha : 0.0f),
                .cooldownRate  = cooldownRate,
                .cooldownAlpha = SpellPaletteToBlendRate(cooldownRate > 0.0f ? bodyAlpha : 0.0f),
                .textAlpha     = SpellPaletteToBlendRate(spell ? frontAlpha : 0.0f),
                .glyphAlpha    = SpellPaletteToBlendRate(frontAlpha),
            });
        }
    }

    void SpellPalette::PresentNames(const float groupAlpha) const
    {
        const auto avatar = avatar_.lock();
        const auto resources = avatar ? avatar->Resources().lock() : nullptr;
        const FIELD(NanamiEngine::Module::NanamiUi::TextRenderer)* names[] = { &nameTop_, &nameRight_, &nameBottom_, &nameLeft_ };
        const int nameAlpha = SpellPaletteToBlendRate(groupAlpha * openFade_.Value());

        for (int direction = 0; direction < SPELL_SLOTS_PER_PAGE; ++direction)
        {
            const auto name = names[direction]->get();
            if (!name)
                continue;

            const auto spell = resources ? resources->LoadoutSpell(FrontPage() * SPELL_SLOTS_PER_PAGE + direction) : nullptr;
            name->SetText(spell ? spell->DisplayName() : std::string());
            name->SetBlendRate(nameAlpha);
        }
    }

    void SpellPalette::PresentMana(const float groupAlpha) const
    {
        const auto avatar = avatar_.lock();
        if (!avatar)
            return;

        const auto& status = avatar->PlayerStatus();
        const float mana = status.Mana().CurrentValue().AsPrimitive();
        const float maxMana = status.MaxMana().AsPrimitive();
        const float rate = maxMana > 0.0f ? std::clamp(mana / maxMana, 0.0f, 1.0f) : 0.0f;
        const int alpha = SpellPaletteToBlendRate(groupAlpha);

        if (manaFill_)
        {
            manaFill_->SetFillRate(rate);
            manaFill_->SetBlendRate(alpha);
        }
        if (manaTip_)
        {
            const float angle = glm::radians(manaArcStartDeg_ + manaArcSpanDeg_ * rate);
            const glm::vec3 tipPos = manaTip_->Transform().GetLocalPos();
            manaTip_->Transform().SetLocalPos(glm::vec3(std::sin(angle) * manaArcRadius_, -std::cos(angle) * manaArcRadius_, tipPos.z));
            manaTip_->SetBlendRate(rate > 0.01f ? alpha : 0);
        }
        if (manaValue_)
        {
            manaValue_->SetText(std::to_string(static_cast<int>(mana)));
            manaValue_->SetBlendRate(alpha);
        }
        if (manaLabel_) manaLabel_->SetBlendRate(alpha);
        if (manaTrack_) manaTrack_->SetBlendRate(alpha);
    }

    void SpellPalette::FadeOut()
    {
        for (const auto& weakView : slotViews_)
        {
            if (const auto view = weakView.lock())
                view->Apply(SpellSlot::Appearance{});
        }
        PresentNames(0.0f);
        PresentMana(0.0f);
        if (halo_)         halo_        ->SetBlendRate(0);
        if (circle_)       circle_      ->SetBlendRate(0);
        if (paletteGlyph_) paletteGlyph_->SetBlendRate(0);
        if (pageGlyph_)    pageGlyph_   ->SetBlendRate(0);
        if (pageText_)     pageText_    ->SetBlendRate(0);
    }

    void SpellPalette::OnUpdate()
    {
        const float deltaTime = NanamiEngine::Time::DeltaTime();
        const auto avatar = avatar_.lock();
        if (!avatar)
        {
            visibleFade_.PlayBackward();
            visibleFade_.Complete();
            FadeOut();
            return;
        }

        const auto& input = avatar->GetInputAction();
        const auto device = input.CurrentDevice();
        if (isDeviceDirty_ || device != device_)
        {
            device_ = device;
            isDeviceDirty_ = false;
            ApplyDeviceGlyphs();
        }
        if (isSpellsDirty_)
        {
            isSpellsDirty_ = false;
            RefreshSpells();
        }

        const auto state = avatar->GetStateMachine().GetCurrentStateType();
        const bool isShown = state != MagicCasterAvatarStateType::Disable
                          && state != MagicCasterAvatarStateType::Chatting
                          && state != MagicCasterAvatarStateType::WarpIn
                          && state != MagicCasterAvatarStateType::Death;
        const bool isPad = device_ == PlayerAvatarInputDevice::Gamepad;
        // NOTE: キーボードは 1〜4 を直接押すので、2ページ目にあたる右クリックを押している間だけ開いた見た目にする
        const bool isOpen = isShown && (input.Palette().IsUpdatePressed() || (!isPad && input.PageShift().IsUpdatePressed()));

        // NOTE: キーボードは右クリックで開くと同時に 2 頁目になるので、そのときは開く音だけ。離して戻るときは鳴らさない
        const bool isSecondPage = input.IsSecondPage();
        if (hasReadInput_)
        {
            if (isOpen && !wasOpen_)
                Sound::UiSoundBank::Play(uiSounds_, Sound::UiSe::HudPaletteOpen);
            else if (isShown && isSecondPage != wasSecondPage_ && (isPad || isOpen))
                Sound::UiSoundBank::Play(uiSounds_, Sound::UiSe::HudPageShift);
        }
        wasOpen_       = isOpen;
        wasSecondPage_ = isSecondPage;
        hasReadInput_  = true;

        SpellPaletteFade(visibleFade_, isShown, deltaTime);
        SpellPaletteFade(openFade_, isOpen, deltaTime);
        SpellPaletteFade(pageSwap_, input.IsSecondPage(), deltaTime);

        const float openRate = openFade_.Value();
        const float groupAlpha = 255.0f * visibleFade_.Value() * (idleAlphaRate_ + (1.0f - idleAlphaRate_) * openRate);
        const int groupBlendRate = SpellPaletteToBlendRate(groupAlpha);

        if (halo_)         halo_        ->SetBlendRate(SpellPaletteToBlendRate(groupAlpha * openRate));
        if (circle_)       circle_      ->SetBlendRate(groupBlendRate);
        if (paletteGlyph_) paletteGlyph_->SetBlendRate(groupBlendRate);
        if (pageGlyph_)    pageGlyph_   ->SetBlendRate(groupBlendRate);
        if (pageText_)
        {
            pageText_->SetText(FrontPage() == 0 ? "Ⅱ" : "Ⅰ");
            pageText_->SetBlendRate(groupBlendRate);
        }

        PresentSlots(groupAlpha);
        PresentNames(groupAlpha);
        PresentMana(groupAlpha);
        if (manaValue_)
            manaValue_->SetTextColor(manaValueColor_);
    }

    void SpellPalette::OnDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("slotsRoot_", slotsRoot_);
        LibCore::ImGuiHelper::OnDrawInputField("slotPrefab_", slotPrefab_);
        LibCore::ImGuiHelper::OnDrawInputField("anchorTop_", anchorTop_);
        LibCore::ImGuiHelper::OnDrawInputField("anchorRight_", anchorRight_);
        LibCore::ImGuiHelper::OnDrawInputField("anchorBottom_", anchorBottom_);
        LibCore::ImGuiHelper::OnDrawInputField("anchorLeft_", anchorLeft_);
        LibCore::ImGuiHelper::OnDrawInputField("anchorTopRight_", anchorTopRight_);
        LibCore::ImGuiHelper::OnDrawInputField("anchorBottomRight_", anchorBottomRight_);
        LibCore::ImGuiHelper::OnDrawInputField("anchorBottomLeft_", anchorBottomLeft_);
        LibCore::ImGuiHelper::OnDrawInputField("anchorTopLeft_", anchorTopLeft_);
        LibCore::ImGuiHelper::OnDrawInputField("nameTop_", nameTop_);
        LibCore::ImGuiHelper::OnDrawInputField("nameRight_", nameRight_);
        LibCore::ImGuiHelper::OnDrawInputField("nameBottom_", nameBottom_);
        LibCore::ImGuiHelper::OnDrawInputField("nameLeft_", nameLeft_);
        LibCore::ImGuiHelper::OnDrawInputField("halo_", halo_);
        LibCore::ImGuiHelper::OnDrawInputField("circle_", circle_);
        LibCore::ImGuiHelper::OnDrawInputField("manaTrack_", manaTrack_);
        LibCore::ImGuiHelper::OnDrawInputField("manaFill_", manaFill_);
        LibCore::ImGuiHelper::OnDrawInputField("manaTip_", manaTip_);
        LibCore::ImGuiHelper::OnDrawInputField("manaLabel_", manaLabel_);
        LibCore::ImGuiHelper::OnDrawInputField("manaValue_", manaValue_);
        LibCore::ImGuiHelper::OnDrawInputField("paletteGlyph_", paletteGlyph_);
        LibCore::ImGuiHelper::OnDrawInputField("pageGlyph_", pageGlyph_);
        LibCore::ImGuiHelper::OnDrawInputField("pageText_", pageText_);
        LibCore::ImGuiHelper::OnDrawInputField("padGlyphTop_", padGlyphTop_);
        LibCore::ImGuiHelper::OnDrawInputField("padGlyphRight_", padGlyphRight_);
        LibCore::ImGuiHelper::OnDrawInputField("padGlyphBottom_", padGlyphBottom_);
        LibCore::ImGuiHelper::OnDrawInputField("padGlyphLeft_", padGlyphLeft_);
        LibCore::ImGuiHelper::OnDrawInputField("keyGlyphTop_", keyGlyphTop_);
        LibCore::ImGuiHelper::OnDrawInputField("keyGlyphRight_", keyGlyphRight_);
        LibCore::ImGuiHelper::OnDrawInputField("keyGlyphBottom_", keyGlyphBottom_);
        LibCore::ImGuiHelper::OnDrawInputField("keyGlyphLeft_", keyGlyphLeft_);
        LibCore::ImGuiHelper::OnDrawInputField("padPaletteSprite_", padPaletteSprite_);
        LibCore::ImGuiHelper::OnDrawInputField("keyPaletteSprite_", keyPaletteSprite_);
        LibCore::ImGuiHelper::OnDrawInputField("padPageSprite_", padPageSprite_);
        LibCore::ImGuiHelper::OnDrawInputField("keyPageSprite_", keyPageSprite_);
        LibCore::ImGuiHelper::OnDrawInputField("manaArcRadius_", manaArcRadius_);
        LibCore::ImGuiHelper::OnDrawInputField("manaArcStartDeg_", manaArcStartDeg_);
        LibCore::ImGuiHelper::OnDrawInputField("manaArcSpanDeg_", manaArcSpanDeg_);
        LibCore::ImGuiHelper::OnDrawInputField("idleAlphaRate_", idleAlphaRate_);
        LibCore::ImGuiHelper::OnDrawInputField("backScale_", backScale_);
        LibCore::ImGuiHelper::OnDrawInputField("backAlphaRate_", backAlphaRate_);
        LibCore::ImGuiHelper::OnDrawInputField("manaLackIconRate_", manaLackIconRate_);
        LibCore::ImGuiHelper::OnDrawInputField("fadeDuration_secs_", fadeDuration_secs_);
        LibCore::ImGuiHelper::OnDrawInputField("pageSwapDuration_secs_", pageSwapDuration_secs_);
        manaValueColor_.OnDrawGui();
        if (ImGui::Button("Refresh Spells"))
            isSpellsDirty_ = true;
        LibCore::ImGuiHelper::OnDrawInputField("uiSounds_", uiSounds_);
    }
}

#pragma region SerializationMacro
ENGINE_REGISTER_COMPONENT(GamePlay::Ui::SpellPalette);
#pragma endregion
