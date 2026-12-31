#pragma once
#include <string>

#include <Engine/Core/Object/Field/Field.h>
#include <Engine/Module/Component/ComponentBase.h>
#include <Engine/Module/Component/ImageRenderer/ImageRenderer.h>
#include <Engine/Module/NanamiUI/TextRenderer/TextRenderer.h>
#include "Scripts/Core/Game/PlayerAvatar/InputAction/PlayerAvatarInputDevice.h"

namespace GamePlay::Ui
{
    // NOTE: ロード画面の操作ヒント1行
    // NOTE: アバターが居ないので入力デバイスは自前で判定する
    class LoadingHintCard final : public NanamiEngine::Module::Component::ComponentBase
    {
    public:
        // NOTE: 表示を作り直す。ロード画面を出すたびに呼ぶ
        void Reset();

    private:
        void ApplyGlyph(GameCore::PlayerAvatar::PlayerAvatarInputDevice device) const;

        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::TextRenderer) text_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Component::ImageRenderer) glyph_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::SpriteFile) keyboardGlyphSprite_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::SpriteFile) padGlyphSprite_;
        [[serialize(0)]] std::string hintText_ = "回避の直後は無敵時間が発生する";

#pragma region Serialization Function
    public:
        void OnDrawGui() override;

        template<class Archive>
        void save(Archive& archive, const std::uint32_t version) const
        {
            archive(cereal::base_class<NanamiEngine::Module::Component::ComponentBase>(this));
            archive(CEREAL_NVP(text_));
            archive(CEREAL_NVP(glyph_));
            archive(CEREAL_NVP(keyboardGlyphSprite_));
            archive(CEREAL_NVP(padGlyphSprite_));
            archive(CEREAL_NVP(hintText_));
        }

        template<class Archive>
        void load(Archive& archive, const std::uint32_t version)
        {
            archive(cereal::base_class<NanamiEngine::Module::Component::ComponentBase>(this));
            if (version >= 0) archive(CEREAL_NVP(text_));
            if (version >= 0) archive(CEREAL_NVP(glyph_));
            if (version >= 0) archive(CEREAL_NVP(keyboardGlyphSprite_));
            if (version >= 0) archive(CEREAL_NVP(padGlyphSprite_));
            if (version >= 0) archive(CEREAL_NVP(hintText_));
        }
#pragma endregion
    };
}

CEREAL_CLASS_VERSION(GamePlay::Ui::LoadingHintCard, 0);
