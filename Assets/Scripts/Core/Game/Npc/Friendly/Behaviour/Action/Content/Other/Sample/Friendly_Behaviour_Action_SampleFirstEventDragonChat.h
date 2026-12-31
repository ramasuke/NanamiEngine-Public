#pragma once
#include "Scripts/Core/Game/Npc/Friendly/Behaviour/Action/Friendly_Behaviour_ActionBase.h"
#include <Engine/Core/Object/Field/Field.h>
#include <Engine/Module/Asset/PrefabGameObject/PrefabGameObjectFile.h>
#include "Data/Enemy/Factory/EnemyFactory.h"
#include "Scripts/Core/Game/Npc/Enemy/Type/EnemyKind.h"
#include "Scripts/Editor/Npc/Friendly/Behaviour/Action/Friendly_Behaviour_ActionFactory.h"
#include <Engine/LibCore/cereal/glm/GlmHelper.h>

namespace GameCore::Npc::Friendly::Behaviour::Action
{
    class SampleFirstEventDragonChat final : public ActionBase
    {
        TickStatus DoTick(const TickContext& context) override;
        void AppearFirstEventDragon(const TickContext& context);
        
        FIELD(NanamiEngine::Module::Asset::EnemyFactory)         enemyFactory_;
        Enemy::EnemyKind                   enemyKind_ = Enemy::EnemyKind::NormalBoss;

#pragma region Serialization Function
    public:
        void DoDrawGui() override;
        template<class Archive>
        void save(Archive& archive, const std::uint32_t version) const {
            archive(cereal::base_class<ActionBase>(this));
            archive(CEREAL_NVP(enemyFactory_));
            archive(CEREAL_NVP(enemyKind_));
        }

        template<class Archive>
        void load(Archive& archive, const std::uint32_t version) {
            archive(cereal::base_class<ActionBase>(this));
            // NOTE: 旧版のドラゴンのプレハブ。今は enemyFactory_ が持つので読み捨てる
            [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::PrefabGameObjectFile) firstEventDragonPrefab_;
            if (version == 0) archive(CEREAL_NVP(firstEventDragonPrefab_));
            // NOTE: 旧版の出現位置。今はシーンコンテキストのマーカーを使うので読み捨てる
            [[serialize(0)]] glm::vec3 appearFirstEventDragonPosition_;
            if (version <= 1) archive(CEREAL_NVP(appearFirstEventDragonPosition_));
            if (version >= 1) archive(CEREAL_NVP(enemyFactory_));
            if (version >= 1) archive(CEREAL_NVP(enemyKind_));
        }
#pragma endregion
    };
    REGISTER_FRIENDLY_ACTION_WITH_NAME(SampleFirstEventDragonChat, "Other::SummonFirstEventDragon")
}

CEREAL_CLASS_VERSION(GameCore::Npc::Friendly::Behaviour::Action::SampleFirstEventDragonChat, 2)
