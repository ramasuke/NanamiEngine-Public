#include "SceneGameObject.h"
#include "Engine/Module/GameObject/Helper/TreeDropZone/TreeDropZone.h"
#include "Engine/Core/Object/Field/GuidRemap/GuidRemap.h"
#include "Engine/Core/Application/Window/Main/Game/GameWindow.h"
#include <imgui.h>
#include "Engine/Core/Application/Editor/EditorApplication.h"
#include "Engine/Core/Application/Window/Main/PrefabView/PrefabViewWindow.h"
#include "Engine/Core/Application/Window/Popup/Group/PopupWindowGroup.h"
#include "Engine/Core/Application/Window/Popup/Inspector/InspectorWindow.h"
#include "Engine/Module/Scene/GameObject/Helper/GameObject.h"
#include "Engine/Core/Physics/Physics.h"
#include "Engine/Module/Physics/BodyAssembler/Engine_Physics_BodyAssembler.h"
#include <cereal/archives/portable_binary.hpp>
#include "Engine/Module/Serialization/Engine_Module_SerializationRegistration.h"

void NanamiEngine::Scene::SceneGameObject::InitGameObject(const std::weak_ptr<IGameObject>& parent, const std::shared_ptr<IGameObject>& ownPtr)
{
    ownPtr_ = ownPtr;
    transform_  .InitTransform(parent, ownPtr);
    components_ .InitComponentGroup(ownPtr);
    NanamiEngine::Core::Application::ApplicationBase::ObjectRegistry().Add(ownPtr);
}

void NanamiEngine::Scene::SceneGameObject::InitForCopied(const std::shared_ptr<IGameObject>& ownPtr,
                                           const bool isActive,
                                           std::string name,
                                           const NanamiEngine::Module::GameObject::GameObjectMark mark,
                                           NanamiEngine::Module::GameObject::ComponentGroup components,
                                           NanamiEngine::Module::GameObject::Transform transform)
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

void NanamiEngine::Scene::SceneGameObject::InvokeInitAwakeCallbacks()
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

void NanamiEngine::Scene::SceneGameObject::InvokeInitStartCallbacks()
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

void NanamiEngine::Scene::SceneGameObject::SetEnable(const bool enable)
{
    Transform().OnEnable(enable);
    Components().SetEnable(enable);
}

std::shared_ptr<NanamiEngine::Module::GameObject::IGameObject> NanamiEngine::Scene::SceneGameObject::CopyForInstantiate()
{
    // NOTE: 複製で読み込む Field だけが待ち行列に残るよう、先に解決しておく
    NanamiEngine::Core::Application::ApplicationBase::ApplicationLifeCycle().OnUpdateFieldInittables();

    // NOTE: バイナリアーカイブを往復させて複製する
    std::stringstream stringStream;
    {
        cereal::PortableBinaryOutputArchive outputArchive(stringStream);
        outputArchive(*this);
    }

    const auto copiedGameObject = std::make_shared<SceneGameObject>();
    {
        cereal::PortableBinaryInputArchive inputArchive(stringStream);
        inputArchive(*copiedGameObject);
    }
    
    auto copied = std::make_shared<SceneGameObject>();
    copied->InitForCopied(
        copied,
        copiedGameObject->isActive_,
        copiedGameObject->name_,
        copiedGameObject->mark_,
        copiedGameObject->Components(),
        copiedGameObject->Transform()
    );
    const auto guidRemap = NanamiEngine::Core::Object::GuidRemap::FromCopiedHierarchy(*this, *copied);
    copied->InitGameObject(std::weak_ptr<IGameObject>(), copied);
    NanamiEngine::Core::Application::ApplicationBase::ApplicationLifeCycle().OnUpdateCopiedFieldInittables(guidRemap);
    copied->InvokeInitAwakeCallbacks();
    NanamiEngine::Core::Application::ApplicationBase::Physics().Bodies().Flush();
    copied->InvokeInitStartCallbacks();
    return copied;
}

void NanamiEngine::Scene::SceneGameObject::OnDestroy() const
{
    NanamiEngine::Core::Application::ApplicationBase::GameWindow()
        ->RemoveGameObject(ownPtr_);
}

void NanamiEngine::Scene::SceneGameObject::ImplementDestroy()
{
    Components().OnDestroy();
    for (const auto& child : Transform().GetChildren())
    {
        child->ImplementDestroy();
    }
    Transform().SetParent(std::weak_ptr<IGameObject>{});
    // NOTE: ownPtr_.reset() で自身が解放され得るので、その前に InitGameObject で行った登録を外す
    NanamiEngine::Core::Application::ApplicationBase::ObjectRegistry().Unregister(guid_, *this);
    ownPtr_.reset();
}

void NanamiEngine::Scene::SceneGameObject::OnDrawGui()
{
    if (ImGui::Checkbox(("isActive##" + guid_.Value()).c_str(), &isActive_))
    {
        SetEnable(isActive_);
    }

    ImGui::SameLine();
    char nameBuffer[256];
    strncpy_s(nameBuffer, sizeof(nameBuffer), name_.c_str(), _TRUNCATE);
    nameBuffer[sizeof(nameBuffer) - 1] = '\0';

    if (ImGui::InputText(("name##" + guid_.Value()).c_str(), nameBuffer, sizeof(nameBuffer)))
    {
        name_ = nameBuffer;
    }
    Module::GameObject::DrawChoiceMarkGui(("mark##" + guid_.Value()).c_str(), mark_);

    transform_ .OnDrawGui();
    components_.OnDrawGui();

    if (ImGui::Button("Delete"))
    {
        if (Core::Application::ApplicationBase::GameWindow() == Core::Application::ApplicationBase::GetMainWindow())
        {
            Core::Application::ApplicationBase::GameWindow()
                ->RemoveGameObject(ownPtr_);
        }
        else if (Core::Application::ApplicationBase::MainWindows().Catch<Core::MainWindow::PrefabViewWindow>() == Core::Application::ApplicationBase::GetMainWindow())
        {
            ImplementDestroy();
        }
    }
    if (ImGui::Button("ResetGuid"))
    {
        guid_ = Guid();
    }
}

void NanamiEngine::Scene::SceneGameObject::OnDrawTreeGui(const bool drawChildren)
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

    ImGui::PushStyleColor(ImGuiCol_Header       , ImVec4(0, 0, 0, 0));
    ImGui::PushStyleColor(ImGuiCol_HeaderHovered, ImVec4(0, 0, 0, 0));
    ImGui::PushStyleColor(ImGuiCol_HeaderActive , ImVec4(0, 0, 0, 0));

    if (ImGui::Selectable(name_.c_str(), false, ImGuiSelectableFlags_AllowDoubleClick, buttonSize))
    {
        for (auto* inspector : NanamiEngine::Core::Application::ApplicationBase::PopupWindows().Catch<NanamiEngine::Core::PopupWindow::InspectorWindow>())
        {
            inspector->TryAddDisplayObject(ownPtr_);
        }
    }

    if (ImGui::BeginPopupContextItem(("Popup_" + name_).c_str()))
    {
        if (ImGui::MenuItem("Copy"))
        {
            NanamiEngine::Scene::GameObject::Instantiate(*ownPtr_, transform_.GetParent());
        }
        if (ImGui::MenuItem("ResetGuid"))
        {
            guid_ = Guid();
        }

        ImGui::EndPopup();
    }

    const bool hovered = ImGui::IsItemHovered();

    // NOTE: ホバー中にドラッグ開始できるようにする
    if (hovered && ImGui::BeginDragDropSource(ImGuiDragDropFlags_SourceAllowNullID))
    {
        ImGui::SetDragDropPayload(NanamiEngine::Core::FileSystem::EDITOR_DRAGGING_ITEM_PAYLOAD_TYPE, &ownPtr_, sizeof(ownPtr_));
        NanamiEngine::Core::Application::EditorApplication::FileDraggingHand().SetDraggingItem(ownPtr_->GetGuid());
        ImGui::Text("Drag: %s", name_.c_str());
        ImGui::EndDragDropSource();
    }

    if (ImGui::BeginDragDropTarget())
    {
        if (ImGui::AcceptDragDropPayload(NanamiEngine::Core::FileSystem::EDITOR_DRAGGING_ITEM_PAYLOAD_TYPE))
        {
            if (const auto draggingObjectGuid = NanamiEngine::Core::Application::EditorApplication::FileDraggingHand().TakeDraggingItemGuid())
            {
                if (const auto draggingGameObject = NanamiEngine::Core::Application::ApplicationBase::ObjectRegistry().Catch<IGameObject>(draggingObjectGuid.value()).lock())
                {
                    draggingGameObject->Transform().SetParent(ownPtr_);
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

#pragma region SerializationMacro
NANAMI_REGISTER_TYPE(NanamiEngine::Scene::SceneGameObject, NanamiEngine::Module::GameObject::IGameObject);
#pragma endregion
