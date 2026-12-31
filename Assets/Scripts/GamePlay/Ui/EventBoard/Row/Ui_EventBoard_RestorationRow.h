#pragma once
#include <functional>
#include <memory>

#include <Engine/Core/Object/Field/Field.h>
#include <Engine/Module/Asset/Sound/SoundFile.h>
#include <Engine/Module/Asset/Sprite/SpriteFile.h>
#include <Engine/Module/Color/Color32.h>
#include <Engine/Module/Component/ComponentBase.h>
#include <Engine/Module/Component/ImageRenderer/ImageRenderer.h>
#include <Engine/Module/LifeCycleCallback/Awake/IAwakable.h>
#include <Engine/Module/NanamiUI/Button/NanamiUi_Button.h>
#include <Engine/Module/NanamiUI/TextRenderer/TextRenderer.h>
#include "Scripts/GamePlay/Ui/EventBoard/Model/RestorationBoardModel.h"
#include "Scripts/GamePlay/Sound/UiSoundBank.h"

namespace GamePlay::Ui
{
    // NOTE: 掲示板の「復興」に貼った普請の札1枚。行は表示窓の分だけ作って使い回すので、中身は Bind のたびに差し替える
    class EventBoardRestorationRow final : public NanamiEngine::Module::Component::ComponentBase,
                                           public NanamiEngine::Module::LifeCycleCallback::IAwakable
    {
    public:
        void Bind(const RestorationBoardEntry& entry);
        void SubscribeOnClickSelectButton(std::function<void()> onClick);
        void SetHighlighted(bool isHighlighted);

    private:
        void OnAwake() override;
        // NOTE: 生成直後に Bind が来ても困らないよう、自前の参照はここで揃える
        void EnsureComponents();
        void RefreshAppearance() const;

        FIELD(NanamiEngine::Module::NanamiUi::Button) selectButton_;
        FIELD(NanamiEngine::Module::Component::ImageRenderer) ticketRenderer_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::TextRenderer) nameText_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::TextRenderer) costText_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::TextRenderer) noteText_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Component::ImageRenderer) stateStamp_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Component::ImageRenderer) waxSeal_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::SpriteFile) restoredStampSprite_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::SpriteFile) lockedStampSprite_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::SpriteFile) selectedTicketSprite_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::SpriteFile) unselectedTicketSprite_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::SoundFile) hoverSound_;
        [[serialize(0)]] float selectedScale_ = 1.05f;
        [[serialize(0)]] NanamiEngine::Color32 defaultNoteColor_ = NanamiEngine::Color32(104, 78, 54);
        [[serialize(0)]] NanamiEngine::Color32 refusedNoteColor_ = NanamiEngine::Color32(146, 38, 30);
        [[serialize(1)]] FIELD(NanamiEngine::Module::Asset::UiSoundBankData) uiSounds_;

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
            archive(CEREAL_NVP(costText_));
            archive(CEREAL_NVP(noteText_));
            archive(CEREAL_NVP(stateStamp_));
            archive(CEREAL_NVP(waxSeal_));
            archive(CEREAL_NVP(restoredStampSprite_));
            archive(CEREAL_NVP(lockedStampSprite_));
            archive(CEREAL_NVP(selectedTicketSprite_));
            archive(CEREAL_NVP(unselectedTicketSprite_));
            archive(CEREAL_NVP(hoverSound_));
            archive(CEREAL_NVP(selectedScale_));
            archive(CEREAL_NVP(defaultNoteColor_));
            archive(CEREAL_NVP(refusedNoteColor_));
            archive(CEREAL_NVP(uiSounds_));
        }

        template<typename Archive>
        void load(Archive& archive, const std::uint32_t version)
        {
            archive(cereal::base_class<NanamiEngine::Module::Component::ComponentBase>(this));
            if (version >= 0) archive(CEREAL_NVP(nameText_));
            if (version >= 0) archive(CEREAL_NVP(costText_));
            if (version >= 0) archive(CEREAL_NVP(noteText_));
            if (version >= 0) archive(CEREAL_NVP(stateStamp_));
            if (version >= 0) archive(CEREAL_NVP(waxSeal_));
            if (version >= 0) archive(CEREAL_NVP(restoredStampSprite_));
            if (version >= 0) archive(CEREAL_NVP(lockedStampSprite_));
            if (version >= 0) archive(CEREAL_NVP(selectedTicketSprite_));
            if (version >= 0) archive(CEREAL_NVP(unselectedTicketSprite_));
            if (version >= 0) archive(CEREAL_NVP(hoverSound_));
            if (version >= 0) archive(CEREAL_NVP(selectedScale_));
            if (version >= 0) archive(CEREAL_NVP(defaultNoteColor_));
            if (version >= 0) archive(CEREAL_NVP(refusedNoteColor_));
            if (version >= 1) archive(CEREAL_NVP(uiSounds_));
        }
#pragma endregion
    };
}

CEREAL_CLASS_VERSION(GamePlay::Ui::EventBoardRestorationRow, 1);
