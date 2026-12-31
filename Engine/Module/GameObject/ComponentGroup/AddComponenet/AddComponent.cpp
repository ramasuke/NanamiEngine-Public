#include "AddComponent.h"
#include "Engine/Module/GameObject/ComponentGroup/ComponentHeaders.h"
#include "Engine/Core/Api/NanamiModule.h"

namespace
{
    struct RegisteredMenu
    {
        NanamiEngine::Module::GameObject::AddComponent::DrawMenuFunc draw;
        int order;
        NanamiEngine::Core::ModuleHandle module;
    };

    // NOTE: static 初期化順に依存しないよう関数内 static
    std::vector<RegisteredMenu>& RegisteredMenus()
    {
        static std::vector<RegisteredMenu> menus;
        return menus;
    }
}

bool NanamiEngine::Module::GameObject::AddComponent::RegisterMenu(const DrawMenuFunc draw, const int order)
{
    auto& menus = RegisteredMenus();
    const auto it = std::upper_bound(menus.begin(), menus.end(), order,
        [](const int value, const RegisteredMenu& menu) { return value < menu.order; });
    menus.insert(it, RegisteredMenu{ draw, order, ::NanamiEngine::Core::ModuleOf(reinterpret_cast<const void*>(draw)) });
    return true;
}

std::size_t NanamiEngine::Module::GameObject::AddComponent::UnregisterModule(const NanamiEngine::Core::ModuleHandle module)
{
    return std::erase_if(RegisteredMenus(), [module](const RegisteredMenu& menu) { return menu.module == module; });
}

std::shared_ptr<NanamiEngine::Module::Component::ComponentBase> NanamiEngine::Module::GameObject::AddComponent::OnDrawGui()
{
    if (ImGui::Button("Add Component"))
    {
        ImGui::OpenPopup("Add Component Menu");
    }

    std::shared_ptr<NanamiEngine::Module::Component::ComponentBase> addComponent;
    if (ImGui::BeginPopup("Add Component Menu"))
    {
        OnDrawRendererGui   (addComponent);
        OnDrawUiRendererGui (addComponent);
        OnDrawSoundGui      (addComponent);
        OnDrawColliderGui   (addComponent);
        OnDrawCinemachineGui(addComponent);
        OnDrawNetworkGui    (addComponent);
        for (const auto& menu : RegisteredMenus())
        {
            menu.draw(addComponent);
        }
        ImGui::EndPopup();
        ImGui::Spacing();
    }
    
    return addComponent;
}

void NanamiEngine::Module::GameObject::AddComponent::OnDrawRendererGui(std::shared_ptr<NanamiEngine::Module::Component::ComponentBase>& addComponent)
{
    if (ImGui::TreeNode("Renderer"))
    {
        OnDrawTryAddComponentGui<NanamiEngine::Module::Component::SphereRenderer >(addComponent);
        OnDrawTryAddComponentGui<NanamiEngine::Module::Component::ModelRenderer  >(addComponent);
        OnDrawTryAddComponentGui<NanamiEngine::Module::Component::QuadRenderer   >(addComponent);
        OnDrawTryAddComponentGui<NanamiEngine::Module::Component::Animator       >(addComponent);
        OnDrawTryAddComponentGui<NanamiEngine::Module::Component::BoneSync       >(addComponent);
        OnDrawTryAddComponentGui<NanamiEngine::Module::Component::LookAtBone     >(addComponent);
        OnDrawTryAddComponentGui<NanamiEngine::Module::Component::ParticleSystem >(addComponent);
        OnDrawTryAddComponentGui<NanamiEngine::Module::Component::DirectionLight >(addComponent);
        OnDrawTryAddComponentGui<NanamiEngine::Module::Component::SkyDome3D      >(addComponent);
        OnDrawTryAddComponentGui<NanamiEngine::Module::Component::Rotator        >(addComponent);
        OnDrawTryAddComponentGui<NanamiEngine::Module::Component::CameraFollowTransform>(addComponent);
        ImGui::TreePop();
        ImGui::Spacing();
    }
}

void NanamiEngine::Module::GameObject::AddComponent::OnDrawSoundGui(std::shared_ptr<NanamiEngine::Module::Component::ComponentBase>& addComponent)
{
    if (ImGui::TreeNode("Sound"))
    {
        OnDrawTryAddComponentGui<NanamiEngine::Module::Component::AudioSource        >(addComponent);
        ImGui::TreePop();
        ImGui::Spacing();
    }
}

void NanamiEngine::Module::GameObject::AddComponent::OnDrawUiRendererGui(std::shared_ptr<NanamiEngine::Module::Component::ComponentBase>& addComponent)
{
    if (ImGui::TreeNode("UiRenderer"))
    {
        OnDrawTryAddComponentGui<NanamiEngine::Module::Component::ImageRenderer        >(addComponent);
        OnDrawTryAddComponentGui<NanamiEngine::Module::NanamiUi::BlendImageRenderer    >(addComponent);
        OnDrawTryAddComponentGui<NanamiEngine::Module::NanamiUi::CircleGaugeRenderer   >(addComponent);
        OnDrawTryAddComponentGui<NanamiEngine::Module::NanamiUi::BlendAnimationRenderer>(addComponent);
        OnDrawTryAddComponentGui<NanamiEngine::Module::NanamiUi::ImageAnimationRenderer>(addComponent);
        OnDrawTryAddComponentGui<NanamiEngine::Module::NanamiUi::Slider                >(addComponent);
        OnDrawTryAddComponentGui<NanamiEngine::Module::NanamiUi::TextRenderer          >(addComponent);
        OnDrawTryAddComponentGui<NanamiEngine::Module::NanamiUi::Billboard3D           >(addComponent);
        OnDrawTryAddComponentGui<NanamiEngine::Module::NanamiUi::BillboardAnimation3D  >(addComponent);
        OnDrawTryAddComponentGui<NanamiEngine::Module::NanamiUi::Button                >(addComponent);
        OnDrawTryAddComponentGui<NanamiEngine::Module::NanamiUi::MovieRenderer         >(addComponent);
        OnDrawTryAddComponentGui<NanamiEngine::Module::NanamiUi::GridLayoutGroup       >(addComponent);
        OnDrawTryAddComponentGui<NanamiEngine::Module::NanamiUi::HorizontalLayoutGroup >(addComponent);
        OnDrawTryAddComponentGui<NanamiEngine::Module::NanamiUi::VerticalLayoutGroup   >(addComponent);
        ImGui::TreePop();
        ImGui::Spacing();
    }
}

void NanamiEngine::Module::GameObject::AddComponent::OnDrawColliderGui(std::shared_ptr<NanamiEngine::Module::Component::ComponentBase>& addComponent)
{
    if (ImGui::TreeNode("Collider"))
    {
        OnDrawTryAddComponentGui<NanamiEngine::Module::Component::RigidBody         >(addComponent);
        OnDrawTryAddComponentGui<NanamiEngine::Module::Component::BoxCollider       >(addComponent);
        OnDrawTryAddComponentGui<NanamiEngine::Module::Component::SphereCollider    >(addComponent);
        OnDrawTryAddComponentGui<NanamiEngine::Module::Component::CapsuleCollider   >(addComponent);
        OnDrawTryAddComponentGui<NanamiEngine::Module::Component::CylinderCollider  >(addComponent);
        OnDrawTryAddComponentGui<Component::StaticMeshCollider>(addComponent);
        ImGui::TreePop();
        ImGui::Spacing();
    }
    if (ImGui::TreeNode("Collision"))
    {
        OnDrawTryAddComponentGui<Component::CollisionListener >(addComponent);
        ImGui::TreePop();
        ImGui::Spacing();
    }
}

void NanamiEngine::Module::GameObject::AddComponent::OnDrawCinemachineGui(std::shared_ptr<NanamiEngine::Module::Component::ComponentBase>& addComponent)
{
    if (ImGui::TreeNode("Cinema chineCamera"))
    {
        OnDrawTryAddComponentGui<NanamiEngine::CineMachine::CinemachineCameraBrain  >(addComponent);
        OnDrawTryAddComponentGui<NanamiEngine::CineMachine::CineMachineVirtualCamera>(addComponent);
        ImGui::TreePop();
        ImGui::Spacing();
    }
}

void NanamiEngine::Module::GameObject::AddComponent::OnDrawNetworkGui(std::shared_ptr<NanamiEngine::Module::Component::ComponentBase>& addComponent)
{
    if (ImGui::TreeNode("Network"))
    {
        if (ImGui::TreeNode("Component"))
        {
            OnDrawTryAddComponentGui<NanamiEngine::Module::Network::NetworkGameObject>(addComponent);
            OnDrawTryAddComponentGui<NanamiEngine::Module::Network::NetworkTransform >(addComponent);
            OnDrawTryAddComponentGui<NanamiEngine::Module::Network::NetworkAnimator  >(addComponent);
            ImGui::TreePop();
            ImGui::Spacing();
        }
        
        ImGui::TreePop();
        ImGui::Spacing();
    }
}

std::string NanamiEngine::Module::GameObject::AddComponent::StripNamespace(const std::string& name)
{
    const auto pos = name.rfind("::");
    return pos != std::string::npos ? name.substr(pos + 2) : name;
}
