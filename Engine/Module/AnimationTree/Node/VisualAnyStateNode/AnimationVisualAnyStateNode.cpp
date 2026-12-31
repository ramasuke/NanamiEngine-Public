#include "AnimationVisualAnyStateNode.h"
#include "Engine/Module/Serialization/Engine_Module_SerializationRegistration.h"

namespace NanamiEngine::Module::AnimationTree
{
    void AnimationVisualAnyStateNode::InitForGamePlay(Platform::ModelHandle modelHandle)
    {
    }

    void AnimationVisualAnyStateNode::OnUpdateAnimation(Platform::ModelHandle modelHandle, float timeScale)
    {
    }

    void AnimationVisualAnyStateNode::OnExitNode(Platform::ModelHandle modelHandle)
    {
    }

    void AnimationVisualAnyStateNode::OnUpdateBlendRate(float blendRate)
    {
    }
}

#pragma region SerializationMacro
NANAMI_REGISTER_TYPE(NanamiEngine::Module::AnimationTree::AnimationVisualAnyStateNode, NanamiEngine::Module::AnimationTree::IAnimationNode);
#pragma endregion
