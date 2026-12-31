#include "FirstTouchDownMainIsLandSceneContext.h"
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace GameCore::Scene
{
    void FirstTouchDownMainIsLandSceneContext::Init()
    {
        SceneContextBase::Init();
        airShip_                       .Init();
        airShipFirstMoveFromTargetPos_ .Init();
        airShipSecondMoveFromTargetPos_.Init();
        secondVirtualCamera_           .Init();
        cameraBrain_                   .Init();
        playerFirstMoveTargetPos_      .Init();
        titleLogo_                     .Init();
        boundryAirshipCollider_        .Init();
        firstEventDragonPrefab_        .Init();
        firstEventDragonSpawnPos_      .Init();
        playerControllabeCanon_        .Init();
        swordManCameraGroupPrefab_     .Init();
        openingShots_                  .Init();
        airShipDeckProps_              .Init();
        bgm_                           .Init();
    }
    
    void FirstTouchDownMainIsLandSceneContext::OnDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("airShip_", airShip_);
        LibCore::ImGuiHelper::OnDrawInputField("airShipFirstMoveFromTargetPos_", airShipFirstMoveFromTargetPos_);
        LibCore::ImGuiHelper::OnDrawInputField("airShipFirstMoveDuring_msecs_", airShipFirstMoveDuring_msecs_);
        LibCore::ImGuiHelper::OnDrawInputField("airShipSecondMoveFromTargetPos_", airShipSecondMoveFromTargetPos_);
        LibCore::ImGuiHelper::OnDrawInputField("airShipSecondMoveDuring_msecs_", airShipSecondMoveDuring_msecs_);
        LibCore::ImGuiHelper::OnDrawInputField("summonPlayerAvatarPrefab_", summonPlayerAvatarPrefab_);
        LibCore::ImGuiHelper::OnDrawInputField("secondVirtualCamera_", secondVirtualCamera_);
        LibCore::ImGuiHelper::OnDrawInputField("cameraBrain_", cameraBrain_);
        LibCore::ImGuiHelper::OnDrawInputField("playerFirstMoveTargetPos_", playerFirstMoveTargetPos_);
        LibCore::ImGuiHelper::OnDrawInputField("playerFirstMoveDuring_msecs_", playerFirstMoveDuring_msecs_);
        LibCore::ImGuiHelper::OnDrawInputField("playerArmStretchDuring_msecs_", playerArmStretchDuring_msecs_);
        LibCore::ImGuiHelper::OnDrawInputField("titleLogo_", titleLogo_);
        LibCore::ImGuiHelper::OnDrawInputField("bgm_", bgm_);
        LibCore::ImGuiHelper::OnDrawInputField("boundryAirshipCollider_", boundryAirshipCollider_);
        LibCore::ImGuiHelper::OnDrawInputField("firstEventDragonPrefab_", firstEventDragonPrefab_);
        LibCore::ImGuiHelper::OnDrawInputField("firstEventDragonSpawnPos_", firstEventDragonSpawnPos_);
        LibCore::ImGuiHelper::OnDrawInputField("playerControllabeCanon_", playerControllabeCanon_);
        LibCore::ImGuiHelper::OnDrawInputField("swordManCameraGroupPrefab_", swordManCameraGroupPrefab_);
        LibCore::ImGuiHelper::OnDrawInputField("openingShots_", openingShots_);
        LibCore::ImGuiHelper::OnDrawInputField("openingShotDurations_secs_", openingShotDurations_secs_, [this]
        {
            if (ImGui::Button("Add"))
                openingShotDurations_secs_.push_back(4.0f);
        });
        LibCore::ImGuiHelper::OnDrawInputField("airShipDeckProps_", airShipDeckProps_);
        LibCore::ImGuiHelper::OnDrawInputField("heroHoldRate_", heroHoldRate_);
        LibCore::ImGuiHelper::OnDrawInputField("heroTurnStartRate_", heroTurnStartRate_);
        LibCore::ImGuiHelper::OnDrawInputField("heroLookHeight_", heroLookHeight_);
    }
}

#pragma region SerializationMacro
NANAMI_REGISTER_TYPE(GameCore::Scene::FirstTouchDownMainIsLandSceneContext, GameCore::Scene::SceneContextBase);
#pragma endregion
