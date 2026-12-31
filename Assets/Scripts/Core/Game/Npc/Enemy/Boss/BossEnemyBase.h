#pragma once
#include <Engine/Module/Asset/PrefabGameObject/PrefabGameObjectFile.h>
#include "Scripts/Core/Game/Npc/Enemy/EnemyBase.h"
#include "Scripts/Core/Game/Npc/Enemy/ShowHealthGaugeProvider/IShowHealthGaugeProvider.h"

namespace GamePlay::Ui
{
    class BossHealthGaugePresenter;
}

namespace GameCore::Npc
{
    class BossEnemyBase : public EnemyBase,
                          public Enemy::IShowHealthGaugeProvider
    {
    public:
        [[nodiscard]] const std::string& BossName() const { return bossName_; }
        [[nodiscard]] Enemy::EnemyStatus& Status() { return NetworkStatus()->Get(); }
        // NOTE: ゲージ UI は外で生成され、生成後にここへ差し込まれる
        void SetHealthGaugePresenter(const std::weak_ptr<GamePlay::Ui::BossHealthGaugePresenter>& presenter);
        void ShowBossHealthGauge() override;

    protected:
        template <class Archive>
        void LoadLegacyBossFields(Archive& archive, const std::uint32_t derivedVersion)
        {
            [[serialize(3)]] FIELD(NanamiEngine::Module::Asset::PrefabGameObjectFile) bossHealthGaugePrefab_;
            if (derivedVersion >= 3) archive(CEREAL_NVP(bossHealthGaugePrefab_));
            if (derivedVersion >= 2) archive(CEREAL_NVP(bossName_));
        }

    private:
        std::string bossName_;
        std::weak_ptr<GamePlay::Ui::BossHealthGaugePresenter> bossHealthGaugePresenter_;

#pragma region Serialization Function
    public:
        void BasedOnDrawgui() override;

        template <class Archive>
        void save(Archive& archive, const std::uint32_t version) const
        {
            archive(cereal::base_class<EnemyBase>(this));
            archive(CEREAL_NVP(bossName_));
        }

        template <class Archive>
        void load(Archive& archive, const std::uint32_t version)
        {
            archive(cereal::base_class<EnemyBase>(this));
            // NOTE: 旧版のゲージのプレハブ。今は使わないので読み捨てる
            [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::PrefabGameObjectFile) bossHealthGaugePrefab_;
            if (version == 0) archive(CEREAL_NVP(bossHealthGaugePrefab_));
            archive(CEREAL_NVP(bossName_));
        }
#pragma endregion
    };
}
#pragma region SerializationMacro
CEREAL_CLASS_VERSION(GameCore::Npc::BossEnemyBase, 1);
#pragma endregion
