#include "ImageRenderer.h"

#include "Engine/Module/GameObject/Transform/Transform.h"
#include "Engine/Module/Serialization/Engine_Module_SerializationRegistration.h"

void NanamiEngine::Module::Component::ImageRenderer::SetSprite(const std::weak_ptr<NanamiEngine::Module::Asset::SpriteFile>& sprite)
{
    spriteFile_ = sprite;
}

void NanamiEngine::Module::Component::ImageRenderer::InitRenderer()
{
}

void NanamiEngine::Module::Component::ImageRenderer::OnUserInterfaceRender()
{
    if (!IsEnable() || !spriteFile_)
        return;
    
    const auto renderPos    = Transform().GetWorldPos  ();
    const auto renderRot    = Transform().GetWorldRot  ();
    const auto renderScale  = Transform().GetWorldScale();

    const float angle = glm::eulerAngles(renderRot).z;
    const float scale = renderScale.x;

    DrawRotaGraphF(
        renderPos.x,
        renderPos.y,     
        scale,                        
        angle,                        
        spriteFile_->GetDxLibHandle().AsPrimitive(),
        TRUE                          
    );
}

void NanamiEngine::Module::Component::ImageRenderer::OnDrawGui()
{
    ImGui::Text(std::to_string(IsEnable()).c_str());
    if (ImGui::Button("ChangeIsEnable"))
    {
        SetEnable(!IsEnable());
    }
    LibCore::ImGuiHelper::OnDrawInputField("spriteFile_", spriteFile_);
    LibCore::ImGuiHelper::OnDrawInputField("renderPriority_", renderPriority_);
}

#pragma region SerializationMacro
ENGINE_REGISTER_COMPONENT(NanamiEngine::Module::Component::ImageRenderer);
// NOTE: 登録名は保存済みファイルに型名として残るので綴りを変えず、ここで名前を見えるようにする
namespace LifeCycleCallback = NanamiEngine::Module::LifeCycleCallback;
NANAMI_REGISTER_POLYMORPHIC_RELATION(LifeCycleCallback::IUserInterfaceRenderable, NanamiEngine::Module::Component::ImageRenderer);
#pragma endregion
