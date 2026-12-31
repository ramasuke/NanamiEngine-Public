#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include <optional>

#include "Engine/Module/Component/ComponentBase.h"
#include "Engine/Core/Object/Field/Field.h"
#include "Engine/Module/AnimationTree/Node/IAnimationNode.h"
#include "Engine/Module/Asset/AnimationTree/AnimationTreeFile.h"
#include "Engine/Core/Platform/Handle/DxHandle.h"

namespace NanamiEngine::Module::Component
{
    class NANAMI_API Animator final : public ComponentBase,
                           public LifeCycleCallback::IAwakable,
                           public LifeCycleCallback::IUpdatable,
                           public LifeCycleCallback::IStartable,
                           public LifeCycleCallback::ILateUpdatable
    {
    public:
        void OnAwake () override;
        void OnStart () override;
        void OnUpdate() override {}
        void OnLateUpdate() override;
        template<typename T>
        AnimationTree::AnimationParameter<T>& Param(std::string paramName);
        [[nodiscard]] Platform::ModelHandle AnimationModelHandle() const { return modelDxLibHandle_; }
        [[nodiscard]] AnimationTree::AnimationTree* GetAnimationTree() const { return animationTree_.get(); }

        // NOTE: 指定名クリップの再生進捗
        [[nodiscard]] std::optional<AnimationTree::ClipProgress> GetClipProgress(const std::string& clipName) const;
        // NOTE: 現在再生中クリップの再生進捗
        [[nodiscard]] std::optional<AnimationTree::ClipProgress> GetCurrentClipProgress() const;

        [[nodiscard]] float GetTimeScale() const { return timeScale_; }
        void SetTimeScale(float timeScale) { timeScale_ = timeScale; }

    private:
        void InitAnimationTree();

        [[serialize(0)]] FIELD(Asset::AnimationTreeFile) animationTreeFile_;
        [[serialize(3)]] float timeScale_ = 1.0f;
        std::shared_ptr<AnimationTree::AnimationTree> animationTree_ = nullptr;
        Platform::ModelHandle modelDxLibHandle_ = Platform::ModelHandle::Invalid();
        
#pragma region Serialization Function
    public:
        void OnDrawGui() override;

        template<class Archive>
        void save(Archive& archive, const std::uint32_t version) const {
            archive(cereal::base_class<ComponentBase>(this));
            archive(cereal::base_class<LifeCycleCallback::IAwakable>(this));
            archive(CEREAL_NVP(animationTreeFile_));
            archive(CEREAL_NVP(timeScale_));
        }
    
        template<class Archive>
        void load(Archive& archive, const std::uint32_t version) {
            archive(cereal::base_class<ComponentBase>(this));
            archive(cereal::base_class<LifeCycleCallback::IAwakable>(this));
            if (version >= 0) archive(CEREAL_NVP(animationTreeFile_));
            if (version >= 2 && version < 5)
            {
                // NOTE: 今は BoneSync になった旧版の animationSyncs_。保存済みは全て 0 件なので件数だけ読み捨てる
                std::size_t animationSyncCount = 0;
                archive(cereal::make_nvp("animationSyncCount", animationSyncCount));
            }
            if (version >= 4) archive(CEREAL_NVP(timeScale_));
        }
#pragma endregion
};

    template <typename T>
    AnimationTree::AnimationParameter<T>& Animator::Param(const std::string paramName)
    {
        if (!animationTree_)
            InitAnimationTree();
        
        return *animationTree_->Param().Catch<T>(paramName);
    }
}
CEREAL_CLASS_VERSION(NanamiEngine::Module::Component::Animator, 5);
