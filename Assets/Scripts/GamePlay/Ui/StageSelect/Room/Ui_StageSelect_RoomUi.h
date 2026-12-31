#pragma once
#include <string>
#include <vector>

#include <cereal/types/string.hpp>
#include <cereal/types/vector.hpp>
#include <Engine/Core/Object/Field/Field.h>
#include <Engine/Module/Asset/Sprite/SpriteFile.h>
#include <Engine/Module/Component/ComponentBase.h>
#include <Engine/Module/Component/ImageRenderer/ImageRenderer.h>
#include <Engine/Module/GameObject/Interface/IGameObject.h>
#include <Engine/Module/NanamiUI/Button/NanamiUi_Button.h>
#include <Engine/Module/NanamiUI/TextRenderer/TextRenderer.h>
#include "Scripts/GamePlay/Network/Relay/RelayRoom.h"

namespace GamePlay::Ui
{
    // NOTE: ステージ選択の「部屋」の行の見た目。番号で入るときは数字の枠を出す
    class StageSelectRoomUi final : public NanamiEngine::Module::Component::ComponentBase
    {
    public:
        // NOTE: 番号の桁数。枠の数もこれに合わせて prefab を組んである
        [[nodiscard]] int CodeLength() const { return codeLength_; }

        // NOTE: いまの行き方と番号を書く。cursor は入力中の桁で、番号で入るとき以外は負。isCodeReady は番号が揃っているか
        void ShowRoom(Network::RelayRoom::Mode mode, const std::string& code, int cursor, bool isCodeReady);

        [[nodiscard]] NanamiEngine::R4::Observable<NanamiEngine::Module::NanamiUi::MouseState> OnLeftArrowClicked() const { return leftArrowButton_->OnClick(); }
        [[nodiscard]] NanamiEngine::R4::Observable<NanamiEngine::Module::NanamiUi::MouseState> OnRightArrowClicked() const { return rightArrowButton_->OnClick(); }

    private:
        void ShowCode(const std::string& code, int cursor);
        [[nodiscard]] const std::string& TextFor(const std::vector<std::string>& texts, Network::RelayRoom::Mode mode) const;

        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::TextRenderer) modeText_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::TextRenderer) noteText_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::TextRenderer) hintText_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::Button) leftArrowButton_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::Button) rightArrowButton_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::GameObject::IGameObject) digitsRoot_;
        [[serialize(0)]] std::vector<FIELD(NanamiEngine::Module::Component::ImageRenderer)> digitBoxes_;
        [[serialize(0)]] std::vector<FIELD(NanamiEngine::Module::NanamiUi::TextRenderer)> digitTexts_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::SpriteFile) digitSprite_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::SpriteFile) digitFocusSprite_;
        [[serialize(0)]] int codeLength_ = 6;
        // NOTE: 行き方ごとの言葉。RelayRoom::Mode と同じく、相席する・部屋を作る・番号で入るの順
        [[serialize(0)]] std::vector<std::string> modeNames_;
        [[serialize(0)]] std::vector<std::string> modeNotes_;
        // NOTE: 操作ヒント。行き方ごと + 番号がまだ揃っていないとき
        [[serialize(0)]] std::vector<std::string> modeHints_;
        [[serialize(0)]] std::string codeIncompleteHint_;

#pragma region Serialization Function
    public:
        void OnDrawGui() override;

        template<class Archive>
        void save(Archive& archive, const std::uint32_t version) const
        {
            archive(cereal::base_class<NanamiEngine::Module::Component::ComponentBase>(this));
            archive(CEREAL_NVP(modeText_));
            archive(CEREAL_NVP(noteText_));
            archive(CEREAL_NVP(hintText_));
            archive(CEREAL_NVP(leftArrowButton_));
            archive(CEREAL_NVP(rightArrowButton_));
            archive(CEREAL_NVP(digitsRoot_));
            archive(CEREAL_NVP(digitBoxes_));
            archive(CEREAL_NVP(digitTexts_));
            archive(CEREAL_NVP(digitSprite_));
            archive(CEREAL_NVP(digitFocusSprite_));
            archive(CEREAL_NVP(codeLength_));
            archive(CEREAL_NVP(modeNames_));
            archive(CEREAL_NVP(modeNotes_));
            archive(CEREAL_NVP(modeHints_));
            archive(CEREAL_NVP(codeIncompleteHint_));
        }

        template<class Archive>
        void load(Archive& archive, const std::uint32_t version)
        {
            archive(cereal::base_class<NanamiEngine::Module::Component::ComponentBase>(this));
            if (version >= 0) archive(CEREAL_NVP(modeText_));
            if (version >= 0) archive(CEREAL_NVP(noteText_));
            if (version >= 0) archive(CEREAL_NVP(hintText_));
            if (version >= 0) archive(CEREAL_NVP(leftArrowButton_));
            if (version >= 0) archive(CEREAL_NVP(rightArrowButton_));
            if (version >= 0) archive(CEREAL_NVP(digitsRoot_));
            if (version >= 0) archive(CEREAL_NVP(digitBoxes_));
            if (version >= 0) archive(CEREAL_NVP(digitTexts_));
            if (version >= 0) archive(CEREAL_NVP(digitSprite_));
            if (version >= 0) archive(CEREAL_NVP(digitFocusSprite_));
            if (version >= 0) archive(CEREAL_NVP(codeLength_));
            if (version >= 0) archive(CEREAL_NVP(modeNames_));
            if (version >= 0) archive(CEREAL_NVP(modeNotes_));
            if (version >= 0) archive(CEREAL_NVP(modeHints_));
            if (version >= 0) archive(CEREAL_NVP(codeIncompleteHint_));
        }
#pragma endregion
    };
}

CEREAL_CLASS_VERSION(GamePlay::Ui::StageSelectRoomUi, 0);
