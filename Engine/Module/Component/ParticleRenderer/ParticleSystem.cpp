#include "ParticleSystem.h"
#include <EffekseerForDXLib.h>
#include "Engine/Core/Application/Time/Time.h"
#include "Engine/Module/GameObject/Transform/Transform.h"
#include "Engine/Module/Serialization/Engine_Module_SerializationRegistration.h"

void NanamiEngine::Module::Component::ParticleSystem::Play()
{
    TryStopPlaying();
    
    if (!IsEnable())
        return;

    firstUpdate_ = true;
    playingEffectHandle_ = Platform::PlayingEffectHandle(PlayEffekseer3DEffect(resourceEffectHandle_.AsPrimitive()));
    TryUpdateRenderPos();
    TryUpdateRenderRot();
    TryUpdateRenderScale();
}

void NanamiEngine::Module::Component::ParticleSystem::Stop()
{
    TryStopPlaying();
}

void NanamiEngine::Module::Component::ParticleSystem::OnUpdate()
{
    if (!IsEnable())
        return;
    
    playingDuring_secs_ += NanamiEngine::Time::DeltaTime();
}

void NanamiEngine::Module::Component::ParticleSystem::InitRenderer()
{
    if (!particleFile_)
        return;

    TryReleaseEffectResource();
    resourceEffectHandle_ = particleFile_->LoadDxLibHandle();
    if (IsEnable() && playMode_ != Particle::PlayMode::Manual)
    {
        playingEffectHandle_ = Platform::PlayingEffectHandle(PlayEffekseer3DEffect(resourceEffectHandle_.AsPrimitive()));
    }
}

void NanamiEngine::Module::Component::ParticleSystem::OnRender()
{
    if (!IsEnable())
        return;

    switch (playMode_)
    {
    case Particle::PlayMode::Loop:
        if (playingDuring_secs_ >= playingDuration_secs_)
        {
            // NOTE: 止めてから再生し直すと、残っていた粒が一斉に消えて途切れて見えるので、前の再生は最後まで流す
            if (fadingEffectHandle_.IsValid())
                StopEffekseer3DEffect(fadingEffectHandle_.AsPrimitive());
            fadingEffectHandle_  = playingEffectHandle_;
            firstUpdate_         = true;
            playingEffectHandle_ = Platform::PlayingEffectHandle(PlayEffekseer3DEffect(resourceEffectHandle_.AsPrimitive()));
            playingDuring_secs_  = 0;
        }
        if (fadingEffectHandle_.IsValid() && IsEffekseer3DEffectPlaying(fadingEffectHandle_.AsPrimitive()) != 0)
            fadingEffectHandle_ = Platform::PlayingEffectHandle::Invalid();
        break;
    case Particle::PlayMode::Destroy:
        if (playingDuring_secs_ >= playingDuration_secs_)
        {
            Entity().lock()->OnDestroy();
        }
        break;
    case Particle::PlayMode::Manual:
        break;
    default:
        throw std::exception("unknown type Play Mode");
    }
    
    TryUpdateRenderPos();
    TryUpdateRenderRot();
    TryUpdateRenderScale();

    firstUpdate_ = false;
}

void NanamiEngine::Module::Component::ParticleSystem::TryUpdateRenderPos()
{
    const auto pos = Transform().GetWorldPos();

    if (firstUpdate_ || pos != prevPos_)
    {
        SetPosPlayingEffekseer3DEffect(playingEffectHandle_.AsPrimitive(), pos.x, pos.y, pos.z);
        if (fadingEffectHandle_.IsValid())
            SetPosPlayingEffekseer3DEffect(fadingEffectHandle_.AsPrimitive(), pos.x, pos.y, pos.z);
        prevPos_ = pos;
    }
}

void NanamiEngine::Module::Component::ParticleSystem::TryUpdateRenderRot()
{
    const auto rot = Transform().GetWorldRot();

    if (firstUpdate_ || rot != prevRot_)
    {
        const auto eulerAngle = glm::eulerAngles(rot);
        SetRotationPlayingEffekseer3DEffect(playingEffectHandle_.AsPrimitive(), eulerAngle.x, eulerAngle.y, eulerAngle.z);
        if (fadingEffectHandle_.IsValid())
            SetRotationPlayingEffekseer3DEffect(fadingEffectHandle_.AsPrimitive(), eulerAngle.x, eulerAngle.y, eulerAngle.z);
        prevRot_ = rot;
    }
}

void NanamiEngine::Module::Component::ParticleSystem::TryUpdateRenderScale()
{
    const auto scale = Transform().GetWorldScale();

    if (firstUpdate_ || scale != prevScale_)
    {
        SetScalePlayingEffekseer3DEffect(playingEffectHandle_.AsPrimitive(), scale.x, scale.y, scale.z);
        if (fadingEffectHandle_.IsValid())
            SetScalePlayingEffekseer3DEffect(fadingEffectHandle_.AsPrimitive(), scale.x, scale.y, scale.z);
        prevScale_ = scale;
    }
}

void NanamiEngine::Module::Component::ParticleSystem::OnDestroy()
{
    TryStopPlaying();
    TryReleaseEffectResource();
}

void NanamiEngine::Module::Component::ParticleSystem::TryStopPlaying()
{
    if (playingEffectHandle_.IsValid())
    {
        // WARNING: DeleteEffekseerEffect はリソースハンドル専用なので、再生ハンドルは StopEffekseer3DEffect で止める
        StopEffekseer3DEffect(playingEffectHandle_.AsPrimitive());
        playingEffectHandle_ = Platform::PlayingEffectHandle::Invalid();
    }
    if (fadingEffectHandle_.IsValid())
    {
        StopEffekseer3DEffect(fadingEffectHandle_.AsPrimitive());
        fadingEffectHandle_ = Platform::PlayingEffectHandle::Invalid();
    }
}

void NanamiEngine::Module::Component::ParticleSystem::TryReleaseEffectResource()
{
    if (resourceEffectHandle_.IsValid())
    {
        // NOTE: ParticleFile::LoadDxLibHandle はインスタンスごとに新しく読み込むので、読み込んだ Component 側で解放する
        DeleteEffekseerEffect(resourceEffectHandle_.AsPrimitive());
        resourceEffectHandle_ = Platform::EffectResourceHandle::Invalid();
    }
}

void NanamiEngine::Module::Component::ParticleSystem::OnDrawGui()
{
    if (ImGui::Button("Change Enable"))
    {
        SetEnable(!IsEnable());
    }
    
    LibCore::ImGuiHelper::OnDrawInputField("particleFile_", particleFile_);
    ImGui::Text("resourceEffectHandle_: %d", resourceEffectHandle_.AsPrimitive());
    ImGui::Text("playingEffectHandle_: %d", playingEffectHandle_.AsPrimitive());
    LibCore::ImGuiHelper::OnDrawInputField("playingDuration_secs_", playingDuration_secs_);
    LibCore::ImGuiHelper::OnDrawInputField("playingDuring_secs_", playingDuring_secs_);
    LibCore::ImGuiHelper::OnDrawEnumField("playMode_", playMode_, Particle::SCENE_TYPES, Particle::ToString);

    if (ImGui::Button("Load EffectResource"))
    {
        TryStopPlaying();
        TryReleaseEffectResource();
        resourceEffectHandle_ = particleFile_->LoadDxLibHandle();
    }
    if (ImGui::Button("Play Effect"))
    {
        Play();
    }
}

#pragma region SerializationMacro
ENGINE_REGISTER_COMPONENT(NanamiEngine::Module::Component::ParticleSystem);
#pragma endregion
