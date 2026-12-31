#include "ImageAnimationRenderer.h"

#include <DxLib.h>
#include "Engine/Core/Application/Time/Time.h"
#include "Engine/Module/GameObject/Transform/Transform.h"
#include "Engine/Module/Serialization/Engine_Module_SerializationRegistration.h"

namespace NanamiEngine::Module::NanamiUi
{
    void ImageAnimationRenderer::InitRenderer()
    {
        currentFrame_ = 0;
        timer_ = 0.0f;
        wasEnabled_ = false;
        cooldownRemaining_ = 0.0f;
    }

    void ImageAnimationRenderer::OnUserInterfaceRender()
    {
        const bool enabled = IsEnable();
        if (enabled && !wasEnabled_)
        {
            currentFrame_ = 0;
            timer_ = 0.0f;
            cooldownRemaining_ = cooldownSecs_;
        }
        wasEnabled_ = enabled;

        if (!enabled || !animationFile_.get())
            return;

        if (cooldownRemaining_ > 0.0f)
        {
            cooldownRemaining_ -= Time::DeltaTime();
            return;
        }

        timer_ += Time::DeltaTime();

        const auto& handles = animationFile_->GetSpritesHandle();
        if (timer_ >= animationDuration_secs_)
        {
            timer_ = 0.0f;
            currentFrame_++;

            if (currentFrame_ >= handles.size())
            {
                if (isLoop_)
                {
                    currentFrame_ = 0;
                    if (cooldownSecs_ > 0.0f)
                    {
                        cooldownRemaining_ = cooldownSecs_;
                        return;
                    }
                }
                else
                {
                    currentFrame_ = handles.size() - 1;
                }
            }
        }

        const auto pos = Transform().GetWorldPos();
        const auto rot = Transform().GetWorldRot();
        const auto scale = Transform().GetWorldScale();
        DrawRotaGraphF(
            pos.x,
            pos.y,
            scale.x,
            glm::eulerAngles(rot).z,
            handles[currentFrame_].AsPrimitive(),
            TRUE
        );
    }

    int ImageAnimationRenderer::GetRenderOrder() const
    {
        return renderPriority_;
    }

    void ImageAnimationRenderer::OnDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("animationFile_"         , animationFile_);
        LibCore::ImGuiHelper::OnDrawInputField("isLoop_"                , isLoop_);
        LibCore::ImGuiHelper::OnDrawInputField("currentFrame_"          , currentFrame_);
        LibCore::ImGuiHelper::OnDrawInputField("animationDuration_secs_", animationDuration_secs_);
        LibCore::ImGuiHelper::OnDrawInputField("timer_"                 , timer_);
        LibCore::ImGuiHelper::OnDrawInputField("renderPriority_"        , renderPriority_);
        LibCore::ImGuiHelper::OnDrawInputField("cooldownSecs_"          , cooldownSecs_);
    }
}

#pragma region SerializationMacro
ENGINE_REGISTER_COMPONENT(NanamiEngine::Module::NanamiUi::ImageAnimationRenderer);
#pragma endregion
