#pragma once
#include <memory>
#include <vector>

#include <cereal/types/vector.hpp>
#include <Engine/Core/Object/Field/Field.h>
#include <Engine/Module/Component/BlendImageRenderer/BlendImageRenderer.h>
#include <Engine/Module/Component/ComponentBase.h>
#include <Engine/Module/Component/ImageRenderer/ImageRenderer.h>
#include <Engine/Module/GameObject/Interface/IGameObject.h>
#include <Engine/Module/LifeCycleCallback/Update/IUpdatable.h>
#include <Engine/Module/NanamiUI/TextRenderer/TextRenderer.h>
#include <Engine/LibCore/Tween/Player/TweenPlayer.h>
#include "Data/Item/Data_ItemData.h"
#include "Scripts/GamePlay/Ui/Shop/Model/ShopModel.h"
#include "Scripts/Core/Game/StatusParameter/Money/Money.h"

namespace GamePlay::Ui
{
    // NOTE: 勘定書きに書く中身
    struct ShopReceiptContent final
    {
        std::shared_ptr<NanamiEngine::Module::Asset::ItemData> item;
        GameCore::StatusParameter::Money price;
        int quantity    = 1;
        int maxQuantity = 0;
        int owned       = 0;
        GameCore::StatusParameter::Money balance;
        ShopRefusal refusal = ShopRefusal::None;
    };

    // NOTE: 店の勘定書き。選んだ品の値を書き、買えないときは朱で理由を出す
    class ShopReceipt final : public NanamiEngine::Module::Component::ComponentBase,
                              public NanamiEngine::Module::LifeCycleCallback::IUpdatable
    {
    public:
        // NOTE: content の item が nullptr なら、品が 1 つも無い店として中身を全部隠す
        void Show(const ShopReceiptContent& content) const;
        // NOTE: 買えたときに朱の「毎度」判を押す
        void PlayPaidStamp();

    private:
        void OnUpdate() override;

        [[serialize(0)]] FIELD(NanamiEngine::Module::GameObject::IGameObject) contentRoot_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Component::ImageRenderer) iconRenderer_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::TextRenderer) nameText_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::TextRenderer) ownedText_;
        [[serialize(0)]] std::vector<FIELD(NanamiEngine::Module::NanamiUi::TextRenderer)> descriptionLines_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::TextRenderer) unitPriceText_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::TextRenderer) quantityText_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::BlendImageRenderer) decreaseMark_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::BlendImageRenderer) increaseMark_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::TextRenderer) totalText_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::TextRenderer) afterPaymentText_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::TextRenderer) refusalText_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::BlendImageRenderer) paidStamp_;
        [[serialize(0)]] int markActiveBlendRate_   = 255;
        [[serialize(0)]] int markInactiveBlendRate_ = 70;
        [[serialize(0)]] float stampDuration_secs_ = 0.6f;
        [[serialize(0)]] float stampStartScale_ = 1.6f;
        // NOTE: 判は stampDuration_secs_ のこの割合まで大きく、stampFadeRate_ から薄れる
        [[serialize(1)]] float stampPressRate_ = 0.2f;
        [[serialize(1)]] float stampFadeRate_ = 0.7f;

        // NOTE: 2本とも同じ長さ。終わりは stampAlpha_ で判定する
        LibCore::Tween::TweenPlayer<float> stampScale_;
        LibCore::Tween::TweenPlayer<float> stampAlpha_;
        glm::vec3 stampBaseScale_ = glm::vec3(1.0f);

#pragma region Serialization Function
    public:
        void OnDrawGui() override;

        template<typename Archive>
        void save(Archive& archive, const std::uint32_t version) const
        {
            archive(cereal::base_class<NanamiEngine::Module::Component::ComponentBase>(this));
            archive(CEREAL_NVP(contentRoot_));
            archive(CEREAL_NVP(iconRenderer_));
            archive(CEREAL_NVP(nameText_));
            archive(CEREAL_NVP(ownedText_));
            archive(CEREAL_NVP(descriptionLines_));
            archive(CEREAL_NVP(unitPriceText_));
            archive(CEREAL_NVP(quantityText_));
            archive(CEREAL_NVP(decreaseMark_));
            archive(CEREAL_NVP(increaseMark_));
            archive(CEREAL_NVP(totalText_));
            archive(CEREAL_NVP(afterPaymentText_));
            archive(CEREAL_NVP(refusalText_));
            archive(CEREAL_NVP(paidStamp_));
            archive(CEREAL_NVP(markActiveBlendRate_));
            archive(CEREAL_NVP(markInactiveBlendRate_));
            archive(CEREAL_NVP(stampDuration_secs_));
            archive(CEREAL_NVP(stampStartScale_));
            archive(CEREAL_NVP(stampPressRate_));
            archive(CEREAL_NVP(stampFadeRate_));
        }

        template<typename Archive>
        void load(Archive& archive, const std::uint32_t version)
        {
            archive(cereal::base_class<NanamiEngine::Module::Component::ComponentBase>(this));
            if (version >= 0) archive(CEREAL_NVP(contentRoot_));
            if (version >= 0) archive(CEREAL_NVP(iconRenderer_));
            if (version >= 0) archive(CEREAL_NVP(nameText_));
            if (version >= 0) archive(CEREAL_NVP(ownedText_));
            if (version >= 0) archive(CEREAL_NVP(descriptionLines_));
            if (version >= 0) archive(CEREAL_NVP(unitPriceText_));
            if (version >= 0) archive(CEREAL_NVP(quantityText_));
            if (version >= 0) archive(CEREAL_NVP(decreaseMark_));
            if (version >= 0) archive(CEREAL_NVP(increaseMark_));
            if (version >= 0) archive(CEREAL_NVP(totalText_));
            if (version >= 0) archive(CEREAL_NVP(afterPaymentText_));
            if (version >= 0) archive(CEREAL_NVP(refusalText_));
            if (version >= 0) archive(CEREAL_NVP(paidStamp_));
            if (version >= 0) archive(CEREAL_NVP(markActiveBlendRate_));
            if (version >= 0) archive(CEREAL_NVP(markInactiveBlendRate_));
            if (version >= 0) archive(CEREAL_NVP(stampDuration_secs_));
            if (version >= 0) archive(CEREAL_NVP(stampStartScale_));
            if (version >= 1) archive(CEREAL_NVP(stampPressRate_));
            if (version >= 1) archive(CEREAL_NVP(stampFadeRate_));
        }
#pragma endregion
    };
}

CEREAL_CLASS_VERSION(GamePlay::Ui::ShopReceipt, 1);
