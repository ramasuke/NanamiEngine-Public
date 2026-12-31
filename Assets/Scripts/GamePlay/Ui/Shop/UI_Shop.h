#pragma once
#include <functional>
#include <memory>
#include <string>
#include <vector>

#include <Engine/Core/Object/Field/Field.h>
#include <Engine/Module/Asset/PrefabGameObject/PrefabGameObjectFile.h>
#include <Engine/Module/Component/ComponentBase.h>
#include <Engine/Module/Component/ImageRenderer/ImageRenderer.h>
#include <Engine/Module/GameObject/Interface/IGameObject.h>
#include <Engine/Module/NanamiUI/TextRenderer/TextRenderer.h>
#include "Scripts/GamePlay/Ui/Shop/Model/ShopModel.h"
#include "Scripts/GamePlay/Ui/Shop/Receipt/Ui_ShopReceipt.h"
#include "Scripts/GamePlay/Ui/Shop/Row/Ui_ShopRow.h"
#include "Scripts/GamePlay/Ui/EventBoard/Row/EventBoardRowPool.h"
#include "Scripts/Core/Game/StatusParameter/Money/Money.h"

namespace GamePlay::Ui
{
    class ShopUi final : public NanamiEngine::Module::Component::ComponentBase
    {
    public:
        void BuildRows(size_t count);
        void SubscribeOnClickRow(const std::function<void(size_t)>& onClick) const;
        [[nodiscard]] size_t MaxVisibleRows() const { return static_cast<size_t>(maxVisibleRows_); }

        void SetTitle(const std::string& title) const;
        void SetMoney(GameCore::StatusParameter::Money balance) const;
        void Bind(const ShopModel& model) const;
        void PlayPaidStamp() const;

    private:
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::PrefabGameObjectFile) rowPrefab_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::GameObject::IGameObject) rowsRoot_;
        [[serialize(0)]] float rowSpacing_px_ = 168.0f;
        [[serialize(0)]] int maxVisibleRows_ = 4;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Component::ImageRenderer) moreAboveMark_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Component::ImageRenderer) moreBelowMark_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::TextRenderer) titleText_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::TextRenderer) restockText_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::TextRenderer) moneyText_;
        [[serialize(0)]] FIELD(ShopReceipt) receipt_;

        EventBoardRowPool<ShopRow> rows_;
        float restockOffsetY_ = 0.0f;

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
            archive(CEREAL_NVP(titleText_));
            archive(CEREAL_NVP(restockText_));
            archive(CEREAL_NVP(moneyText_));
            archive(CEREAL_NVP(receipt_));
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
            if (version >= 0) archive(CEREAL_NVP(titleText_));
            if (version >= 0) archive(CEREAL_NVP(restockText_));
            if (version >= 0) archive(CEREAL_NVP(moneyText_));
            if (version >= 0) archive(CEREAL_NVP(receipt_));
        }
#pragma endregion
    };
}

CEREAL_CLASS_VERSION(GamePlay::Ui::ShopUi, 0);
