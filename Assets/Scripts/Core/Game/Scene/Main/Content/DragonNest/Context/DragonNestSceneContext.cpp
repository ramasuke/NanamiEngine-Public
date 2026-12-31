#include "DragonNestSceneContext.h"

#include <Engine/Module/GameObject/Transform/Transform.h>
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

void GameCore::Scene::DragonNestSceneContext::Init()
{
    SceneContextBase::Init();

    bgm_.Init();
    networkRunner_.Init();
    enemySpawnPointsRoot_.Init();
    arrivalCamera_.Init();
    cameraBrain_.Init();
    arrivalPortalPrefab_.Init();
    arrivalCaptionPrefab_.Init();
    arrivalOverviewStartCamera_.Init();
    arrivalOverviewEndCamera_.Init();
    heartMoundCenterPos_.Init();
    for (auto& shot : arrivalTourShots_)
        shot.Init();
    heartsRoot_.Init();
    floatingRoot_.Init();
    endingCamera_.Init();
    greenHeartTrail_.Init();
    lightHeartTrail_.Init();
    fireHeartTrail_.Init();
    heartBurst_.Init();
}

glm::vec3 GameCore::Scene::DragonNestSceneContext::HeartMoundCenter() const
{
    return heartMoundCenterPos_->Transform().GetWorldPos();
}

std::vector<std::shared_ptr<NanamiEngine::Module::GameObject::IGameObject>>
GameCore::Scene::DragonNestSceneContext::ScatterHearts() const
{
    std::vector<std::shared_ptr<NanamiEngine::Module::GameObject::IGameObject>> hearts;
    if (const auto root = heartsRoot_.get())
    {
        for (const auto& child : root->Transform().GetChildren())
            hearts.push_back(child);
    }
    if (const auto root = floatingRoot_.get())
    {
        for (const auto& child : root->Transform().GetChildren())
        {
            if (child->Name().starts_with("NestHeart"))
                hearts.push_back(child);
        }
    }
    return hearts;
}

std::shared_ptr<NanamiEngine::Module::Asset::PrefabGameObjectFile>
GameCore::Scene::DragonNestSceneContext::HeartTrail(const std::string& heartName) const
{
    if (heartName.find("Green") != std::string::npos)
        return greenHeartTrail_.get();
    if (heartName.find("Fire") != std::string::npos)
        return fireHeartTrail_.get();
    return lightHeartTrail_.get();
}

std::vector<std::shared_ptr<GameCore::Npc::Enemy::EnemySpawnPoint>>
GameCore::Scene::DragonNestSceneContext::EnemySpawnPoints() const
{
    std::vector<std::shared_ptr<Npc::Enemy::EnemySpawnPoint>> spawnPoints;
    for (const auto& child : enemySpawnPointsRoot_->Transform().GetAllChildren())
    {
        if (const auto spawnPoint = child->Components().Catch<Npc::Enemy::EnemySpawnPoint>().lock())
            spawnPoints.push_back(spawnPoint);
    }
    return spawnPoints;
}

std::optional<GameCore::Story::StageClearCondition> GameCore::Scene::DragonNestSceneContext::StageClear() const
{
    if (clearEnemyKind_ < 0 || clearStoryFlag_ < 0)
        return std::nullopt;
    return Story::StageClearCondition{
        static_cast<Npc::Enemy::EnemyKind>(clearEnemyKind_),
        static_cast<Story::StoryFlag>(clearStoryFlag_) };
}

void GameCore::Scene::DragonNestSceneContext::OnDrawGui()
{
    LibCore::ImGuiHelper::OnDrawInputField("bgm_", bgm_);
    LibCore::ImGuiHelper::OnDrawInputField("networkRunner_", networkRunner_);
    LibCore::ImGuiHelper::OnDrawInputField("enemySpawnPointsRoot_", enemySpawnPointsRoot_);
    LibCore::ImGuiHelper::OnDrawInputField("arrivalCamera_", arrivalCamera_);
    LibCore::ImGuiHelper::OnDrawInputField("cameraBrain_", cameraBrain_);
    LibCore::ImGuiHelper::OnDrawInputField("arrivalPortalPrefab_", arrivalPortalPrefab_);
    LibCore::ImGuiHelper::OnDrawInputField("arrivalPortalOpenDelay_msecs_", arrivalPortalOpenDelay_msecs_);
    LibCore::ImGuiHelper::OnDrawInputField("arrivalPortalOpen_msecs_", arrivalPortalOpen_msecs_);
    LibCore::ImGuiHelper::OnDrawInputField("arrivalWalk_msecs_", arrivalWalk_msecs_);
    LibCore::ImGuiHelper::OnDrawInputField("arrivalPortalCloseDelay_msecs_", arrivalPortalCloseDelay_msecs_);
    LibCore::ImGuiHelper::OnDrawInputField("arrivalPortalClose_msecs_", arrivalPortalClose_msecs_);
    LibCore::ImGuiHelper::OnDrawInputField("arrivalHold_msecs_", arrivalHold_msecs_);
    LibCore::ImGuiHelper::OnDrawInputField("arrivalPortalHeight_", arrivalPortalHeight_);
    LibCore::ImGuiHelper::OnDrawInputField("arrivalWalkStartBehind_", arrivalWalkStartBehind_);

    bool hasStageClear = clearEnemyKind_ >= 0 && clearStoryFlag_ >= 0;
    if (ImGui::Checkbox("stageClear", &hasStageClear))
    {
        clearEnemyKind_ = hasStageClear ? static_cast<int>(Npc::Enemy::EnemyKind::NormalBoss) : -1;
        clearStoryFlag_ = hasStageClear ? 0 : -1;
    }
    if (hasStageClear)
    {
        auto kind = static_cast<Npc::Enemy::EnemyKind>(clearEnemyKind_);
        LibCore::ImGuiHelper::OnDrawEnumField("clearEnemyKind_", kind, Npc::Enemy::ENEMY_KINDS, Npc::Enemy::ToString);
        clearEnemyKind_ = static_cast<int>(kind);

        auto flag = static_cast<Story::StoryFlag>(clearStoryFlag_);
        LibCore::ImGuiHelper::OnDrawEnumField("clearStoryFlag_", flag, Story::STORY_FLAGS, Story::ToString);
        clearStoryFlag_ = static_cast<int>(flag);
    }
    LibCore::ImGuiHelper::OnDrawInputField("arrivalWalkDistance_", arrivalWalkDistance_);
    LibCore::ImGuiHelper::OnDrawInputField("arrivalCameraStart_", arrivalCameraStart_);
    LibCore::ImGuiHelper::OnDrawInputField("arrivalCameraEnd_", arrivalCameraEnd_);
    LibCore::ImGuiHelper::OnDrawInputField("arrivalLookAtHeight_", arrivalLookAtHeight_);
    LibCore::ImGuiHelper::OnDrawInputField("arrivalOverview_msecs_", arrivalOverview_msecs_);
    LibCore::ImGuiHelper::OnDrawInputField("arrivalOverviewDescend_msecs_", arrivalOverviewDescend_msecs_);
    LibCore::ImGuiHelper::OnDrawInputField("arrivalOverviewStartCamera_", arrivalOverviewStartCamera_);
    LibCore::ImGuiHelper::OnDrawInputField("arrivalOverviewEndCamera_", arrivalOverviewEndCamera_);
    LibCore::ImGuiHelper::OnDrawInputField("arrivalIslandTitle_", arrivalIslandTitle_);
    LibCore::ImGuiHelper::OnDrawInputField("arrivalIslandSubtitle_", arrivalIslandSubtitle_);
    LibCore::ImGuiHelper::OnDrawInputField("arrivalTourShots_", arrivalTourShots_, [this]
    {
        if (ImGui::Button("Add Shot"))
            arrivalTourShots_.emplace_back();
    });
    LibCore::ImGuiHelper::OnDrawInputField("arrivalCaptionPrefab_", arrivalCaptionPrefab_);
    LibCore::ImGuiHelper::OnDrawInputField("heartsRoot_", heartsRoot_);
    LibCore::ImGuiHelper::OnDrawInputField("floatingRoot_", floatingRoot_);
    LibCore::ImGuiHelper::OnDrawInputField("endingCamera_", endingCamera_);
    LibCore::ImGuiHelper::OnDrawInputField("greenHeartTrail_", greenHeartTrail_);
    LibCore::ImGuiHelper::OnDrawInputField("lightHeartTrail_", lightHeartTrail_);
    LibCore::ImGuiHelper::OnDrawInputField("fireHeartTrail_", fireHeartTrail_);
    LibCore::ImGuiHelper::OnDrawInputField("heartBurst_", heartBurst_);
    LibCore::ImGuiHelper::OnDrawInputField("heartMoundCenterPos_", heartMoundCenterPos_);
    LibCore::ImGuiHelper::OnDrawInputField("endingDelay_secs_", endingDelay_secs_);
    LibCore::ImGuiHelper::OnDrawInputField("heartRise_secs_", heartRise_secs_);
    LibCore::ImGuiHelper::OnDrawInputField("heartFly_secs_", heartFly_secs_);
    LibCore::ImGuiHelper::OnDrawInputField("heartStagger_secs_", heartStagger_secs_);
    LibCore::ImGuiHelper::OnDrawInputField("endingHold_secs_", endingHold_secs_);
    LibCore::ImGuiHelper::OnDrawInputField("heartRiseHeight_", heartRiseHeight_);
    LibCore::ImGuiHelper::OnDrawInputField("heartFlyDistance_", heartFlyDistance_);
}

#pragma region SerializationMacro
NANAMI_REGISTER_TYPE(GameCore::Scene::DragonNestSceneContext, GameCore::Scene::SceneContextBase);
#pragma endregion
