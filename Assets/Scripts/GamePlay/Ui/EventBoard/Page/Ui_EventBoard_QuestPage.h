#pragma once
#include <functional>
#include <memory>
#include <vector>

#include <cereal/types/vector.hpp>
#include <Engine/LibCore/cereal/glm/GlmHelper.h>
#include <Engine/Core/Object/Field/Field.h>
#include <Engine/Module/Asset/PrefabGameObject/PrefabGameObjectFile.h>
#include <Engine/Module/Asset/Sprite/SpriteFile.h>
#include <Engine/Module/Color/Color32.h>
#include <Engine/Module/Component/ComponentBase.h>
#include <Engine/Module/Component/ImageRenderer/ImageRenderer.h>
#include <Engine/Module/GameObject/Interface/IGameObject.h>
#include <Engine/Module/NanamiUI/TextRenderer/TextRenderer.h>
#include "Scripts/GamePlay/Ui/EventBoard/Model/QuestBoardModel.h"
#include "Scripts/GamePlay/Ui/EventBoard/Row/Ui_EventBoard_QuestRow.h"
#include "Scripts/GamePlay/Ui/EventBoard/Row/EventBoardRowPool.h"
#include <Engine/Core/Platform/Handle/DxHandle.h>

namespace GamePlay::Ui
{
    // NOTE: 掲示板の「依頼」の頁。依頼書の札の一覧と、選んだ依頼書の詳細
    class EventBoardQuestPage final : public NanamiEngine::Module::Component::ComponentBase
    {
    public:
        void BuildRows(size_t count);
        void SubscribeOnClickRow(std::function<void(size_t)> onClick) const;
        [[nodiscard]] size_t MaxVisibleRows() const { return static_cast<size_t>(maxVisibleRows_); }

        void Bind(const QuestBoardModel& model) const;

    private:
        // NOTE: entry が nullptr なら「依頼なし」を出す
        void ShowDetail(const QuestBoardEntry* entry) const;
        // NOTE: 大きさがまちまちなステージのサムネイルを写真枠いっぱいに縮める
        void FitPhotoToFrame(NanamiEngine::Platform::GraphHandle photoHandle) const;

        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::PrefabGameObjectFile) rowPrefab_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::GameObject::IGameObject) rowsRoot_;
        [[serialize(0)]] float rowSpacing_px_ = 150.0f;
        [[serialize(0)]] int maxVisibleRows_ = 4;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Component::ImageRenderer) moreAboveMark_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Component::ImageRenderer) moreBelowMark_;

        [[serialize(0)]] FIELD(NanamiEngine::Module::GameObject::IGameObject) detailRoot_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::GameObject::IGameObject) detailPhotoRoot_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Component::ImageRenderer) detailPhoto_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Component::ImageRenderer) detailEventChip_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::TextRenderer) detailEventText_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::TextRenderer) detailTitleText_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::TextRenderer) detailClientText_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::TextRenderer) detailPlaceText_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::TextRenderer) detailStateText_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::TextRenderer) detailGoalText_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::TextRenderer) detailRewardText_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::TextRenderer) detailLimitText_;
        [[serialize(0)]] std::vector<FIELD(NanamiEngine::Module::NanamiUi::TextRenderer)> detailDescriptionLines_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Component::ImageRenderer) detailSeal_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::TextRenderer) emptyText_;

        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::SpriteFile) openSealSprite_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::SpriteFile) takingSealSprite_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::SpriteFile) clearedSealSprite_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::SpriteFile) preparingSealSprite_;
        [[serialize(0)]] NanamiEngine::Color32 takingStateColor_  = NanamiEngine::Color32(146, 38, 30);
        [[serialize(0)]] NanamiEngine::Color32 defaultStateColor_ = NanamiEngine::Color32(48, 30, 20);
        [[serialize(1)]] FIELD(NanamiEngine::Module::Asset::SpriteFile) lockedSealSprite_;
        // NOTE: 写真枠の内側の大きさ。サムネイルはこれを覆う倍率に縮める
        [[serialize(2)]] glm::vec2 detailPhotoSize_px_ = glm::vec2(400.0f, 240.0f);

        EventBoardRowPool<EventBoardQuestRow> rows_;

#pragma region Serialization Function
    public:
        void OnDrawGui() override;

        template<typename Archive>
        void save(Archive& archive, const std::uint32_t version) const
        {
            archive(cereal::base_class<NanamiEngine::Module::Component::ComponentBase>(this));
            archive(CEREAL_NVP(rowPrefab_));
            archive(CEREAL_NVP(rowsRoot_));
            archive(CEREAL_NVP(rowSpacing_px_));
            archive(CEREAL_NVP(maxVisibleRows_));
            archive(CEREAL_NVP(moreAboveMark_));
            archive(CEREAL_NVP(moreBelowMark_));
            archive(CEREAL_NVP(detailRoot_));
            archive(CEREAL_NVP(detailPhotoRoot_));
            archive(CEREAL_NVP(detailPhoto_));
            archive(CEREAL_NVP(detailEventChip_));
            archive(CEREAL_NVP(detailEventText_));
            archive(CEREAL_NVP(detailTitleText_));
            archive(CEREAL_NVP(detailClientText_));
            archive(CEREAL_NVP(detailPlaceText_));
            archive(CEREAL_NVP(detailStateText_));
            archive(CEREAL_NVP(detailGoalText_));
            archive(CEREAL_NVP(detailRewardText_));
            archive(CEREAL_NVP(detailLimitText_));
            archive(CEREAL_NVP(detailDescriptionLines_));
            archive(CEREAL_NVP(detailSeal_));
            archive(CEREAL_NVP(emptyText_));
            archive(CEREAL_NVP(openSealSprite_));
            archive(CEREAL_NVP(takingSealSprite_));
            archive(CEREAL_NVP(clearedSealSprite_));
            archive(CEREAL_NVP(preparingSealSprite_));
            archive(CEREAL_NVP(takingStateColor_));
            archive(CEREAL_NVP(defaultStateColor_));
            archive(CEREAL_NVP(lockedSealSprite_));
            archive(CEREAL_NVP(detailPhotoSize_px_));
        }

        template<typename Archive>
        void load(Archive& archive, const std::uint32_t version)
        {
            archive(cereal::base_class<NanamiEngine::Module::Component::ComponentBase>(this));
            if (version >= 0) archive(CEREAL_NVP(rowPrefab_));
            if (version >= 0) archive(CEREAL_NVP(rowsRoot_));
            if (version >= 0) archive(CEREAL_NVP(rowSpacing_px_));
            if (version >= 0) archive(CEREAL_NVP(maxVisibleRows_));
            if (version >= 0) archive(CEREAL_NVP(moreAboveMark_));
            if (version >= 0) archive(CEREAL_NVP(moreBelowMark_));
            if (version >= 0) archive(CEREAL_NVP(detailRoot_));
            if (version >= 0) archive(CEREAL_NVP(detailPhotoRoot_));
            if (version >= 0) archive(CEREAL_NVP(detailPhoto_));
            if (version >= 0) archive(CEREAL_NVP(detailEventChip_));
            if (version >= 0) archive(CEREAL_NVP(detailEventText_));
            if (version >= 0) archive(CEREAL_NVP(detailTitleText_));
            if (version >= 0) archive(CEREAL_NVP(detailClientText_));
            if (version >= 0) archive(CEREAL_NVP(detailPlaceText_));
            if (version < 3)
            {
                std::vector<FIELD(NanamiEngine::Module::Component::ImageRenderer)> legacyDetailRankPips;
                archive(cereal::make_nvp("detailRankPips_", legacyDetailRankPips));
            }
            if (version >= 0) archive(CEREAL_NVP(detailStateText_));
            if (version >= 0) archive(CEREAL_NVP(detailGoalText_));
            if (version >= 0) archive(CEREAL_NVP(detailRewardText_));
            if (version >= 0) archive(CEREAL_NVP(detailLimitText_));
            if (version >= 0) archive(CEREAL_NVP(detailDescriptionLines_));
            if (version >= 0) archive(CEREAL_NVP(detailSeal_));
            if (version >= 0) archive(CEREAL_NVP(emptyText_));
            if (version < 3)
            {
                FIELD(NanamiEngine::Module::Asset::SpriteFile) legacyFilledPipSprite;
                FIELD(NanamiEngine::Module::Asset::SpriteFile) legacyEmptyPipSprite;
                archive(cereal::make_nvp("filledPipSprite_", legacyFilledPipSprite));
                archive(cereal::make_nvp("emptyPipSprite_", legacyEmptyPipSprite));
            }
            if (version >= 0) archive(CEREAL_NVP(openSealSprite_));
            if (version >= 0) archive(CEREAL_NVP(takingSealSprite_));
            if (version >= 0) archive(CEREAL_NVP(clearedSealSprite_));
            if (version >= 0) archive(CEREAL_NVP(preparingSealSprite_));
            if (version >= 0) archive(CEREAL_NVP(takingStateColor_));
            if (version >= 0) archive(CEREAL_NVP(defaultStateColor_));
            if (version >= 1) archive(CEREAL_NVP(lockedSealSprite_));
            if (version >= 2) archive(CEREAL_NVP(detailPhotoSize_px_));
        }
#pragma endregion
    };
}

CEREAL_CLASS_VERSION(GamePlay::Ui::EventBoardQuestPage, 3);
