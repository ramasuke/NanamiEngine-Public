#include "ComponentGroup.h"

#include <imgui.h>
#include "Engine/Core/Application/Editor/Camera/Free/Editor3DCamera.h"
#include "Engine/Module/GameObject/ComponentGroup/AddComponenet/AddComponent.h"
#include <cereal/archives/json.hpp>
#include <cereal/archives/portable_binary.hpp>
#include "ComponentHeaders.h"
#include "Engine/LibCore/cereal/PrefabExtractArchive/PrefabExtractArchive.h"
#include "Engine/Core/Object/Registry/ObjectRegistry.h"

void NanamiEngine::Module::GameObject::ComponentGroup::InitComponentGroup(const std::weak_ptr<IGameObject>& gameObject)
{
	ownerGameObject_ = gameObject;

    for(const auto& component : components_)
    {
        const std::weak_ptr weakComponent = component;
        NanamiEngine::Core::Application::ApplicationBase::GetMainWindow()->LifeCycle().DynamicAddCallback(weakComponent);
        component->InitComponent(gameObject);
        NanamiEngine::Core::Application::ApplicationBase::ObjectRegistry().Add(component);
    }
}

void NanamiEngine::Module::GameObject::ComponentGroup::ResetGuid() const
{
    for (const auto& component : components_)
    {
        component->ResetGuid();
    }
}

void NanamiEngine::Module::GameObject::ComponentGroup::OnDrawGui()
{
    std::vector<std::shared_ptr<NanamiEngine::Module::Component::ComponentBase>> drawTargets;
    drawTargets.reserve(components_.size());

    for (const auto& comp : components_)
    {
        if (comp) drawTargets.push_back(comp);
    }

    for (const auto& component : drawTargets)
    {
        std::string_view fullName = typeid(*component).name();
        const size_t lastColon = fullName.rfind("::");
        std::string_view displayClassName = (lastColon != std::string_view::npos)
            ? fullName.substr(lastColon + 2)
            : fullName;

        const std::string headerLabel = std::string(displayClassName) + "##" + component->GetGuid().Value();

        if (ImGui::CollapsingHeader(headerLabel.c_str()))
        {
            component->BasedOnDrawgui();
            component->OnDrawGui();
        }

        if (ImGui::BeginPopupContextItem(headerLabel.c_str()))
        {
            if (ImGui::MenuItem("Reset GUID"))
            {
                component->ResetGuid();
            }
            ImGui::Separator();
            if (ImGui::MenuItem("ChangeEnable"))
            {
                component->SetEnable(!component->IsEnable());
            }
            ImGui::Separator();
            if (ImGui::MenuItem("Delete Component"))
            {
                if (const auto it = std::ranges::find(components_, component); it != components_.end())
                {
                    DestroyComponent(component);
                    std::erase(components_, component);
                }
                ImGui::EndPopup();
                break;
            }
            ImGui::EndPopup();
        }
    }

    if (const auto addComponent = AddComponent::OnDrawGui(); addComponent != nullptr)
    {
        addComponent->InitComponent(ownerGameObject_);
        MoveAdd(addComponent);
    }
}

void NanamiEngine::Module::GameObject::ComponentGroup::SetEnable(const bool enable) const
{
    for (const auto& component : components_)
    {
        component->SetEnable(enable);
    }
}

void NanamiEngine::Module::GameObject::ComponentGroup::OnDestroy()
{
    for (const auto& component : components_)
    {
        DestroyComponent(component);
    }
}

void NanamiEngine::Module::GameObject::ComponentGroup::DestroyComponent(const std::shared_ptr<NanamiEngine::Module::Component::ComponentBase>& component)
{
    component->OnDestroy();
    // NOTE: OnDestroy の中ではまだトークンを使えるよう、切るのはその後
    component->ImplementCancelOnDestroy();
    // NOTE: InitComponentGroup で行った登録を外す
    NanamiEngine::Core::Application::ApplicationBase::ObjectRegistry().Unregister(component->GetGuid(), *component);
}

void NanamiEngine::Module::GameObject::ComponentGroup::MoveAdd(const std::shared_ptr<NanamiEngine::Module::Component::ComponentBase>& move)
{
    Core::Application::ApplicationBase::GetMainWindow()->LifeCycle()
            .DynamicAddCallback(std::weak_ptr(move));

    components_.push_back(move);
}

template <class Archive>
void NanamiEngine::Module::GameObject::ComponentGroup::save(Archive& archive, const std::uint32_t version) const {
    std::size_t count = components_.size();
    archive(cereal::make_nvp("componentCount", count));

    for (std::size_t i = 0; i < count; ++i) {
        archive(cereal::make_nvp("component_" + std::to_string(i), components_[i]));
    }
}

template <class Archive>
void NanamiEngine::Module::GameObject::ComponentGroup::load(Archive& archive, const std::uint32_t version) {
    std::size_t count = 0;
    archive(cereal::make_nvp("componentCount", count));

    components_.clear();
    for (std::size_t i = 0; i < count; ++i) {
        std::shared_ptr<NanamiEngine::Module::Component::ComponentBase> component;
        archive(cereal::make_nvp("component_" + std::to_string(i), component));
        if (component) {
            components_.emplace_back(component);
        }
    }
}

template void NanamiEngine::Module::GameObject::ComponentGroup::save<cereal::JSONOutputArchive>(cereal::JSONOutputArchive&, const std::uint32_t) const;
template void NanamiEngine::Module::GameObject::ComponentGroup::load<cereal::JSONInputArchive>(cereal::JSONInputArchive&, const std::uint32_t);
template void NanamiEngine::Module::GameObject::ComponentGroup::save<cereal::PortableBinaryOutputArchive>(cereal::PortableBinaryOutputArchive&, const std::uint32_t) const;
template void NanamiEngine::Module::GameObject::ComponentGroup::load<cereal::PortableBinaryInputArchive>(cereal::PortableBinaryInputArchive&, const std::uint32_t);
template void NanamiEngine::Module::GameObject::ComponentGroup::save<LibCore::PrefabExtractArchive>(LibCore::PrefabExtractArchive&, const uint32_t) const;
template void NanamiEngine::Module::GameObject::ComponentGroup::load<LibCore::PrefabExtractArchive>(LibCore::PrefabExtractArchive&, const uint32_t);
