#pragma once
#include <functional>
#include <memory>
#include <vector>

#include <cereal/types/vector.hpp>
#include <Engine/Core/Object/Field/Field.h>
#include <Engine/Module/Asset/Sound/SoundFile.h>
#include <Engine/Module/Asset/Sprite/SpriteFile.h>
#include <Engine/Module/Component/ComponentBase.h>
#include <Engine/Module/Component/ImageRenderer/ImageRenderer.h>
#include <Engine/Module/LifeCycleCallback/Awake/IAwakable.h>
#include <Engine/Module/NanamiUI/Button/NanamiUi_Button.h>
#include <Engine/Module/NanamiUI/TextRenderer/TextRenderer.h>
#include "Scripts/GamePlay/Ui/EventBoard/Model/QuestBoardModel.h"
#include "Scripts/GamePlay/Sound/UiSoundBank.h"

namespace GamePlay::Ui
{
    // NOTE: 受注中・達成・準備中・未解放の判の絵。受付中は nullptr(判を押さない)
    struct QuestBoardStampSprites
    {
        std::shared_ptr<NanamiEngine::Module::Asset::SpriteFile> taking;
        std::shared_ptr<NanamiEngine::Module::Asset::SpriteFile> cleared;
        std::shared_ptr<NanamiEngine::Module::Asset::SpriteFile> preparing;
        std::shared_ptr<NanamiEngine::Module::Asset::SpriteFile> locked;

        [[nodiscard]] std::shared_ptr<NanamiEngine::Module::Asset::SpriteFile> For(QuestBoardState state) const;
    };

    // NOTE: 掲示板に貼った依頼書の札1枚。行は表示窓の分だけ作って使い回すので、中身は Bind のたびに差し替える
    class EventBoardQuestRow final : public NanamiEngine::Module::Component::ComponentBase,
                                     public NanamiEngine::Module::LifeCycleCallback::IAwakable
    {
    public:
        void Bind(const QuestBoardEntry& entry);
        void SubscribeOnClickSelectButton(std::function<void()> onClick);
        void SetHighlighted(bool isHighlighted);

    private:
        void OnAwake() override;
        // NOTE: 生成直後に Bind が来ても困らないよう、自前の参照はここで揃える
        void EnsureComponents();
        void RefreshAppearance() const;

        FIELD(NanamiEngine::Module::NanamiUi::Button) selectButton_;
        FIELD(NanamiEngine::Module::Component::ImageRenderer) ticketRenderer_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::TextRenderer) titleText_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::TextRenderer) placeText_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::TextRenderer) rewardText_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Component::ImageRenderer) eventChip_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Component::ImageRenderer) stateStamp_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Component::ImageRenderer) waxSeal_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::SpriteFile) takingStampSprite_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::SpriteFile) clearedStampSprite_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::SpriteFile) preparingStampSprite_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::SpriteFile) selectedTicketSprite_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::SpriteFile) unselectedTicketSprite_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::SoundFile) hoverSound_;
        [[serialize(0)]] float selectedScale_ = 1.05f;
        [[serialize(1)]] FIELD(NanamiEngine::Module::Asset::SpriteFile) lockedStampSprite_;
        [[serialize(2)]] FIELD(NanamiEngine::Module::Asset::UiSoundBankData) uiSounds_;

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
            archive(CEREAL_NVP(titleText_));
            archive(CEREAL_NVP(placeText_));
            archive(CEREAL_NVP(rewardText_));
            archive(CEREAL_NVP(eventChip_));
            archive(CEREAL_NVP(stateStamp_));
            archive(CEREAL_NVP(waxSeal_));
            archive(CEREAL_NVP(takingStampSprite_));
            archive(CEREAL_NVP(clearedStampSprite_));
            archive(CEREAL_NVP(preparingStampSprite_));
            archive(CEREAL_NVP(selectedTicketSprite_));
            archive(CEREAL_NVP(unselectedTicketSprite_));
            archive(CEREAL_NVP(hoverSound_));
            archive(CEREAL_NVP(selectedScale_));
            archive(CEREAL_NVP(lockedStampSprite_));
            archive(CEREAL_NVP(uiSounds_));
        }

        template<typename Archive>
        void load(Archive& archive, const std::uint32_t version)
        {
            archive(cereal::base_class<NanamiEngine::Module::Component::ComponentBase>(this));
            if (version >= 0) archive(CEREAL_NVP(titleText_));
            if (version >= 0) archive(CEREAL_NVP(placeText_));
            if (version >= 0) archive(CEREAL_NVP(rewardText_));
            if (version >= 0) archive(CEREAL_NVP(eventChip_));
            if (version >= 0) archive(CEREAL_NVP(stateStamp_));
            if (version >= 0) archive(CEREAL_NVP(waxSeal_));
            if (version < 3)
            {
                std::vector<FIELD(NanamiEngine::Module::Component::ImageRenderer)> legacyRankPips;
                FIELD(NanamiEngine::Module::Asset::SpriteFile) legacyFilledPipSprite;
                FIELD(NanamiEngine::Module::Asset::SpriteFile) legacyEmptyPipSprite;
                archive(cereal::make_nvp("rankPips_", legacyRankPips));
                archive(cereal::make_nvp("filledPipSprite_", legacyFilledPipSprite));
                archive(cereal::make_nvp("emptyPipSprite_", legacyEmptyPipSprite));
            }
            if (version >= 0) archive(CEREAL_NVP(takingStampSprite_));
            if (version >= 0) archive(CEREAL_NVP(clearedStampSprite_));
            if (version >= 0) archive(CEREAL_NVP(preparingStampSprite_));
            if (version >= 0) archive(CEREAL_NVP(selectedTicketSprite_));
            if (version >= 0) archive(CEREAL_NVP(unselectedTicketSprite_));
            if (version >= 0) archive(CEREAL_NVP(hoverSound_));
            if (version >= 0) archive(CEREAL_NVP(selectedScale_));
            if (version >= 1) archive(CEREAL_NVP(lockedStampSprite_));
            if (version >= 2) archive(CEREAL_NVP(uiSounds_));
        }
#pragma endregion
    };
}

CEREAL_CLASS_VERSION(GamePlay::Ui::EventBoardQuestRow, 3);
