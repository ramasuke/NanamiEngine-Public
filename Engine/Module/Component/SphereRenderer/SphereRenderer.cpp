#include "SphereRenderer.h"

#include <DxLib.h>

#include "Engine/Module/GameObject/Transform/Transform.h"
#include "Engine/Module/Serialization/Engine_Module_SerializationRegistration.h"
#include "Engine/LibCore/DxLib/DxMath.h"

namespace NanamiEngine::Module::Component
{
    void SphereRenderer::OnRender()
    {
        if (!IsEnable())
            return;

        DrawSphere3D(
            LibCore::Dxlib::ToDxVector(Transform().GetWorldPos()),
            radius_,
            divNum_,
            color_    .ToDxColor(),
            edgeColor_.ToDxColor(),
            fill_ ? TRUE : FALSE
        );
    }

    void SphereRenderer::OnDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("radius_"   , radius_   );
        LibCore::ImGuiHelper::OnDrawInputField("divNum_"   , divNum_   );
        LibCore::ImGuiHelper::OnDrawInputField("color_"    , color_    );
        LibCore::ImGuiHelper::OnDrawInputField("edgeColor_", edgeColor_);
        LibCore::ImGuiHelper::OnDrawInputField("fill_"     , fill_     );
    }
}

#pragma region SerializationMacro
ENGINE_REGISTER_COMPONENT(NanamiEngine::Module::Component::SphereRenderer);
#pragma endregion
