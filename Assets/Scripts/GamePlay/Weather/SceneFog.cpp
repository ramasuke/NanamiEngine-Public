#include "SceneFog.h"

#include <Engine/Core/Platform/Render/Environment.h>
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace GamePlay::Weather
{
    void SceneFog::OnStart()
    {
        Apply();
    }

    void SceneFog::OnUpdate()
    {
        Apply();
    }

    void SceneFog::OnDestroy()
    {
        NanamiEngine::Platform::Render::Environment::SetFogEnabled(false);
    }

    void SceneFog::Apply() const
    {
        // NOTE: 嵐のフォグと取り合わないよう、外から駆動されている間は任せる
        if (drivenExternally_)
            return;

        NanamiEngine::Platform::Render::Environment::SetFogEnabled(true);
        NanamiEngine::Platform::Render::Environment::SetFogColor(fogColor_);
        NanamiEngine::Platform::Render::Environment::SetFogStartEnd(fogStart_, fogEnd_);
    }

    void SceneFog::OnDrawGui()
    {
        fogColor_.DrawColorEdit("fogColor_");
        LibCore::ImGuiHelper::OnDrawInputField("fogStart_", fogStart_);
        LibCore::ImGuiHelper::OnDrawInputField("fogEnd_", fogEnd_);
    }
}

#pragma region SerializationMacro
ENGINE_REGISTER_COMPONENT(GamePlay::Weather::SceneFog);
#pragma endregion
