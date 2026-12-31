#pragma once
#include <functional>

#include <Engine/Core/Object/Field/Field.h>
#include <Engine/Module/Asset/Sound/SoundFile.h>
#include <Engine/Module/Asset/Sprite/SpriteFile.h>
#include <Engine/Module/Component/ComponentBase.h>
#include <Engine/Module/Component/ImageRenderer/ImageRenderer.h>
#include <Engine/Module/NanamiUI/Button/NanamiUi_Button.h>
#include <Engine/Module/NanamiUI/TextRenderer/TextRenderer.h>
#include "Data/Character/Data_CharacterData.h"
#include "Scripts/GamePlay/Sound/UiSoundBank.h"

namespace GamePlay::Ui
{
    // NOTE: キャラクター選択の名簿の1行にあたる手配書1枚。中身は Initialize で流し込む
    class CharacterSelectRow final : public NanamiEngine::Module::Component::ComponentBase,
                                     public NanamiEngine::Module::LifeCycleCallback::IAwakable
    {
    public:
        void Initialize(const std::shared_ptr<NanamiEngine::Module::Asset::CharacterData>& character);
        void SubscribeOnClickSelectButton(std::function<void()> onClick);
        void SetHighlighted(bool isHighlighted);

        [[nodiscard]] std::shared_ptr<NanamiEngine::Module::Asset::CharacterData> Data() const { return character_; }

    private:
        void OnAwake() override;
        // NOTE: 生成直後に Initialize が来ても困らないよう、自前の参照はここで揃える
        void EnsureComponents();
        void RefreshAppearance() const;

        FIELD(NanamiEngine::Module::NanamiUi::Button) selectButton_;
        FIELD(NanamiEngine::Module::Component::ImageRenderer) billRenderer_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::TextRenderer) nameText_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::TextRenderer) readingText_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::TextRenderer) taglineText_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Component::ImageRenderer) waxSeal_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Component::ImageRenderer) lockedStamp_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::SpriteFile) selectedBillSprite_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::SpriteFile) unselectedBillSprite_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::SpriteFile) lockedBillSprite_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::SoundFile) hoverSound_;
        // NOTE: 選択中の手配書は一回り大きく見せる
        [[serialize(0)]] float selectedScale_ = 1.08f;
        [[serialize(1)]] FIELD(NanamiEngine::Module::Asset::UiSoundBankData) uiSounds_;

        std::shared_ptr<NanamiEngine::Module::Asset::CharacterData> character_;
        glm::vec3 baseScale_ = glm::vec3(1.0f);
        bool isHighlighted_ = false;
        bool isHovering_ = false;

#pragma region Serialization Function
    public:
        void OnDrawGui() override;

        template<typename Archive>
        void save(Archive& archive, const std::uint32_t version) const
        {
            archive(cereal::base_class<NanamiEngine::Module::Component::ComponentBase>(this));
            archive(CEREAL_NVP(nameText_));
            archive(CEREAL_NVP(readingText_));
            archive(CEREAL_NVP(taglineText_));
            archive(CEREAL_NVP(waxSeal_));
            archive(CEREAL_NVP(lockedStamp_));
            archive(CEREAL_NVP(selectedBillSprite_));
            archive(CEREAL_NVP(unselectedBillSprite_));
            archive(CEREAL_NVP(lockedBillSprite_));
            archive(CEREAL_NVP(hoverSound_));
            archive(CEREAL_NVP(selectedScale_));
            archive(CEREAL_NVP(uiSounds_));
        }

        template<typename Archive>
        void load(Archive& archive, const std::uint32_t version)
        {
            archive(cereal::base_class<NanamiEngine::Module::Component::ComponentBase>(this));
            if (version >= 0) archive(CEREAL_NVP(nameText_));
            if (version >= 0) archive(CEREAL_NVP(readingText_));
            if (version >= 0) archive(CEREAL_NVP(taglineText_));
            if (version >= 0) archive(CEREAL_NVP(waxSeal_));
            if (version >= 0) archive(CEREAL_NVP(lockedStamp_));
            if (version >= 0) archive(CEREAL_NVP(selectedBillSprite_));
            if (version >= 0) archive(CEREAL_NVP(unselectedBillSprite_));
            if (version >= 0) archive(CEREAL_NVP(lockedBillSprite_));
            if (version >= 0) archive(CEREAL_NVP(hoverSound_));
            if (version >= 0) archive(CEREAL_NVP(selectedScale_));
            if (version >= 1) archive(CEREAL_NVP(uiSounds_));
        }
#pragma endregion
    };
}

CEREAL_CLASS_VERSION(GamePlay::Ui::CharacterSelectRow, 1);
