#pragma once
#include <cstdint>
#include <memory>

#include <Engine/Core/Object/Field/Field.h>
#include <Engine/Module/Asset/PrefabGameObject/PrefabGameObjectFile.h>
#include <Engine/Module/Component/ComponentBase.h>
#include <Engine/Module/LifeCycleCallback/Start/IStartable.h>
#include <Engine/Module/LifeCycleCallback/Update/IUpdatable.h>
#include <Packages/UiFlow/UiFlow.h>
#include "Scripts/GamePlay/Sound/UiSoundBank.h"

namespace GamePlay::Ui
{
    class AssetUpdatePresenter;
    class TitleScreenUi;

    class TitleScreenPresenter final : public NanamiEngine::Module::Component::ComponentBase,
                                       public NanamiEngine::Module::LifeCycleCallback::IStartable,
                                       public NanamiEngine::Module::LifeCycleCallback::IUpdatable
    {
    private:
        enum class Phase : std::uint8_t
        {
            Press,
            Menu,
            Settings,
            Leaving,
        };

        void OnStart () override;
        void OnUpdate() override;

        void Select(int index);
        void Decide(int index);
        void StartGame();
        void OpenSettings();
        void ExitGame();

        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::PrefabGameObjectFile) assetUpdatePrefab_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::UiSoundBankData) uiSounds_;
        [[serialize(1)]] FIELD(NanamiEngine::Module::Asset::PrefabGameObjectFile) settingsPrefab_;

        std::shared_ptr<TitleScreenUi> view_;
        std::shared_ptr<NanamiEngine::UiFlow::UiScreen> screen_;
        std::weak_ptr<AssetUpdatePresenter> assetUpdate_;
        Phase phase_ = Phase::Press;
        int selection_ = 0;

#pragma region Serialization Function
    public:
        void OnDrawGui() override;

        template<class Archive>
        void save(Archive& archive, const std::uint32_t version) const
        {
            archive(cereal::base_class<NanamiEngine::Module::Component::ComponentBase>(this));
            archive(CEREAL_NVP(assetUpdatePrefab_));
            archive(CEREAL_NVP(uiSounds_));
            archive(CEREAL_NVP(settingsPrefab_));
        }

        template<class Archive>
        void load(Archive& archive, const std::uint32_t version)
        {
            archive(cereal::base_class<NanamiEngine::Module::Component::ComponentBase>(this));
            if (version >= 0) archive(CEREAL_NVP(assetUpdatePrefab_));
            if (version >= 0) archive(CEREAL_NVP(uiSounds_));
            if (version >= 1) archive(CEREAL_NVP(settingsPrefab_));
        }
#pragma endregion
    };
}

CEREAL_CLASS_VERSION(GamePlay::Ui::TitleScreenPresenter, 1);
