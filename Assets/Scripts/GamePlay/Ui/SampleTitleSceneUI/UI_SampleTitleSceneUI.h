#pragma once
#include <memory>
#include <Engine/Core/Object/Field/Field.h>
#include <Engine/Module/Asset/PrefabGameObject/PrefabGameObjectFile.h>
#include <Engine/Module/Component/ComponentBase.h>
#include <Engine/Module/NanamiUI/Button/NanamiUi_Button.h>
#include "Scripts/GamePlay/Sound/UiSoundBank.h"

namespace GamePlay::Ui
{
    class AssetUpdatePresenter;

    class SampleTitleScene final : public NanamiEngine::Module::Component::ComponentBase,
                                   public NanamiEngine::Module::LifeCycleCallback::IStartable
    {
    private:
        void OnStart() override;
        void OnGameStart();

        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::Button) gameStartButton_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::Button) gameExitButton_;
        // NOTE: 配信アセットの更新画面。更新が済むまではゲームを始めさせない
        [[serialize(1)]] FIELD(NanamiEngine::Module::Asset::PrefabGameObjectFile) assetUpdatePrefab_;
        [[serialize(2)]] FIELD(NanamiEngine::Module::Asset::UiSoundBankData) uiSounds_;

        std::weak_ptr<AssetUpdatePresenter> assetUpdate_;

#pragma region Serialization Function
    public:
        void OnDrawGui() override;
        template<class Archive>
        void save(Archive& archive, const std::uint32_t version) const {
            archive(cereal::base_class<ComponentBase>(this));
            archive(CEREAL_NVP(gameStartButton_));
            archive(CEREAL_NVP(gameExitButton_));
            archive(CEREAL_NVP(assetUpdatePrefab_));
            archive(CEREAL_NVP(uiSounds_));
        }

        template<class Archive>
        void load(Archive& archive, const std::uint32_t version) {
            archive(cereal::base_class<ComponentBase>(this));
            if (version >= 0) archive(CEREAL_NVP(gameStartButton_));
            if (version >= 0) archive(CEREAL_NVP(gameExitButton_));
            if (version >= 1) archive(CEREAL_NVP(assetUpdatePrefab_));
            if (version >= 2) archive(CEREAL_NVP(uiSounds_));
        }
#pragma endregion
    };
}

CEREAL_CLASS_VERSION(GamePlay::Ui::SampleTitleScene, 2);
