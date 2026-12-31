#include "BlendAnmiationRenderer.h"
#include "Engine/Core/Application/Time/Time.h"
#include <algorithm>
#include "Engine/Module/Serialization/Engine_Module_SerializationRegistration.h"

namespace NanamiEngine::Module::NanamiUi
{
    void BlendAnimationRenderer::SetAddBlendRate_secs(const int value)
    {
        addBlendRate_secs_ = value;
    }

    void BlendAnimationRenderer::OnAwake()
    {
        blendImageRenderer_ = RequireComponent<BlendImageRenderer>();
        currentBlendRate_   = blendImageRenderer_->GetBlendRate();
    }

    void BlendAnimationRenderer::OnUpdate()
    {
        if (!IsEnable())
            return;
        
        currentBlendRate_ += static_cast<float>(addBlendRate_secs_) * Time::DeltaTime();

        currentBlendRate_ = std::clamp(currentBlendRate_, 0.0f, 255.0f);
        blendImageRenderer_->SetBlendRate(static_cast<int>(currentBlendRate_));
    }

    void BlendAnimationRenderer::OnDrawGui()
    {
        if (ImGui::Button("ChangeEnable"))
        {
            Entity().lock()->SetEnable(!IsEnable());
        }
        LibCore::ImGuiHelper::OnDrawInputField("currentBlendRate_" , currentBlendRate_);
        LibCore::ImGuiHelper::OnDrawInputField("addBlendRate_secs_", addBlendRate_secs_);
    }
}

#pragma region SerializationMacro
// NOTE: 登録名は保存済みファイルに型名として残るので綴りを変えず、ここで名前を見えるようにする
namespace NanamiUi = NanamiEngine::Module::NanamiUi;
ENGINE_REGISTER_COMPONENT(NanamiUi::BlendAnimationRenderer);
#pragma endregion
