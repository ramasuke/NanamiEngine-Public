#pragma once
#include "Scripts/Core/Game/Npc/Enemy/Behaviour/Action/Enemy_Behaviour_ActionBase.h"
#include <Engine/Core/Object/Field/Field.h>
#include <Engine/Module/Asset/Scene/SceneFile.h>
#include "Scripts/Editor/Npc/Enemy/Behaviour/Action/Enemy_Behaviour_ActionFactory.h"

namespace GameCore::Npc::Enemy::Behaviour::Action
{
    class ChangeToMainIslandScene final : public ActionBase
    {
        TickStatus DoTick(const TickContext& context) override;

        
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::SceneFile) sceneFile_;
        // NOTE: 前のノードが毎 Tick Success を返すので、遷移の要求は一度だけにする
        bool isRequested_ = false;
        
#pragma region Serialization Function
    public:
        void DoDrawGui() override;
        template<class Archive>
        void save(Archive& archive, const std::uint32_t version) const {
            archive(cereal::base_class<ActionBase>(this));
            archive(CEREAL_NVP(sceneFile_));
        }

        template<class Archive>
        void load(Archive& archive, const std::uint32_t version) {
            archive(cereal::base_class<ActionBase>(this));
            if (version >= 0) archive(CEREAL_NVP(sceneFile_));
        }
#pragma endregion
    };
    
    REGISTER_ENEMY_ACTION_WITH_NAME(ChangeToMainIslandScene, "Scene::ChangeToMainIslandScene")
}
