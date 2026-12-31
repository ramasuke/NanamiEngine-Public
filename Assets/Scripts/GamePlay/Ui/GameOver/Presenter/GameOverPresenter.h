#pragma once
#include <cstdint>

#include <Engine/Core/Object/Field/Field.h>
#include <Engine/Module/Asset/PrefabGameObject/PrefabGameObjectFile.h>
#include <Engine/Module/Component/ComponentBase.h>
#include <Engine/Module/LifeCycleCallback/Start/IStartable.h>
#include <Engine/Module/LifeCycleCallback/Update/IUpdatable.h>
#include <Packages/UiFlow/UiFlow.h>
#include "Scripts/Core/Game/Scene/Main/Transition/Main_SceneTransitionOptions.h"
#include "Scripts/Core/Game/Scene/Main/Type/MainSceneType.h"
#include "Scripts/GamePlay/Sound/UiSoundBank.h"

namespace GamePlay::Ui
{
    class GameOverScreenUi;
}

namespace GamePlay::Ui
{
    class GameOverPresenter final : public NanamiEngine::Module::Component::ComponentBase,
                                    public NanamiEngine::Module::LifeCycleCallback::IStartable,
                                    public NanamiEngine::Module::LifeCycleCallback::IUpdatable
    {
    private:
        enum class Phase : std::uint8_t
        {
            Watching,
            Presenting,
            LeavingByLoading,
            WaitingSceneChange,
        };

        void OnStart() override;
        void OnUpdate() override;

        void UpdateWatching(float deltaSecs);
        void UpdateInput();
        void BeginGameOver();
        void StartDeathCamera() const;
        void Select(int index);
        void Decide(int index);
        void Retry();
        void ReturnToTitle();
        void RequestSceneChange(GameCore::Scene::Main::SceneType sceneType, GameCore::Scene::Main::SceneTransitionOptions options = {});
        void Abort();

        [[nodiscard]] static bool AreAllPlayersFallen();
        [[nodiscard]] static bool HasAnyPlayer();

        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::PrefabGameObjectFile) deathCameraPrefab_;
        [[serialize(0)]] float fallenConfirmSecs_ = 0.6f;
        [[serialize(0)]] float curtainHoldSecs_ = 0.35f;
        [[serialize(1)]] FIELD(NanamiEngine::Module::Asset::UiSoundBankData) uiSounds_;

        std::shared_ptr<GameOverScreenUi> view_;
        std::shared_ptr<NanamiEngine::UiFlow::UiScreen> screen_;
        Phase phase_ = Phase::Watching;
        float fallenSecs_ = 0.0f;
        int selection_ = 0;

#pragma region Serialization Function
    public:
        void OnDrawGui() override;

        template<class Archive>
        void save(Archive& archive, const std::uint32_t version) const
        {
            archive(cereal::base_class<NanamiEngine::Module::Component::ComponentBase>(this));
            archive(CEREAL_NVP(deathCameraPrefab_));
            archive(CEREAL_NVP(fallenConfirmSecs_));
            archive(CEREAL_NVP(curtainHoldSecs_));
            archive(CEREAL_NVP(uiSounds_));
        }

        template<class Archive>
        void load(Archive& archive, const std::uint32_t version)
        {
            archive(cereal::base_class<NanamiEngine::Module::Component::ComponentBase>(this));
            if (version >= 0) archive(CEREAL_NVP(deathCameraPrefab_));
            if (version >= 0) archive(CEREAL_NVP(fallenConfirmSecs_));
            if (version >= 0) archive(CEREAL_NVP(curtainHoldSecs_));
            if (version >= 1) archive(CEREAL_NVP(uiSounds_));
        }
#pragma endregion
    };
}

CEREAL_CLASS_VERSION(GamePlay::Ui::GameOverPresenter, 1);
