#include "Animator.h"

#include "IAnimationPoseModifier.h"
#include "Engine/Module/Component/ModelRenderer/ModelRenderer.h"
#include "Engine/Core/Application/ApplicationBase.h"
#include "Engine/Core/Application/Window/Popup/RunningAnimationTree/RunningAnimationTreeWindow.h"
#include "Engine/Module/Serialization/Engine_Module_SerializationRegistration.h"

void NanamiEngine::Module::Component::Animator::OnAwake()
{
    InitAnimationTree();
}

void NanamiEngine::Module::Component::Animator::OnStart()
{
    modelDxLibHandle_ = Entity().lock()->Components().Catch<ModelRenderer>().lock()->modelDxLibHandle_;
}

void NanamiEngine::Module::Component::Animator::OnLateUpdate()
{
    if (!animationTree_)
        return;

    modelDxLibHandle_ = Entity().lock()->Components().Catch<ModelRenderer>().lock()->modelDxLibHandle_;
    animationTree_->OnUpdate(modelDxLibHandle_, timeScale_);

    if (!modelDxLibHandle_.IsValid())
        return;

    for (const auto& weakModifier : Components().Catches<IAnimationPoseModifier>())
    {
        if (const auto modifier = weakModifier.lock())
            modifier->OnModifyPose(modelDxLibHandle_);
    }
}

void NanamiEngine::Module::Component::Animator::InitAnimationTree()
{
    if (animationTreeFile_)
    {
        animationTree_ = animationTreeFile_->OnLoadCopyContent();
    }
    if (animationTree_)
    {
        const auto modelDxLibHandle = Components().Catch<ModelRenderer>().lock()->modelDxLibHandle_;
        animationTree_->InitForAnimator(modelDxLibHandle);
    }
}

std::optional<NanamiEngine::Module::AnimationTree::ClipProgress> NanamiEngine::Module::Component::Animator::GetClipProgress(const std::string& clipName) const
{
    if (!animationTree_)
        return std::nullopt;

    return animationTree_->GetClipProgress(clipName);
}

std::optional<NanamiEngine::Module::AnimationTree::ClipProgress> NanamiEngine::Module::Component::Animator::GetCurrentClipProgress() const
{
    if (!animationTree_)
        return std::nullopt;

    return animationTree_->GetCurrentClipProgress();
}

void NanamiEngine::Module::Component::Animator::OnDrawGui()
{
    LibCore::ImGuiHelper::OnDrawInputField("animationTreeFile_", animationTreeFile_);
    LibCore::ImGuiHelper::OnDrawInputField("timeScale_", timeScale_);

    if (animationTree_ && ImGui::Button("Show Running AnimationTree"))
    {
        for (auto* window : NanamiEngine::Core::Application::ApplicationBase::PopupWindows().Catch<NanamiEngine::Core::PopupWindow::RunningAnimationTreeWindow>())
            window->TryAddTarget(animationTree_);
    }

    if (animationTree_ && ImGui::TreeNode("Parameter"))
    {
        animationTree_->OnDrawGui();
        
        ImGui::TreePop();
        ImGui::Spacing();
    }
}

#pragma region SerializationMacro
ENGINE_REGISTER_COMPONENT(NanamiEngine::Module::Component::Animator);
#pragma endregion
