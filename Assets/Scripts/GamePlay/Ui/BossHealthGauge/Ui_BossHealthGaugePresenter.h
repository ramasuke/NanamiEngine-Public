#pragma once
#include <memory>
#include <string>

#include <Engine/Module/Component/ComponentBase.h>
#include "Scripts/GamePlay/Sound/UiSoundBank.h"

namespace GameCore::Npc
{
    class BossEnemyBase;
}

namespace GamePlay::Ui
{
    class BossHealthGauge;
    
    class BossHealthGaugePresenter final : public NanamiEngine::Module::Component::ComponentBase
    {
    public:
        void Initialize(const std::weak_ptr<BossHealthGauge>& view, GameCore::Npc::BossEnemyBase& boss);
        void Show();

    private:
        void DestroyPresentation();

        std::weak_ptr<BossHealthGauge> view_;
        std::string bossName_;

        [[serialize(1)]] FIELD(NanamiEngine::Module::Asset::UiSoundBankData) uiSounds_;

#pragma region Serialization Function
    public:
        void OnDrawGui() override;

        template<class Archive>
        void save(Archive& archive, const std::uint32_t version) const {
            archive(cereal::base_class<ComponentBase>(this));
            archive(CEREAL_NVP(uiSounds_));
        }

        template<class Archive>
        void load(Archive& archive, const std::uint32_t version) {
            archive(cereal::base_class<ComponentBase>(this));
            if (version >= 1) archive(CEREAL_NVP(uiSounds_));
        }
#pragma endregion
    };
}

CEREAL_CLASS_VERSION(GamePlay::Ui::BossHealthGaugePresenter, 1);
