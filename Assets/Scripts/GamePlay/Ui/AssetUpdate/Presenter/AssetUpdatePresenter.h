#pragma once
#include <cstdint>
#include <memory>

#include <Engine/Core/Object/Field/Field.h>
#include <Engine/Module/Asset/Sound/SoundFile.h>
#include <Engine/Module/Component/ComponentBase.h>
#include <Engine/Module/LifeCycleCallback/Start/IStartable.h>
#include <Engine/Module/LifeCycleCallback/Update/IUpdatable.h>
#include <Engine/LibCore/Tween/Player/TweenPlayer.h>
#include <Packages/AssetUpdater/Task/AssetUpdateTask.h>
#include <Packages/UiFlow/UiFlow.h>
#include "Scripts/GamePlay/Ui/AssetUpdate/Ui_AssetUpdateTag.h"
#include "Scripts/GamePlay/Sound/UiSoundBank.h"

namespace GamePlay::Ui
{
    class AssetUpdatePresenter final : public NanamiEngine::Module::Component::ComponentBase,
                                       public NanamiEngine::Module::LifeCycleCallback::IStartable,
                                       public NanamiEngine::Module::LifeCycleCallback::IUpdatable
    {
    public:
        [[nodiscard]] bool TryStartGame();
        [[nodiscard]] bool IsPrompting() const;

    private:
        enum class Preview
        {
            None,
            Offer,
            Receiving,
            Undelivered,
            Received,
            WrongVersion,
        };

        void OnStart () override;
        void OnUpdate() override;

        [[nodiscard]] std::unique_ptr<NanamiEngine::AssetUpdater::IAssetUpdater> CreateAssetUpdater(const NanamiEngine::AssetUpdater::AssetUpdaterPaths& paths) const;
        void SyncScreen();
        void OnStateChanged(NanamiEngine::AssetUpdater::AssetUpdateState state);
        void ShowPromptFor(NanamiEngine::AssetUpdater::AssetUpdateState state);
        void ShowProgress();
        void Confirm();
        void Cancel();
        void Quit() const;
        [[nodiscard]] AssetUpdateParcel Parcel() const;
        void PlaySound(const FIELD(NanamiEngine::Module::Asset::SoundFile)& sound) const;
        void UpdatePreview();
        void PlayPreviewDownload();

        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::SoundFile) stampSound_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::SoundFile) confirmSound_;
        [[serialize(1)]] FIELD(NanamiEngine::Module::Asset::UiSoundBankData) uiSounds_;

        std::shared_ptr<AssetUpdateTagUi> view_;
        std::shared_ptr<NanamiEngine::UiFlow::UiScreen> screen_;
        std::unique_ptr<NanamiEngine::AssetUpdater::AssetUpdateTask> task_;
        NanamiEngine::AssetUpdater::AssetUpdateState shownState_ = NanamiEngine::AssetUpdater::AssetUpdateState::Idle;

        Preview preview_ = Preview::None;
        LibCore::Tween::TweenPlayer<float> previewDownloadTween_;

#pragma region Serialization Function
    public:
        void OnDrawGui() override;

        template<typename Archive>
        void save(Archive& archive, const std::uint32_t version) const
        {
            archive(cereal::base_class<NanamiEngine::Module::Component::ComponentBase>(this));
            archive(CEREAL_NVP(stampSound_));
            archive(CEREAL_NVP(confirmSound_));
            archive(CEREAL_NVP(uiSounds_));
        }

        template<typename Archive>
        void load(Archive& archive, const std::uint32_t version)
        {
            archive(cereal::base_class<NanamiEngine::Module::Component::ComponentBase>(this));
            if (version >= 0) archive(CEREAL_NVP(stampSound_));
            if (version >= 0) archive(CEREAL_NVP(confirmSound_));
            if (version >= 1) archive(CEREAL_NVP(uiSounds_));
        }
#pragma endregion
    };
}

CEREAL_CLASS_VERSION(GamePlay::Ui::AssetUpdatePresenter, 1);
