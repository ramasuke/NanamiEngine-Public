#include "DrawBillboard3D.h"

#include <algorithm>
#include <DxLib.h>
#include "Engine/Module/GameObject/Transform/Transform.h"
#include "Engine/Module/Log/NanamiEngine_Module_Log.h"
#include "Engine/Module/Serialization/Engine_Module_SerializationRegistration.h"
#include "Engine/LibCore/DxLib/DxMath.h"

namespace NanamiEngine::Module::NanamiUi
{
    void Billboard3D::SetAlpha(const float alpha)
    {
        alpha_ = std::clamp(alpha, 0.0f, 1.0f);
    }

    void Billboard3D::SetAngle(const float angle)
    {
        angle_ = angle;
    }

    void Billboard3D::InitRenderer()
    {

    }

    void Billboard3D::OnUserInterfaceRender()
    {
        if (!IsEnable() || !spriteFile_ || alpha_ <= 0.0f)
            return;

        const bool isTranslucent = alpha_ < 1.0f;
        if (isTranslucent)
            SetDrawBlendMode(DX_BLENDMODE_ALPHA, static_cast<int>(alpha_ * 255.0f));

        DrawBillboard3D(
            LibCore::Dxlib::ToDxVector(Transform().GetWorldPos()),
            0.5f,
            0.5f,
            Transform().GetWorldScale().x,
            angle_,
            spriteFile_->GetDxLibHandle().AsPrimitive(),
            true
        );

        if (isTranslucent)
            SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 255);
    }

    void Billboard3D::OnDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("billboardSprite_", spriteFile_);
        LibCore::ImGuiHelper::OnDrawInputField("renderOrder_", renderOrder_);
        LibCore::ImGuiHelper::OnDrawInputField("angle_", angle_);
    }
}

#pragma region SerializationMacro
// NOTE: 登録名は保存済みファイルに型名として残るので綴りを変えず、ここで名前を見えるようにする
namespace NanamiUi = NanamiEngine::Module::NanamiUi;
ENGINE_REGISTER_COMPONENT(NanamiUi::Billboard3D);
#pragma endregion
