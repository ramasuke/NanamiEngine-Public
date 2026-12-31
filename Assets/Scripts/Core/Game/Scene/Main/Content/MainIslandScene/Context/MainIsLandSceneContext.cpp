#include "MainIsLandSceneContext.h"
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace GameCore::Scene
{
    void MainIslandSceneContext::Init()
    {
        SceneContextBase::Init();
        bgm_.Init();
        greenStone_.Init();
        fountainIsland_.Init();
        lightStone_.Init();
        nestDepartureCamera_.Init();
        nestDepartureSound_.Init();
    }

    void MainIslandSceneContext::OnDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("bgm_", bgm_);
        LibCore::ImGuiHelper::OnDrawInputField("greenStone_", greenStone_);
        LibCore::ImGuiHelper::OnDrawInputField("fountainIsland_", fountainIsland_);
        LibCore::ImGuiHelper::OnDrawInputField("lightStone_", lightStone_);
        LibCore::ImGuiHelper::OnDrawInputField("nestDepartureCamera_", nestDepartureCamera_);
        LibCore::ImGuiHelper::OnDrawInputField("nestDepartureSound_", nestDepartureSound_);
        LibCore::ImGuiHelper::OnDrawInputField("nestDeparture_secs_", nestDeparture_secs_);
    }
}

#pragma region SerializationMacro
NANAMI_REGISTER_TYPE(GameCore::Scene::MainIslandSceneContext, GameCore::Scene::SceneContextBase);
#pragma endregion
