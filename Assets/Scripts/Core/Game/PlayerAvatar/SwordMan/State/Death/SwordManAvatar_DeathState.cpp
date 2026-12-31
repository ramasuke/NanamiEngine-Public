#include "SwordManAvatar_DeathState.h"

#include "Scripts/Core/Game/Game.h"
#include "Scripts/Core/Game/Scene/Main/Group/Main_GameSceneGroup.h"
#include "Scripts/Core/Game/Scene/Main/Content/Title/TitleScene.h"

void GameCore::PlayerAvatar::SwordMan::State::DeathState::DoEnter()
{
    
}

void GameCore::PlayerAvatar::SwordMan::State::DeathState::DoFixedUpdate()
{
    
}

void GameCore::PlayerAvatar::SwordMan::State::DeathState::DoUpdate()
{
    if (During_secs() > Status().DeathStateDuration_secs())
    {
    }
}

void GameCore::PlayerAvatar::SwordMan::State::DeathState::DoExit()
{
    
}
