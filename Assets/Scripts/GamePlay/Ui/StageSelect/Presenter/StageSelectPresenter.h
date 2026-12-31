#pragma once
#include <string>
#include <vector>

#include <Engine/Module/Component/ComponentBase.h>
#include <Engine/Module/LifeCycleCallback/Start/IStartable.h>
#include <Engine/Module/LifeCycleCallback/Update/IUpdatable.h>
#include <Packages/UiFlow/UiFlow.h>
#include "Scripts/GamePlay/Ui/StageSelect/Model/StageSelectModel.h"
#include "Scripts/GamePlay/Network/Relay/RelayRoom.h"
#include "Scripts/GamePlay/Sound/UiSoundBank.h"

namespace GamePlay::Ui
{
    class StageSelectUi;
    class StageSelectRoomUi;
}

namespace GamePlay::Ui
{
    class StageSelectPresenter final : public NanamiEngine::Module::Component::ComponentBase,
                                       public NanamiEngine::Module::LifeCycleCallback::IStartable,
                                       public NanamiEngine::Module::LifeCycleCallback::IUpdatable
    {
    private:
        void OnStart() override;
        void OnUpdate() override;
        void TryEnterWorld();
        void Close();

        void CycleMode(int delta);
        void MoveStage(int delta);
        void UpdateRoomInput();
        void ApplyInputMap() const;
        void SetDigit(int digit);
        void MoveCursor(int delta);
        void Erase();
        void ApplyRoomToView() const;
        [[nodiscard]] int CodeLength() const;
        [[nodiscard]] bool IsRoomReady() const;
        [[nodiscard]] bool IsSelectedStageLocked() const;

        std::shared_ptr<StageSelectUi> view_;
        std::unique_ptr<StageSelectModel> model_;
        std::shared_ptr<NanamiEngine::UiFlow::UiScreen> screen_;

        Network::RelayRoom::Mode roomMode_ = Network::RelayRoom::Mode::Public;
        std::string roomCode_;
        int cursor_ = 0;
        // NOTE: StageData::HidesWhenLocked で解放前に隠す行。行の並びは view と揃えたまま、カーソルで飛ばす
        std::vector<bool> isHidden_;

        [[serialize(1)]] int stickThreshold_ = 12000;
        [[serialize(2)]] FIELD(NanamiEngine::Module::Asset::UiSoundBankData) uiSounds_;

#pragma region Serialization Function
    public:
        void OnDrawGui() override
        {
            LibCore::ImGuiHelper::OnDrawInputField("stickThreshold_", stickThreshold_);
            LibCore::ImGuiHelper::OnDrawInputField("uiSounds_", uiSounds_);
        }

        template<typename Archive>
        void save(Archive& archive, const std::uint32_t version) const
        {
            archive(cereal::base_class<NanamiEngine::Module::Component::ComponentBase>(this));
            archive(CEREAL_NVP(stickThreshold_));
            archive(CEREAL_NVP(uiSounds_));
        }

        template<typename Archive>
        void load(Archive& archive, const std::uint32_t version)
        {
            archive(cereal::base_class<NanamiEngine::Module::Component::ComponentBase>(this));
            if (version >= 1) archive(CEREAL_NVP(stickThreshold_));
            if (version >= 2) archive(CEREAL_NVP(uiSounds_));
        }
#pragma endregion
    };
}

CEREAL_CLASS_VERSION(GamePlay::Ui::StageSelectPresenter, 2);
