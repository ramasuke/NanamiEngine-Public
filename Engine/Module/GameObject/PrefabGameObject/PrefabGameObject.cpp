#include "PrefabGameObject.h"

#include <string_view>

#include "Engine/Module/GameObject/Helper/TreeDropZone/TreeDropZone.h"
#include "Engine/Core/Object/Field/GuidRemap/GuidRemap.h"
#include "Engine/LibCore/cereal/PrefabExtractArchive/PrefabExtractArchive.h"
#include "Engine/Core/Application/Editor/EditorApplication.h"
#include "Engine/Core/Application/Window/Main/Game/GameWindow.h"
#include "Engine/Core/Application/Window/Popup/Group/PopupWindowGroup.h"
#include "Engine/Core/Application/Window/Popup/Inspector/InspectorWindow.h"
#include "Engine/Module/Scene/GameObject/CopiedPrefabGameObject/CopiedPrefabGameObject.h"
#include "Engine/Module/Serialization/Engine_Module_Serialization.h"
#include "Engine/Core/Physics/Physics.h"
#include "Engine/Module/Physics/BodyAssembler/Engine_Physics_BodyAssembler.h"
#include <cereal/archives/portable_binary.hpp>
#include "Engine/Module/Serialization/Engine_Module_SerializationRegistration.h"

NanamiEngine::Module::GameObject::PrefabGameObject::PrefabGameObject(const std::string& filePath)
{
    filePath_ = filePath;
    // NOTE: 未作成のファイルは空の Prefab、破損していれば DeserializeException
    NanamiEngine::Module::Serialization::LoadJsonFileIfExists(filePath_, [this](cereal::JSONInputArchive& archive)
    {
        archive(CEREAL_NVP(isActive_    ));
        archive(CEREAL_NVP(name_        ));
        archive(CEREAL_NVP(guid_        ));
        archive(CEREAL_NVP(components_  ));
        archive(CEREAL_NVP(transform_   ));
        // NOTE: .prefab のルートにはクラスバージョンが無いので、mark_ 追加前のファイルはキーの有無で判別する
        if (const char* nextName = archive.getNodeName(); nextName != nullptr && std::string_view(nextName) == "mark_")
        {
            archive(CEREAL_NVP(mark_));
        }

        size_t copiedObjectGuidListCount = 0;
        archive(copiedObjectGuidListCount);
        copiedObjectGuidList_.resize(copiedObjectGuidListCount);
        for (size_t i = 0; i < copiedObjectGuidListCount; ++i)
        {
            archive(copiedObjectGuidList_[i]);
        }
    });
}

void NanamiEngine::Module::GameObject::PrefabGameObject::InitGameObject(const std::weak_ptr<IGameObject>& parent, const std::shared_ptr<IGameObject>& ownPtr)
{
    ownPtr_ = ownPtr;
    transform_.InitTransform({}, ownPtr);
    Components().InitComponentGroup(ownPtr);
}

void NanamiEngine::Module::GameObject::PrefabGameObject::InitForCopied(const std::shared_ptr<IGameObject>& ownPtr, bool isActive,
    std::string name, const GameObjectMark mark, ComponentGroup components, NanamiEngine::Module::GameObject::Transform transform)
{
    ownPtr_     = ownPtr;
    isActive_   = isActive;
    name_       = std::move(name);
    mark_       = mark;
    components_ = std::move(components);
    components_ .ResetGuid();
    transform_  = std::move(transform);
    transform_  .InitForCopied();
    guid_       = Guid();
}

void NanamiEngine::Module::GameObject::PrefabGameObject::InvokeInitAwakeCallbacks()
{
    // NOTE: ライフサイクルに積まれた分を取り出してから呼び、同じコールバックが二重に呼ばれないようにする
    auto& windowLifeCycle = NanamiEngine::Core::Application::ApplicationBase::GameWindow()->LifeCycle();
    for (auto& initRender : Components().Catches<NanamiEngine::Module::LifeCycleCallback::IInitRenderable>())
    {
        windowLifeCycle.InitRenderableAddedContentPop();
        initRender.lock()->InitRenderer();
    }
    for (auto& awakable : Components().Catches<NanamiEngine::Module::LifeCycleCallback::IAwakable>())
    {
        windowLifeCycle.AwakableAddedContentPop();
        awakable.lock()->OnAwake();
    }
    for (const auto& child : Transform().GetChildren())
    {
        child->InvokeInitAwakeCallbacks();
    }
}

void NanamiEngine::Module::GameObject::PrefabGameObject::InvokeInitStartCallbacks()
{
    // NOTE: ライフサイクルに積まれた分を取り出してから呼び、同じコールバックが二重に呼ばれないようにする
    auto& windowLifeCycle = NanamiEngine::Core::Application::ApplicationBase::GameWindow()->LifeCycle();
    for (auto& startable : Components().Catches<NanamiEngine::Module::LifeCycleCallback::IStartable>())
    {
        windowLifeCycle.StartableAddedContentPop();
        startable.lock()->OnStart();
    }
    for (const auto& child : Transform().GetChildren())
    {
        child->InvokeInitStartCallbacks();
    }
}

void NanamiEngine::Module::GameObject::PrefabGameObject::InitPrefab(const std::string& filePath)
{
    filePath_ = filePath;
}

void NanamiEngine::Module::GameObject::PrefabGameObject::ImplementDestroy()
{
    Components().OnDestroy();
    for (const auto& child : Transform().GetChildren())
    {
        child->ImplementDestroy();
    }
    Transform().SetParent(std::weak_ptr<IGameObject>{});
    ownPtr_ = nullptr;
}

void NanamiEngine::Module::GameObject::PrefabGameObject::OnDrawGui()
{
    ImGui::Checkbox(("isActive##" + guid_.Value()).c_str(), &isActive_);
    ImGui::SameLine();
    char nameBuffer[256];
    strncpy_s(nameBuffer, sizeof(nameBuffer), name_.c_str(), _TRUNCATE);
    nameBuffer[sizeof(nameBuffer) - 1] = '\0';

    if (ImGui::InputText(("name##" + guid_.Value()).c_str(), nameBuffer, sizeof(nameBuffer)))
    {
        name_ = nameBuffer;
    }
    DrawChoiceMarkGui(("mark##" + guid_.Value()).c_str(), mark_);

    transform_ .OnDrawGui();
    components_.OnDrawGui();

    if (ImGui::TreeNodeEx("Copied Prefab Instances", ImGuiTreeNodeFlags_DefaultOpen))
    {
        if (copiedObjectGuidList_.empty())
        {
            ImGui::TextDisabled("No copied instances");
        }
        else
        {
            std::vector<size_t> eraseIndices;

            for (size_t i = 0; i < copiedObjectGuidList_.size(); ++i)
            {
                const auto& guid = copiedObjectGuidList_[i];
                const std::string nodeLabel = "Instance " + std::to_string(i) + "##" + guid.Value();

                if (ImGui::TreeNode(nodeLabel.c_str()))
                {
                    ImGui::Text("GUID: %s", guid.Value().c_str());
                    ImGui::TreePop();
                }

                if (ImGui::BeginPopupContextItem(nodeLabel.c_str()))
                {
                    if (ImGui::MenuItem("erase"))
                    {
                        eraseIndices.push_back(i);
                    }
                    ImGui::EndPopup();
                }
            }

            for (auto it = eraseIndices.rbegin(); it != eraseIndices.rend(); ++it)
            {
                copiedObjectGuidList_.erase(copiedObjectGuidList_.begin() + *it);
            }
        }

        ImGui::TreePop();
    }
}

void NanamiEngine::Module::GameObject::PrefabGameObject::OnDrawTreeGui(const bool drawChildren)
{
    ImGui::AlignTextToFramePadding();
    const float cursorY = ImGui::GetCursorPosY();

    ImGui::PushID(this);

    ImGuiTreeNodeFlags treeNodeFlags = ImGuiTreeNodeFlags_NoTreePushOnOpen | ImGuiTreeNodeFlags_OpenOnArrow;
    if (!drawChildren)
        treeNodeFlags |= ImGuiTreeNodeFlags_Leaf;

    const bool open = ImGui::TreeNodeEx("##tree", treeNodeFlags);

    ImGui::SameLine();
    ImGui::SetCursorPosY(cursorY);

    const ImVec2 cursorPos = ImGui::GetCursorScreenPos();
    const float windowRight = ImGui::GetWindowPos().x + ImGui::GetWindowContentRegionMax().x;
    const float buttonWidth = windowRight - cursorPos.x;
    const ImVec2 buttonSize(buttonWidth, ImGui::GetFrameHeight());

    const ImVec2 buttonMin = cursorPos;
    const auto buttonMax = ImVec2(cursorPos.x + buttonSize.x, cursorPos.y + buttonSize.y);

    ImGui::PushStyleColor(ImGuiCol_Header, ImVec4(0, 0, 0, 0));
    ImGui::PushStyleColor(ImGuiCol_HeaderHovered, ImVec4(0, 0, 0, 0));
    ImGui::PushStyleColor(ImGuiCol_HeaderActive, ImVec4(0, 0, 0, 0));

    bool hovered = false;
    if (ImGui::Selectable(name_.c_str(), false, ImGuiSelectableFlags_AllowDoubleClick, buttonSize))
    {
        for (auto* inspector : NanamiEngine::Core::Application::ApplicationBase::PopupWindows().Catch<
                 NanamiEngine::Core::PopupWindow::InspectorWindow>())
        {
            inspector->TryAddDisplayObject(ownPtr_);
        }
    }
    hovered = ImGui::IsItemHovered();

    if (ImGui::BeginDragDropTarget())
    {
        if (ImGui::AcceptDragDropPayload(NanamiEngine::Core::FileSystem::EDITOR_DRAGGING_ITEM_PAYLOAD_TYPE))
        {
            if (const auto draggingObjectGuid = NanamiEngine::Core::Application::EditorApplication::FileDraggingHand().TakeDraggingItemGuid())
            {
                if (const auto draggingGameObject = NanamiEngine::Core::Application::ApplicationBase::ObjectRegistry().Catch<IGameObject>(draggingObjectGuid.value()).lock())
                {
                    draggingGameObject->Transform().SetParent(ownPtr_, false);
                }
            }
        }    
        ImGui::EndDragDropTarget();
    }
    
    ImGui::PopStyleColor(3);

    if (hovered)
    {
        const ImU32 color = ImGui::GetColorU32(ImGuiCol_HeaderHovered);
        ImGui::GetWindowDrawList()->AddRectFilled(buttonMin, buttonMax, color);
    }
    
    if (open && drawChildren)
    {
        ImGui::TreePush("##tree");
        const auto children = transform_.GetChildren();
        for (std::size_t i = 0; i < children.size(); ++i)
        {
            NanamiEngine::Module::GameObject::DrawSiblingInsertionDropZone(ownPtr_, i);
            children[i]->OnDrawTreeGui();
        }
        NanamiEngine::Module::GameObject::DrawSiblingInsertionDropZone(ownPtr_, children.size());
        ImGui::TreePop();
    }

    ImGui::PopID();
}

void NanamiEngine::Module::GameObject::PrefabGameObject::OnSave()
{
    std::ofstream ifStream(filePath_);
    if (!ifStream.is_open())
        return;

    cereal::JSONOutputArchive archive(ifStream);
    archive(CEREAL_NVP(isActive_));
    archive(CEREAL_NVP(name_));
    archive(CEREAL_NVP(guid_));
    archive(CEREAL_NVP(components_));
    archive(CEREAL_NVP(transform_));
    archive(CEREAL_NVP(mark_));

    size_t copiedObjectGuidListCount = copiedObjectGuidList_.size();
    archive(copiedObjectGuidListCount);
    for (const auto& guid : copiedObjectGuidList_)
    {
        archive(guid);
    }
}

void NanamiEngine::Module::GameObject::PrefabGameObject::OnReplaceCopiedObjects()
{
    for (const std::vector<Guid> originalList = copiedObjectGuidList_; const auto& guid : originalList)
    {
        const auto newGameObject = CopyForEditor();
        if (NanamiEngine::Core::Application::ApplicationBase::GameWindow()->TryReplaceGameObject(guid, newGameObject))
        {
            std::erase(copiedObjectGuidList_, guid);
        }
        else
        {
            newGameObject->ImplementDestroy();
        }
    }
}

void NanamiEngine::Module::GameObject::PrefabGameObject::CopiedInit(const std::string& contentPath)
{
    guid_ = Guid();
    components_.ResetGuid();
    transform_.InitForCopied();
    copiedObjectGuidList_.clear();
    filePath_ = contentPath;
}

std::shared_ptr<NanamiEngine::Module::GameObject::IGameObject> NanamiEngine::Module::GameObject::PrefabGameObject::CopyForEditor()
{
    const auto copied= CopyForInstantiate();
    copiedObjectGuidList_.push_back(copied->GetGuid());
    return copied;
}

std::shared_ptr<NanamiEngine::Module::GameObject::IGameObject> NanamiEngine::Module::GameObject::PrefabGameObject::
CopyForInstantiate()
{
    // NOTE: 複製で読み込む Field だけが待ち行列に残るよう、先に解決しておく
    NanamiEngine::Core::Application::ApplicationBase::ApplicationLifeCycle().OnUpdateFieldInittables();

    // NOTE: バイナリアーカイブ経由で深いコピーを作る
    std::stringstream stringStream;
    {
        cereal::PortableBinaryOutputArchive outputArchive(stringStream);
        outputArchive(*this);
    }

    const auto copiedPrefab = std::make_shared<PrefabGameObject>();
    {
        cereal::PortableBinaryInputArchive inputArchive(stringStream);
        inputArchive(*copiedPrefab);
    }

    LibCore::PrefabExtractArchive extractOriginal;
    LibCore::PrefabExtractArchive extractCopied;

    {
        extractOriginal(*this);
        extractCopied(*copiedPrefab);
    }
    
    auto copied = std::make_shared<NanamiEngine::Scene::CopiedPrefabGameObject>();
    copied->InitForCopied(
        copied,
        copiedPrefab->isActive_,
        copiedPrefab->name_,
        copiedPrefab->mark_,
        copiedPrefab->Components(),
        copiedPrefab->Transform()
    );
    const auto guidRemap = NanamiEngine::Core::Object::GuidRemap::FromCopiedHierarchy(*this, *copied);
    copied->InitGameObject(std::weak_ptr<IGameObject>(), copied);
    NanamiEngine::Core::Application::ApplicationBase::ApplicationLifeCycle().OnUpdateCopiedFieldInittables(guidRemap);
    copied->InvokeInitAwakeCallbacks();
    NanamiEngine::Core::Application::ApplicationBase::Physics().Bodies().Flush();
    copied->InvokeInitStartCallbacks();
    
    return copied;
}

std::shared_ptr<NanamiEngine::Module::GameObject::PrefabGameObject> NanamiEngine::Module::GameObject::PrefabGameObject::CreateWorkingCopy() const
{
    // NOTE: 同じファイルへ保存する編集用コピーなので guid_ / copiedObjectGuidList_ は引き継ぐ
    std::stringstream stringStream;
    {
        cereal::PortableBinaryOutputArchive outputArchive(stringStream);
        outputArchive(*this);
    }

    const auto copy = std::make_shared<PrefabGameObject>();
    {
        cereal::PortableBinaryInputArchive inputArchive(stringStream);
        inputArchive(*copy);
    }

    copy->guid_ = guid_;
    copy->copiedObjectGuidList_ = copiedObjectGuidList_;
    return copy;
}

void NanamiEngine::Module::GameObject::PrefabGameObject::SetEnable(const bool enable)
{
    Transform ().OnEnable(enable);
    Components().SetEnable(enable);
}

template <class Archive>
void NanamiEngine::Module::GameObject::PrefabGameObject::save(Archive& archive, const std::uint32_t version) const
{
    archive(isActive_, name_, components_, transform_);
    archive(mark_);
}

template <class Archive>
void NanamiEngine::Module::GameObject::PrefabGameObject::load(Archive& archive, const std::uint32_t version)
{
    archive(isActive_, name_, components_, transform_);
    if (version >= 2)
        archive(mark_);
}

#pragma region SerializationMacro
NANAMI_REGISTER_TYPE(NanamiEngine::Module::GameObject::PrefabGameObject, NanamiEngine::Module::GameObject::IGameObject);
#pragma endregion
