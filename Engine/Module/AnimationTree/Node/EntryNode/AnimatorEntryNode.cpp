#include "AnimatorEntryNode.h"
#include "Engine/Module/Serialization/Engine_Module_SerializationRegistration.h"

void NanamiEngine::Module::AnimationTree::AnimatorEntryNode::InitForGamePlay(Platform::ModelHandle modelHandle)
{
}

void NanamiEngine::Module::AnimationTree::AnimatorEntryNode::OnUpdateBlendRate(float blendRate)
{
}

void NanamiEngine::Module::AnimationTree::AnimatorEntryNode::OnUpdateAnimation(Platform::ModelHandle modelHandle, float timeScale)
{
    onUpdate_.OnNext(UpdateCallbackContext(999, 0, timeScale));
}

void NanamiEngine::Module::AnimationTree::AnimatorEntryNode::OnExitNode(Platform::ModelHandle modelHandle)
{
}

#pragma region SerializationMacro
NANAMI_REGISTER_TYPE(NanamiEngine::Module::AnimationTree::AnimatorEntryNode, NanamiEngine::Module::AnimationTree::IAnimationNode);
#pragma endregion
