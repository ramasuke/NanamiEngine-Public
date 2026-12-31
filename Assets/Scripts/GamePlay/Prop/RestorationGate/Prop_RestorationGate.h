#pragma once
#include <memory>

#include <Engine/Core/Object/Field/Field.h>
#include <Engine/Module/Asset/PrefabGameObject/PrefabGameObjectFile.h>
#include <Engine/Module/Component/ComponentBase.h>
#include <Engine/Module/GameObject/Interface/IGameObject.h>
#include <Engine/Module/LifeCycleCallback/Start/IStartable.h>
#include <Packages/Cinemachine/VirtualCamera/CineMachineVirtualCamera.h>
#include "Scripts/Core/Game/Story/Story_Facility.h"

namespace GamePlay::Prop
{
    // NOTE: facility_ が直っているかどうかで、壊れた見た目と直った見た目の GameObject を切り替える
    // NOTE: 隠すだけだとコライダーが残るため、restoredPrefab_ は建った時だけ子に生成する
    class RestorationGate final : public NanamiEngine::Module::Component::ComponentBase,
                                  public NanamiEngine::Module::LifeCycleCallback::IStartable
    {
    public:
        // NOTE: シーンにある facility の門。無ければ nullptr
        [[nodiscard]] static std::shared_ptr<RestorationGate> Find(GameCore::Story::Facility facility);

        void BeginPreview();
        void EndPreview();

    private:
        void OnStart() override;
        void Apply();

        // NOTE: シーンツールから設定できるよう Story::Facility を int で持つ
        [[serialize(0)]] int facility_ = 0;
        [[serialize(0)]] FIELD(NanamiEngine::Module::GameObject::IGameObject) brokenObject_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::GameObject::IGameObject) restoredObject_;
        [[serialize(1)]] FIELD(NanamiEngine::CineMachine::CineMachineVirtualCamera) previewCamera_;
        [[serialize(1)]] int previewPriority_ = 100;
        [[serialize(2)]] FIELD(NanamiEngine::Module::Asset::PrefabGameObjectFile) restoredPrefab_;

        bool isPreviewing_ = false;
        std::weak_ptr<NanamiEngine::Module::GameObject::IGameObject> spawnedRestored_;

#pragma region Serialization Function
    public:
        void OnDrawGui() override;

        template<class Archive>
        void save(Archive& archive, const std::uint32_t version) const
        {
            archive(cereal::base_class<ComponentBase>(this));
            archive(CEREAL_NVP(facility_));
            archive(CEREAL_NVP(brokenObject_));
            archive(CEREAL_NVP(restoredObject_));
            archive(CEREAL_NVP(previewCamera_));
            archive(CEREAL_NVP(previewPriority_));
            archive(CEREAL_NVP(restoredPrefab_));
        }

        template<class Archive>
        void load(Archive& archive, const std::uint32_t version)
        {
            archive(cereal::base_class<ComponentBase>(this));
            if (version >= 0) archive(CEREAL_NVP(facility_));
            if (version >= 0) archive(CEREAL_NVP(brokenObject_));
            if (version >= 0) archive(CEREAL_NVP(restoredObject_));
            if (version >= 1) archive(CEREAL_NVP(previewCamera_));
            if (version >= 1) archive(CEREAL_NVP(previewPriority_));
            if (version >= 2) archive(CEREAL_NVP(restoredPrefab_));
        }
#pragma endregion
    };
}

CEREAL_CLASS_VERSION(GamePlay::Prop::RestorationGate, 2);
