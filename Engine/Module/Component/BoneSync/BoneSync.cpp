#include "BoneSync.h"

#include <cmath>

#include "Engine/Module/Component/ModelRenderer/ModelRenderer.h"
#include "Engine/Module/GameObject/Transform/Transform.h"
#include "Engine/LibCore/DxLib/ShiftJis.h"
#include "Engine/LibCore/DxLib/DxMath.h"
#include "Engine/Module/Serialization/Engine_Module_SerializationRegistration.h"

namespace
{
    // NOTE: NaN のボーン行列が来ることがあるので、Transform に流す前に弾くか判定
    bool BoneSyncIsFinite(const glm::mat4& matrix)
    {
        for (int column = 0; column < 4; ++column)
        {
            for (int row = 0; row < 4; ++row)
            {
                if (!std::isfinite(matrix[column][row]))
                    return false;
            }
        }
        return true;
    }
}

void NanamiEngine::Module::Component::BoneSync::OnPreFixedUpdate()
{
    SyncBones();
}

void NanamiEngine::Module::Component::BoneSync::OnLateUpdate()
{
    SyncBones();
}

void NanamiEngine::Module::Component::BoneSync::SyncBones()
{
    if (!IsEnable())
        return;

    for (const auto& sync : syncs_)
    {
        const auto bonePose = GetBoneWorldPose(FindBoneIndex(sync->BoneName()));
        if (bonePose)
            sync->ApplyBonePose(*bonePose);
    }
}

NanamiEngine::Platform::ModelHandle NanamiEngine::Module::Component::BoneSync::CurrentModelHandle() const
{
    const auto modelRenderer = Components().Catch<ModelRenderer>().lock();
    if (!modelRenderer)
        return Platform::ModelHandle::Invalid();

    const Platform::ModelHandle modelHandle = modelRenderer->modelDxLibHandle_;
    if (!modelHandle.IsValid() || CheckHandleASyncLoad(modelHandle.AsPrimitive()) != FALSE)
        return Platform::ModelHandle::Invalid();

    return modelHandle;
}

int NanamiEngine::Module::Component::BoneSync::FindBoneIndex(const std::string& boneName) const
{
    const Platform::ModelHandle modelHandle = CurrentModelHandle();
    if (!modelHandle.IsValid() || boneName.empty())
        return -1;

    if (boneIndexCacheModelHandle_ != modelHandle)
    {
        boneIndexCache_.clear();
        boneIndexCacheModelHandle_ = modelHandle;
    }

    if (const auto it = boneIndexCache_.find(boneName); it != boneIndexCache_.end())
        return it->second;

    const int boneIndex = MV1SearchFrame(modelHandle.AsPrimitive(), LibCore::Dxlib::Utf8ToShiftJis(boneName).c_str());
    boneIndexCache_.emplace(boneName, boneIndex);
    return boneIndex;
}

std::vector<std::string> NanamiEngine::Module::Component::BoneSync::GetBoneNames() const
{
    const Platform::ModelHandle modelHandle = CurrentModelHandle();
    if (!modelHandle.IsValid())
        return {};

    const int boneCount = MV1GetFrameNum(modelHandle.AsPrimitive());
    std::vector<std::string> boneNames;
    boneNames.reserve(boneCount > 0 ? boneCount : 0);
    for (int boneIndex = 0; boneIndex < boneCount; ++boneIndex)
    {
        const char* name = MV1GetFrameName(modelHandle.AsPrimitive(), boneIndex);
        boneNames.push_back(name ? LibCore::Dxlib::ShiftJisToUtf8(name) : std::string());
    }
    return boneNames;
}

std::optional<glm::mat4> NanamiEngine::Module::Component::BoneSync::GetBoneWorldMatrix(const int boneIndex) const
{
    const Platform::ModelHandle modelHandle = CurrentModelHandle();
    if (!modelHandle.IsValid() || boneIndex < 0 || boneIndex >= MV1GetFrameNum(modelHandle.AsPrimitive()))
        return std::nullopt;
    
    const glm::mat4 renderMatrix     = LibCore::Dxlib::FromDxMatrix(MV1GetMatrix(modelHandle.AsPrimitive()));
    const glm::mat4 boneRenderMatrix = LibCore::Dxlib::FromDxMatrix(MV1GetFrameLocalWorldMatrix(modelHandle.AsPrimitive(), boneIndex));
    const glm::mat4 boneWorldMatrix  = Transform().GetWorldMatrix() * glm::inverse(renderMatrix) * boneRenderMatrix;
    if (!BoneSyncIsFinite(boneWorldMatrix))
        return std::nullopt;

    return boneWorldMatrix;
}

std::optional<NanamiEngine::Module::Bone::BonePose> NanamiEngine::Module::Component::BoneSync::GetBoneWorldPose(const int boneIndex) const
{
    const auto boneMatrix = GetBoneWorldMatrix(boneIndex);
    if (!boneMatrix)
        return std::nullopt;

    return NanamiEngine::Module::Bone::BonePose::FromMatrix(*boneMatrix);
}

void NanamiEngine::Module::Component::BoneSync::OnDrawGui()
{
    if (!ImGui::TreeNode("syncs_"))
        return;

    const auto boneNames = GetBoneNames();
    int deleteIndex = -1;
    for (int syncIndex = 0; syncIndex < static_cast<int>(syncs_.size()); ++syncIndex)
    {
        const auto& sync = syncs_[syncIndex];
        ImGui::PushID(syncIndex);
        if (ImGui::Button("Delete"))
            deleteIndex = syncIndex;
        ImGui::SameLine();
        if (ImGui::TreeNode(("Element " + std::to_string(syncIndex)).c_str()))
        {
            if (boneNames.empty())
                ImGui::TextUnformatted("bone: (model not loaded)");
            else if (const int boneIndex = FindBoneIndex(sync->BoneName()); boneIndex >= 0)
                ImGui::Text("bone: %d", boneIndex);
            else
                ImGui::TextUnformatted("bone: not found");

            sync->OnDrawGui(boneNames);
            ImGui::TreePop();
        }
        ImGui::PopID();
    }

    if (deleteIndex >= 0)
        syncs_.erase(syncs_.begin() + deleteIndex);

    if (ImGui::TreeNode("Add Syncs"))
    {
        if (ImGui::Button("Transform"))
            syncs_.push_back(std::make_unique<NanamiEngine::Module::Bone::TransformSync>());

        ImGui::TreePop();
    }

    ImGui::TreePop();
    ImGui::Spacing();
}

#pragma region SerializationMacro
ENGINE_REGISTER_COMPONENT(NanamiEngine::Module::Component::BoneSync);
#pragma endregion
