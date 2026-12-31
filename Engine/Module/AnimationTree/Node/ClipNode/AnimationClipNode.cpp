#include "AnimationClipNode.h"

#include <algorithm>

#include <DxLib.h>
#include "Engine/Core/Application/Time/Time.h"
#include "Engine/Core/Application/Window/Popup/Inspector/InspectorWindow.h"
#include "Engine/Module/Serialization/Engine_Module_SerializationRegistration.h"

NanamiEngine::Module::AnimationTree::AnimationClipNode::AnimationClipNode(const glm::vec2 position)
    : position_(position)
{

}

NanamiEngine::Module::AnimationTree::AnimationClipNode::~AnimationClipNode()
{
    ReleaseAnimationModel();
}

void NanamiEngine::Module::AnimationTree::AnimationClipNode::ReleaseAnimationModel()
{
    if (!dxlibAnimationIndex_.IsValid())
        return;

    // NOTE: InitForGamePlay で得たハンドルはノードごとの複製なので、ノードが自分で消す
    MV1DeleteModel(dxlibAnimationIndex_.AsPrimitive());
    dxlibAnimationIndex_ = Platform::ModelHandle::Invalid();
}

void NanamiEngine::Module::AnimationTree::AnimationClipNode::InitForGamePlay(const Platform::ModelHandle modelHandle)
{
    ReleaseAnimationModel();

    animationFile_.Init();
    if (animationFile_)
    {
        dxlibAnimationIndex_ = animationFile_->LoadDxLibHandle();
        duration_secs_ = MV1GetAnimTotalTime(dxlibAnimationIndex_.AsPrimitive(), modelAnimationIndex_);
        printf("アニメーションの再生時間: %.2f 秒\n", duration_secs_);
    }
    else
    {
        printf("Animationが設定されていません");
    }
}

float NanamiEngine::Module::AnimationTree::AnimationClipNode::ClipEndTime() const
{
    if (clipEndTime_ <= 0.0f || clipEndTime_ > duration_secs_)
        return duration_secs_;
    return clipEndTime_;
}

void NanamiEngine::Module::AnimationTree::AnimationClipNode::OnUpdateAnimation(const Platform::ModelHandle modelHandle, const float timeScale)
{
    const float clipEndTime = ClipEndTime();

    // NOTE: OnExitNode で 0 に戻っているノード進入直後は、再生区間の開始位置から始める
    if (during_secs_ < clipStartTime_)
        during_secs_ = clipStartTime_;

    during_secs_ += NanamiEngine::Time::DeltaTime() * speed_ * timeScale;

    if (!isLoop_ && during_secs_ > clipEndTime)
        during_secs_ = clipEndTime;

    if (attachedAnimationIndex_ != -1)
    {
        MV1DetachAnim(modelHandle.AsPrimitive(), attachedAnimationIndex_);
    }
    attachedAnimationIndex_ = MV1AttachAnim(modelHandle.AsPrimitive(), modelAnimationIndex_, dxlibAnimationIndex_.AsPrimitive(), nameCheck_ ? TRUE : FALSE);

    MV1SetAttachAnimTime(modelHandle.AsPrimitive(), attachedAnimationIndex_, during_secs_);
    MV1SetAttachAnimBlendRate(modelHandle.AsPrimitive(), attachedAnimationIndex_, blendRate_);
    onUpdate_.OnNext(UpdateCallbackContext(during_secs_, NanamiEngine::Time::DeltaTime() * speed_ * timeScale, timeScale));
    if (isLoop_ && during_secs_ >= clipEndTime)
    {
        during_secs_ = clipStartTime_;
    }
}

void NanamiEngine::Module::AnimationTree::AnimationClipNode::OnExitNode(const Platform::ModelHandle modelHandle)
{
    MV1DetachAnim(modelHandle.AsPrimitive(), attachedAnimationIndex_);
    during_secs_ = 0;
    attachedAnimationIndex_ = -1;
}

void NanamiEngine::Module::AnimationTree::AnimationClipNode::OnUpdateBlendRate(const float blendRate)
{
    blendRate_ = blendRate;
}

NanamiEngine::Module::AnimationTree::ClipProgress NanamiEngine::Module::AnimationTree::AnimationClipNode::GetClipProgress() const
{
    const float clipEndTime = ClipEndTime();
    const float clipLength  = clipEndTime - clipStartTime_;

    ClipProgress progress;
    progress.duringSecs    = during_secs_;
    progress.durationSecs   = clipEndTime;
    progress.normalizedTime = (clipLength > 0.0f)
                                  ? std::clamp((during_secs_ - clipStartTime_) / clipLength, 0.0f, 1.0f)
                                  : 0.0f;
    return progress;
}

std::string NanamiEngine::Module::AnimationTree::AnimationClipNode::GraphNodeDetail() const
{
    char detail[64];
    snprintf(detail, sizeof(detail), "x%.2f  %s", speed_, isLoop_ ? "Loop" : "Once");
    return detail;
}

NanamiEngine::R4::Observable<NanamiEngine::Module::AnimationTree::IAnimationNode::UpdateCallbackContext> NanamiEngine::Module::AnimationTree::AnimationClipNode::OnUpdated()
{
    return onUpdate_.AsObservable();
}

void NanamiEngine::Module::AnimationTree::AnimationClipNode::OnDrawGui()
{
    LibCore::ImGuiHelper::OnDrawInputField("animationFile_", animationFile_);
    LibCore::ImGuiHelper::OnDrawInputField("name_"         , name_         );
    LibCore::ImGuiHelper::OnDrawInputField("guid_"         , guid_         );
    LibCore::ImGuiHelper::OnDrawInputField("speed_"        , speed_        );
    LibCore::ImGuiHelper::OnDrawInputField("blendAnimationOffset_secs_", blendAnimationOffset_secs_);
    ImGui::Text("clipTotalTime: %.2f", duration_secs_);
    LibCore::ImGuiHelper::OnDrawInputField("clipStartTime_", clipStartTime_);
    LibCore::ImGuiHelper::OnDrawInputField("clipEndTime_"  , clipEndTime_  );
    LibCore::ImGuiHelper::OnDrawInputField("isLoop_"       , isLoop_       );
    LibCore::ImGuiHelper::OnDrawInputField("nameCheck_"    , nameCheck_    );
    if (ImGui::TreeNode("modelAnimationIndex_"))
    {
        LibCore::ImGuiHelper::OnDrawInputField("modelAnimationIndex_", modelAnimationIndex_);
        ImGui::TreePop();
        ImGui::Spacing();
    }
}

#pragma region SerializationMacro
NANAMI_REGISTER_TYPE(NanamiEngine::Module::AnimationTree::AnimationClipNode, NanamiEngine::Module::AnimationTree::IAnimationNode);
#pragma endregion
