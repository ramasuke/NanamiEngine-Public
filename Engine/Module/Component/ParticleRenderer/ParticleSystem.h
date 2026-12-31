#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include <glm/fwd.hpp>
#include "Engine/Module/Component/ComponentBase.h"
#include "Engine/Core/Object/Field/Field.h"
#include "Engine/Module/Asset/Particle/ParticleFile.h"
#include <glm/detail/type_quat.hpp>
#include "Engine/Module/Component/ParticleRenderer/PlayMode/ParticleSystem_PlayMode.h"
#include "Engine/Core/Platform/Handle/DxHandle.h"

namespace NanamiEngine::Module::Component
{
    class NANAMI_API ParticleSystem final : public ComponentBase,
                                 public LifeCycleCallback::IUpdatable,
                                 public LifeCycleCallback::IInitRenderable,
                                 public LifeCycleCallback::IRenderable
    {
    public:
        void Play();
        void Stop();
        
    private:
        void OnUpdate    () override;
        void InitRenderer() override;
        void OnRender    () override;
        void TryUpdateRenderPos  ();
        void TryUpdateRenderRot  ();
        void TryUpdateRenderScale();
        void OnDestroy        () override;
        void TryStopPlaying();
        void TryReleaseEffectResource();

        FIELD(Asset::ParticleFile) particleFile_;
        Platform::EffectResourceHandle   resourceEffectHandle_ = Platform::EffectResourceHandle::Invalid();
        Platform::PlayingEffectHandle   playingEffectHandle_  = Platform::PlayingEffectHandle::Invalid();
        // NOTE: Loopで再生し直す前の再生。止めずに最後まで流し、新しい再生と重ねてつなぎ目を消す
        Platform::PlayingEffectHandle   fadingEffectHandle_   = Platform::PlayingEffectHandle::Invalid();
        float playingDuration_secs_ = 0.0f;
        float playingDuring_secs_   = 0.0f;

        Particle::PlayMode playMode_ = Particle::PlayMode::Loop;
        glm::vec3 prevPos_{};
        glm::quat prevRot_{};
        glm::vec3 prevScale_{};
        bool firstUpdate_ = true;
        
#pragma region Serialization Function
    public:
        void OnDrawGui() override;
        
        template<class Archive>
        void save(Archive& archive, const std::uint32_t version) const {
            archive(cereal::base_class<ComponentBase>(this));
            archive(cereal::base_class<LifeCycleCallback::IInitRenderable>(this));
            archive(cereal::base_class<LifeCycleCallback::IRenderable>(this));
            archive(CEREAL_NVP(particleFile_));
            archive(CEREAL_NVP(playingDuration_secs_));
            bool isRoop_ = true;
            if (version == 0) archive(CEREAL_NVP(isRoop_));
            if (version >= 1) archive(CEREAL_NVP(playMode_));
        }
        template<class Archive>
        void load(Archive& archive, const std::uint32_t version) {
            archive(cereal::base_class<ComponentBase>(this));
            archive(cereal::base_class<LifeCycleCallback::IInitRenderable>(this));
            archive(cereal::base_class<LifeCycleCallback::IRenderable>(this));
            archive(CEREAL_NVP(particleFile_));
            archive(CEREAL_NVP(playingDuration_secs_));
            bool isRoop_ = true;
            if (version == 0) archive(CEREAL_NVP(isRoop_));
            if (version >= 1) archive(CEREAL_NVP(playMode_));
        }
#pragma endregion
    };
}

CEREAL_CLASS_VERSION(NanamiEngine::Module::Component::ParticleSystem, 1);
