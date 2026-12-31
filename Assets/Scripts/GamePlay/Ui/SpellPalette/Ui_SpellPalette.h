#pragma once
#include <array>
#include <memory>

#include <Engine/LibCore/cereal/glm/GlmHelper.h>
#include <Engine/Core/Object/Field/Field.h>
#include <Engine/Module/Asset/PrefabGameObject/PrefabGameObjectFile.h>
#include <Engine/Module/Asset/Sprite/SpriteFile.h>
#include <Engine/Module/Color/Color32.h>
#include <Engine/Module/Component/ComponentBase.h>
#include <Engine/Module/Component/BlendImageRenderer/BlendImageRenderer.h>
#include <Engine/Module/Component/CircleGaugeRenderer/CircleGaugeRenderer.h>
#include <Engine/Module/NanamiUI/TextRenderer/TextRenderer.h>
#include <Engine/LibCore/Tween/Player/TweenPlayer.h>
#include "Scripts/Core/Game/PlayerAvatar/InputAction/PlayerAvatarInputDevice.h"
#include "Scripts/Core/Game/PlayerAvatar/MagicCaster/Spell/MagicCasterSpellSlot.h"
#include "Scripts/GamePlay/Sound/UiSoundBank.h"

namespace GamePlay::PlayerAvatar::MagicCaster
{
    class MagicCasterAvatar;
}

namespace GamePlay::Ui
{
    class SpellSlot;

    // NOTE: 画面左下の魔法陣。2ページを LT+RB か右クリックで入れ替え、外周の弧が MP
    class SpellPalette final : public NanamiEngine::Module::Component::ComponentBase,
                               public NanamiEngine::Module::LifeCycleCallback::IUpdatable
    {
    public:
        void Initialize(const std::weak_ptr<GamePlay::PlayerAvatar::MagicCaster::MagicCasterAvatar>& avatar);

    private:
        void OnUpdate() override;

        void SpawnSlots();
        // NOTE: 枠のアイコンと消費 MP を作り直す。装備が変わったときだけ呼ぶ
        void RefreshSpells();
        void ApplyDeviceGlyphs();
        void PresentSlots(float groupAlpha);
        void PresentNames(float groupAlpha) const;
        void PresentMana(float groupAlpha) const;
        void FadeOut();
        // NOTE: 0 が上、1 が右、2 が下、3 が左の向きごとの、手前の置き場所と奥の置き場所
        [[nodiscard]] glm::vec3 FrontAnchorPos(int direction) const;
        [[nodiscard]] glm::vec3 BackAnchorPos (int direction) const;
        [[nodiscard]] int FrontPage() const { return pageSwap_.Value() >= 0.5f ? 1 : 0; }

        [[serialize(0)]] FIELD(NanamiEngine::Module::GameObject::IGameObject) slotsRoot_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::PrefabGameObjectFile) slotPrefab_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::GameObject::IGameObject) anchorTop_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::GameObject::IGameObject) anchorRight_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::GameObject::IGameObject) anchorBottom_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::GameObject::IGameObject) anchorLeft_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::GameObject::IGameObject) anchorTopRight_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::GameObject::IGameObject) anchorBottomRight_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::GameObject::IGameObject) anchorBottomLeft_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::GameObject::IGameObject) anchorTopLeft_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::TextRenderer) nameTop_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::TextRenderer) nameRight_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::TextRenderer) nameBottom_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::TextRenderer) nameLeft_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::BlendImageRenderer) halo_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::BlendImageRenderer) circle_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::BlendImageRenderer) manaTrack_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::CircleGaugeRenderer) manaFill_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::BlendImageRenderer) manaTip_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::TextRenderer) manaLabel_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::TextRenderer) manaValue_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::BlendImageRenderer) paletteGlyph_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::BlendImageRenderer) pageGlyph_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::TextRenderer) pageText_;

        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::SpriteFile) padGlyphTop_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::SpriteFile) padGlyphRight_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::SpriteFile) padGlyphBottom_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::SpriteFile) padGlyphLeft_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::SpriteFile) keyGlyphTop_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::SpriteFile) keyGlyphRight_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::SpriteFile) keyGlyphBottom_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::SpriteFile) keyGlyphLeft_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::SpriteFile) padPaletteSprite_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::SpriteFile) keyPaletteSprite_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::SpriteFile) padPageSprite_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::SpriteFile) keyPageSprite_;

        // NOTE: MP の弧。manaFill_ の startPercent_ / spanPercent_ と同じ弧を、先端の光を置くために角度で持つ
        [[serialize(0)]] float manaArcRadius_ = 138.0f;
        [[serialize(0)]] float manaArcStartDeg_ = 210.0f;
        [[serialize(0)]] float manaArcSpanDeg_ = 300.0f;
        // NOTE: LT を離している間の濃さ
        [[serialize(0)]] float idleAlphaRate_ = 0.75f;
        // NOTE: 斜めの奥のページの大きさと濃さ
        [[serialize(0)]] float backScale_ = 0.56f;
        [[serialize(0)]] float backAlphaRate_ = 0.6f;
        // NOTE: MP が足りない魔法のアイコンの濃さ
        [[serialize(0)]] float manaLackIconRate_ = 0.45f;
        [[serialize(0)]] float fadeDuration_secs_ = 0.2f;
        [[serialize(0)]] float pageSwapDuration_secs_ = 0.15f;
        [[serialize(0)]] NanamiEngine::Color32 manaValueColor_ = NanamiEngine::Color32(248, 246, 255);
        [[serialize(1)]] FIELD(NanamiEngine::Module::Asset::UiSoundBankData) uiSounds_;

        std::weak_ptr<GamePlay::PlayerAvatar::MagicCaster::MagicCasterAvatar> avatar_;
        std::array<std::weak_ptr<SpellSlot>, GameCore::PlayerAvatar::MagicCaster::SPELL_LOADOUT_SLOT_COUNT> slotViews_;
        std::array<bool, GameCore::PlayerAvatar::MagicCaster::SPELL_LOADOUT_SLOT_COUNT> shownManaLack_ {};
        LibCore::Tween::TweenPlayer<float> visibleFade_;
        LibCore::Tween::TweenPlayer<float> openFade_;
        LibCore::Tween::TweenPlayer<float> pageSwap_;
        bool  isSpawned_      = false;
        bool  isSpellsDirty_  = true;
        bool  isDeviceDirty_  = true;
        // NOTE: 開いた瞬間・頁が変わった瞬間に音を鳴らすための前フレームの状態
        bool  wasOpen_        = false;
        bool  wasSecondPage_  = false;
        bool  hasReadInput_   = false;
        GameCore::PlayerAvatar::PlayerAvatarInputDevice device_ = GameCore::PlayerAvatar::PlayerAvatarInputDevice::KeyboardMouse;

#pragma region Serialization Function
    public:
        void OnDrawGui() override;

        template<class Archive>
        void save(Archive& archive, const std::uint32_t version) const {
            archive(cereal::base_class<ComponentBase>(this));
            archive(CEREAL_NVP(slotsRoot_));
            archive(CEREAL_NVP(slotPrefab_));
            archive(CEREAL_NVP(anchorTop_));
            archive(CEREAL_NVP(anchorRight_));
            archive(CEREAL_NVP(anchorBottom_));
            archive(CEREAL_NVP(anchorLeft_));
            archive(CEREAL_NVP(anchorTopRight_));
            archive(CEREAL_NVP(anchorBottomRight_));
            archive(CEREAL_NVP(anchorBottomLeft_));
            archive(CEREAL_NVP(anchorTopLeft_));
            archive(CEREAL_NVP(nameTop_));
            archive(CEREAL_NVP(nameRight_));
            archive(CEREAL_NVP(nameBottom_));
            archive(CEREAL_NVP(nameLeft_));
            archive(CEREAL_NVP(halo_));
            archive(CEREAL_NVP(circle_));
            archive(CEREAL_NVP(manaTrack_));
            archive(CEREAL_NVP(manaFill_));
            archive(CEREAL_NVP(manaTip_));
            archive(CEREAL_NVP(manaLabel_));
            archive(CEREAL_NVP(manaValue_));
            archive(CEREAL_NVP(paletteGlyph_));
            archive(CEREAL_NVP(pageGlyph_));
            archive(CEREAL_NVP(pageText_));
            archive(CEREAL_NVP(padGlyphTop_));
            archive(CEREAL_NVP(padGlyphRight_));
            archive(CEREAL_NVP(padGlyphBottom_));
            archive(CEREAL_NVP(padGlyphLeft_));
            archive(CEREAL_NVP(keyGlyphTop_));
            archive(CEREAL_NVP(keyGlyphRight_));
            archive(CEREAL_NVP(keyGlyphBottom_));
            archive(CEREAL_NVP(keyGlyphLeft_));
            archive(CEREAL_NVP(padPaletteSprite_));
            archive(CEREAL_NVP(keyPaletteSprite_));
            archive(CEREAL_NVP(padPageSprite_));
            archive(CEREAL_NVP(keyPageSprite_));
            archive(CEREAL_NVP(manaArcRadius_));
            archive(CEREAL_NVP(manaArcStartDeg_));
            archive(CEREAL_NVP(manaArcSpanDeg_));
            archive(CEREAL_NVP(idleAlphaRate_));
            archive(CEREAL_NVP(backScale_));
            archive(CEREAL_NVP(backAlphaRate_));
            archive(CEREAL_NVP(manaLackIconRate_));
            archive(CEREAL_NVP(fadeDuration_secs_));
            archive(CEREAL_NVP(pageSwapDuration_secs_));
            archive(CEREAL_NVP(manaValueColor_));
            archive(CEREAL_NVP(uiSounds_));
        }

        template<class Archive>
        void load(Archive& archive, const std::uint32_t version) {
            archive(cereal::base_class<ComponentBase>(this));
            if (version >= 0) archive(CEREAL_NVP(slotsRoot_));
            if (version >= 0) archive(CEREAL_NVP(slotPrefab_));
            if (version >= 0) archive(CEREAL_NVP(anchorTop_));
            if (version >= 0) archive(CEREAL_NVP(anchorRight_));
            if (version >= 0) archive(CEREAL_NVP(anchorBottom_));
            if (version >= 0) archive(CEREAL_NVP(anchorLeft_));
            if (version >= 0) archive(CEREAL_NVP(anchorTopRight_));
            if (version >= 0) archive(CEREAL_NVP(anchorBottomRight_));
            if (version >= 0) archive(CEREAL_NVP(anchorBottomLeft_));
            if (version >= 0) archive(CEREAL_NVP(anchorTopLeft_));
            if (version >= 0) archive(CEREAL_NVP(nameTop_));
            if (version >= 0) archive(CEREAL_NVP(nameRight_));
            if (version >= 0) archive(CEREAL_NVP(nameBottom_));
            if (version >= 0) archive(CEREAL_NVP(nameLeft_));
            if (version >= 0) archive(CEREAL_NVP(halo_));
            if (version >= 0) archive(CEREAL_NVP(circle_));
            if (version >= 0) archive(CEREAL_NVP(manaTrack_));
            if (version >= 0) archive(CEREAL_NVP(manaFill_));
            if (version >= 0) archive(CEREAL_NVP(manaTip_));
            if (version >= 0) archive(CEREAL_NVP(manaLabel_));
            if (version >= 0) archive(CEREAL_NVP(manaValue_));
            if (version >= 0) archive(CEREAL_NVP(paletteGlyph_));
            if (version >= 0) archive(CEREAL_NVP(pageGlyph_));
            if (version >= 0) archive(CEREAL_NVP(pageText_));
            if (version >= 0) archive(CEREAL_NVP(padGlyphTop_));
            if (version >= 0) archive(CEREAL_NVP(padGlyphRight_));
            if (version >= 0) archive(CEREAL_NVP(padGlyphBottom_));
            if (version >= 0) archive(CEREAL_NVP(padGlyphLeft_));
            if (version >= 0) archive(CEREAL_NVP(keyGlyphTop_));
            if (version >= 0) archive(CEREAL_NVP(keyGlyphRight_));
            if (version >= 0) archive(CEREAL_NVP(keyGlyphBottom_));
            if (version >= 0) archive(CEREAL_NVP(keyGlyphLeft_));
            if (version >= 0) archive(CEREAL_NVP(padPaletteSprite_));
            if (version >= 0) archive(CEREAL_NVP(keyPaletteSprite_));
            if (version >= 0) archive(CEREAL_NVP(padPageSprite_));
            if (version >= 0) archive(CEREAL_NVP(keyPageSprite_));
            if (version >= 0) archive(CEREAL_NVP(manaArcRadius_));
            if (version >= 0) archive(CEREAL_NVP(manaArcStartDeg_));
            if (version >= 0) archive(CEREAL_NVP(manaArcSpanDeg_));
            if (version >= 0) archive(CEREAL_NVP(idleAlphaRate_));
            if (version >= 0) archive(CEREAL_NVP(backScale_));
            if (version >= 0) archive(CEREAL_NVP(backAlphaRate_));
            if (version >= 0) archive(CEREAL_NVP(manaLackIconRate_));
            if (version >= 0) archive(CEREAL_NVP(fadeDuration_secs_));
            if (version >= 0) archive(CEREAL_NVP(pageSwapDuration_secs_));
            if (version >= 0) archive(CEREAL_NVP(manaValueColor_));
            if (version >= 1) archive(CEREAL_NVP(uiSounds_));
        }
#pragma endregion
    };
}

CEREAL_CLASS_VERSION(GamePlay::Ui::SpellPalette, 1);
