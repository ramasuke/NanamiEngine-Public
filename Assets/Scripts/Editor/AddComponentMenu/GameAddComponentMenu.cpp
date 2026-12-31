#include "Engine/Module/GameObject/ComponentGroup/AddComponenet/AddComponent.h"
#include "Scripts/Core/Game/Game.h"
#include "Scripts/Core/Game/Npc/Enemy/AttackArea/Enemy_AttackArea.h"
#include "Scripts/Core/Game/Npc/Enemy/Content/SampleEnemy/SampleEnemy.h"
#include "Scripts/Core/Game/PlayerAvatar/SwordMan/Status/Presenter/PlayerAvatar_SwordMan_StatusPresenter.h"
#include "Scripts/Core/Game/PlayerAvatar/MagicCaster/Status/Presenter/PlayerAvatar_MagicCaster_StatusPresenter.h"
#include "Scripts/Core/Game/Scene/Main/Content/FirstTouchDownMainIsLand/Context/FirstTouchDownMainIsLandSceneContext.h"
#include "Scripts/Core/Game/Scene/Main/Content/GrassLand/Context/GrassLandSceneContext.h"
#include "Scripts/Core/Game/Scene/Main/Content/DrySand/Context/DrySandSceneContext.h"
#include "Scripts/Core/Game/Scene/Main/Content/DragonNest/Context/DragonNestSceneContext.h"
#include "Scripts/Core/Game/Scene/Main/Content/MainIslandScene/Context/MainIsLandSceneContext.h"
#include "Scripts/Core/Game/Scene/Main/Content/Title/Context/TitleSceneContext.h"
#include "Scripts/Core/Game/Scene/Sub/Content/ChattingUI/Context/ChattingUISceneContext.h"
#include "Scripts/Core/Game/Scene/Sub/Content/OtherPlayerStatusUI/Context/OtherPlayerStatusUiSceneContext.h"
#include "Scripts/Core/Game/Scene/Sub/Content/StageReturnUI/Context/StageReturnUiSceneContext.h"
#include "Scripts/GamePlay/Network/Game_CustomNetworkRunner.h"
#include "Scripts/GamePlay/Npc/Enemy/FirstEventDragon/GamePlay_Enemy_FirstEventDragon.h"
#include "Scripts/GamePlay/Npc/Enemy/FirstEventDragon/GamePlay_Enemy_AncientDragon.h"
#include "Scripts/GamePlay/Npc/Enemy/Hyena/GamePlay_Enemy_Hyena.h"
#include "Scripts/GamePlay/Npc/Enemy/NetworkBehaviourTree/GamePlay_NetworkBehaviourTree.h"
#include "Scripts/GamePlay/Npc/Enemy/Projectile/GamePlay_Enemy_ProjectileAttackArea.h"
#include "Scripts/GamePlay/Npc/Enemy/TrainingDummy/TrainingDummy.h"
#include "Scripts/GamePlay/Npc/Enemy/Tyrannosaurus/GamePlay_Enemy_Tyrannosaurus.h"
#include "Scripts/GamePlay/Npc/Enemy/Desert/GamePlay_Enemy_DesertScorpion.h"
#include "Scripts/GamePlay/Npc/Enemy/Desert/GamePlay_Enemy_SandWorm.h"
#include "Scripts/GamePlay/Npc/Enemy/Desert/GamePlay_Enemy_SkeletonDragon.h"
#include "Scripts/GamePlay/Npc/Friendly/FriendlyNpc.h"
#include "Scripts/GamePlay/Npc/Friendly/Reaction/FriendlyNpcReaction.h"
#include "Scripts/GamePlay/Magic/Component/GamePlay_MagicBlast.h"
#include "Scripts/GamePlay/Magic/Component/GamePlay_MagicChannel.h"
#include "Scripts/GamePlay/Magic/Component/GamePlay_MagicPlacement.h"
#include "Scripts/GamePlay/Magic/Component/GamePlay_MagicProjectile.h"
#include "Scripts/GamePlay/PlayerAvatar/Bullet/PlayerAvatar_Bullet_CannonBullet.h"
#include "Scripts/GamePlay/PlayerAvatar/InteractableArea/InteractableArea.h"
#include "Scripts/GamePlay/PlayerAvatar/HitShakeReceiver/PlayerHitShakeReceiver.h"
#include "Scripts/GamePlay/PlayerAvatar/LockOnDetectionArea/LockOnDetectionArea.h"
#include "Scripts/GamePlay/PlayerAvatar/SwordMan/SwordManAvatar.h"
#include "Scripts/GamePlay/Prop/AirShip/Prop_AirShip.h"
#include "Scripts/GamePlay/Prop/AirShip/Prop_AirShipWingFlap.h"
#include "Scripts/GamePlay/Prop/ConditionalObject/Prop_ConditionalObject.h"
#include "Scripts/GamePlay/Prop/RestorationGate/Prop_RestorationGate.h"
#include "Scripts/GamePlay/Prop/FloatingStone/Prop_FloatingStone.h"
#include "Scripts/GamePlay/Prop/ReturningIsland/Prop_ReturningIsland.h"
#include "Scripts/GamePlay/Prop/Canon/Prop_Canon.h"
#include "Scripts/GamePlay/Prop/DestructibleObject/DestructibleObject.h"
#include "Scripts/GamePlay/Prop/Grass/Grassable.h"
#include "Scripts/GamePlay/Prop/Grass/GrassRenderer.h"
#include "Scripts/GamePlay/Prop/IslandPedestial/Prop_IslandPedestial.h"
#include "Scripts/GamePlay/Prop/Tree/TreeLeafSway.h"
#include "Scripts/GamePlay/Weather/WindZone.h"
#include "Scripts/GamePlay/Weather/Sandstorm.h"
#include "Scripts/GamePlay/Sound/SoundPlayer.h"
#include "Scripts/GamePlay/Sound/SpawnSound.h"
#include "Scripts/GamePlay/Sound/Sample/BgmPlayer.h"
#include "Scripts/GamePlay/Ui/ActionInstructTutorial/SwordMan/Ui_SwordMan_ActionInstructTutorial.h"
#include "Scripts/GamePlay/Ui/BillBoardNpcChatIcon/BillBoardNpcChatIcon.h"
#include "Scripts/GamePlay/Ui/BillBoardNpcChatIcon/Motion/ChatIconChattableMotion.h"
#include "Scripts/GamePlay/Ui/BillBoardNpcChatIcon/Motion/ChatIconChattingMotion.h"
#include "Scripts/GamePlay/Ui/BillBoardNpcChatIcon/Motion/ChatIconSurpriseMotion.h"
#include "Scripts/GamePlay/Ui/DealDamageTextBillBoard/UI_DealDamageTextBillBoard.h"
#include "Scripts/GamePlay/Ui/GaugeEffects/Ui_GaugeEffects.h"
#include "Scripts/GamePlay/Ui/NpcChatting/Ui_NpcChatting.h"
#include "Scripts/GamePlay/Ui/Sample/UI_SampleTitleLogo.h"
#include "Scripts/GamePlay/Ui/SampleTitleSceneUI/UI_SampleTitleSceneUI.h"
#include "Scripts/GamePlay/Ui/SpellPalette/Ui_SpellPalette.h"
#include "Scripts/GamePlay/Ui/SpellPalette/Ui_SpellSlot.h"
#include "Scripts/GamePlay/Ui/Loading/Hint/Ui_LoadingHintCard.h"
#include "Scripts/GamePlay/Ui/Loading/Map/Ui_LoadingRouteMap.h"
#include "Scripts/GamePlay/Ui/Loading/Ui_LoadingScreen.h"
#include "Scripts/GamePlay/Ui/StageSelect/Difficulty/StageDifficultyPips.h"
#include "Scripts/GamePlay/Ui/StageSelect/MapMarker/StageMapMarker.h"
#include "Scripts/GamePlay/Ui/StageSelect/Presenter/StageSelectPresenter.h"
#include "Scripts/GamePlay/Ui/StageSelect/Stage/Ui_StageSelect_StageUI.h"
#include "Scripts/GamePlay/Ui/StageSelect/UI_StageSelect.h"
#include "Scripts/Core/Game/PlayerAvatar/AttackArea/PlayerAvatarAttackArea.h"
#include "Scripts/GamePlay/Ui/CharacterSelect/UI_CharacterSelect.h"
#include "Scripts/GamePlay/Ui/CharacterSelect/Row/Ui_CharacterSelect_Row.h"
#include "Scripts/GamePlay/Ui/CharacterSelect/Presenter/CharacterSelectPresenter.h"
#include "Scripts/GamePlay/Ui/GameOver/Ui_GameOverButton.h"
#include "Scripts/GamePlay/Ui/GameOver/Ui_GameOverScreen.h"
#include "Scripts/GamePlay/Ui/GameOver/DeathCamera/GameOverDeathCamera.h"
#include "Scripts/GamePlay/Ui/GameOver/Presenter/GameOverPresenter.h"
#include "Scripts/GamePlay/Ui/StageReturn/Ui_StageReturnNotice.h"
#include "Scripts/GamePlay/Ui/StageReturn/Presenter/StageReturnPresenter.h"
#include "Scripts/GamePlay/Prop/CharacterPodium/Prop_CharacterPodium.h"
#include "Scripts/GamePlay/Prop/EventNoticeBoard/Prop_EventNoticeBoard.h"
#include "Scripts/GamePlay/Prop/HerbPatch/Prop_HerbPatch.h"
#include "Scripts/GamePlay/Prop/ChargeStuckObstacle/GamePlay_ChargeStuckObstacle.h"
#include "Scripts/GamePlay/Prop/TreasureChest/Prop_TreasureChest.h"
#include "Scripts/GamePlay/Prop/ChargeBreakPillar/GamePlay_ChargeBreakPillar.h"
#include "Scripts/GamePlay/Prop/Tumbleweed/GamePlay_Tumbleweed.h"
#include "Scripts/GamePlay/Prop/StormHeart/GamePlay_StormHeart.h"
#include "Scripts/GamePlay/Prop/FloatingDrift/GamePlay_FloatingDrift.h"
#include "Scripts/GamePlay/Ui/EventBoard/UI_EventBoard.h"
#include "Scripts/GamePlay/Ui/EventBoard/Row/Ui_EventBoard_Row.h"
#include "Scripts/GamePlay/Ui/EventBoard/Presenter/EventBoardPresenter.h"
#include "Scripts/GamePlay/Ui/Shop/UI_Shop.h"
#include "Scripts/GamePlay/Ui/Shop/Row/Ui_ShopRow.h"
#include "Scripts/GamePlay/Ui/Shop/Receipt/Ui_ShopReceipt.h"
#include "Scripts/GamePlay/Ui/Shop/Presenter/ShopPresenter.h"
#include "Scripts/GamePlay/Prop/MerchantStall/Prop_MerchantStall.h"

// NOTE: unity build での名前衝突を避けるため無名名前空間にしない
namespace Editor::AddComponentMenu
{
    using NanamiEngine::Module::GameObject::AddComponent;
    using ComponentPtr = std::shared_ptr<NanamiEngine::Module::Component::ComponentBase>;

    void OnDrawGameCoreGui(ComponentPtr& addComponent)
    {
        if (ImGui::TreeNode("GameCore"))
        {
            AddComponent::OnDrawTryAddComponentGui<GameCore::Game>(addComponent);
            if (ImGui::TreeNode("Scene"))
            {
                if (ImGui::TreeNode("Main"))
                {
                    AddComponent::OnDrawTryAddComponentGui<GameCore::Scene::TitleSceneContext>(addComponent);
                    AddComponent::OnDrawTryAddComponentGui<GameCore::Scene::FirstTouchDownMainIsLandSceneContext>(addComponent);
                    AddComponent::OnDrawTryAddComponentGui<GameCore::Scene::MainIslandSceneContext>(addComponent);
                    AddComponent::OnDrawTryAddComponentGui<GameCore::Scene::GrassLandSceneContext>(addComponent);
                    AddComponent::OnDrawTryAddComponentGui<GameCore::Scene::DrySandSceneContext>(addComponent);
                    AddComponent::OnDrawTryAddComponentGui<GameCore::Scene::DragonNestSceneContext>(addComponent);
                    ImGui::TreePop();
                    ImGui::Spacing();
                }
                if (ImGui::TreeNode("Sub"))
                {
                    AddComponent::OnDrawTryAddComponentGui<GameCore::Scene::Sub::ChattingUISceneContext>(addComponent);
                    AddComponent::OnDrawTryAddComponentGui<GameCore::Scene::Sub::OtherPlayerStatusUiSceneContext>(addComponent);
                    AddComponent::OnDrawTryAddComponentGui<GameCore::Scene::Sub::StageReturnUiSceneContext>(addComponent);
                    ImGui::TreePop();
                    ImGui::Spacing();
                }
                ImGui::TreePop();
                ImGui::Spacing();
            }
            ImGui::TreePop();
            ImGui::Spacing();
        }
    }

    void OnDrawGamePlayGui(ComponentPtr& addComponent)
    {
        if (ImGui::TreeNode("GamePlay"))
        {
            if (ImGui::TreeNode("Network"))
            {
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Network::CustomNetworkRunner>(addComponent);
                ImGui::TreePop();
                ImGui::Spacing();
            }
            
            if (ImGui::TreeNode("UI"))
            {
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Ui::NpcChatting         >(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Ui::BillBoardNpcChatIcon>(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Ui::ChatIconChattableMotion>(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Ui::ChatIconChattingMotion>(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Ui::ChatIconSurpriseMotion>(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Ui::SampleTitleLogo >(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Ui::PlayerStatus    >(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Ui::GaugeEffects    >(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Ui::SampleTitleScene>(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Ui::SwordManActionInstructTutorial>(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Ui::StageSelectUi>(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Ui::StageSelectStageUi>(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Ui::StageSelectPresenter>(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Ui::StageMapMarker>(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Ui::StageDifficultyPips>(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Ui::CharacterSelectUi>(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Ui::CharacterSelectRow>(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Ui::CharacterSelectPresenter>(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Ui::EventBoardUi>(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Ui::EventBoardRow>(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Ui::EventBoardPresenter>(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Ui::ShopUi>(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Ui::ShopRow>(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Ui::ShopReceipt>(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Ui::ShopPresenter>(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Ui::StageReturnNoticeUi>(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Ui::StageReturnPresenter>(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Ui::LoadingScreenUi>(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Ui::LoadingHintCard>(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Ui::LoadingRouteMap>(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Ui::GameOverScreenUi>(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Ui::GameOverButton>(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Ui::GameOverPresenter>(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Ui::GameOverDeathCamera>(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Ui::DealDamageTextBillBoard>(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Ui::SpellPalette>(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Ui::SpellSlot>(addComponent);
                ImGui::TreePop();
                ImGui::Spacing();
            }
            if (ImGui::TreeNode("PlayerAvatar"))
            {
                if (ImGui::TreeNode("Swordman"))
                {
                    AddComponent::OnDrawTryAddComponentGui<GamePlay::PlayerAvatar::SwordMan::SwordManAvatar           >(addComponent);
                    AddComponent::OnDrawTryAddComponentGui<GameCore::PlayerAvatar::SwordMan::SwordManAvatarCameraGroup>(addComponent);
                    ImGui::TreePop();
                    ImGui::Spacing();    
                }
                AddComponent::OnDrawTryAddComponentGui<GamePlay::PlayerAvatar::InteractableArea>(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GameCore::PlayerAvatar::PlayerAttackArea   >(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::PlayerAvatar::LockOnDetectionArea>(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::PlayerAvatar::PlayerHitShakeReceiver>(addComponent);
                if (ImGui::TreeNode("Bullet"))
                {
                    AddComponent::OnDrawTryAddComponentGui<GamePlay::PlayerAvatar::Bullet::CannonBullet>(addComponent);
                    ImGui::TreePop();
                    ImGui::Spacing();
                }
                if (ImGui::TreeNode("Magic"))
                {
                    AddComponent::OnDrawTryAddComponentGui<GamePlay::Magic::MagicProjectile>(addComponent);
                    AddComponent::OnDrawTryAddComponentGui<GamePlay::Magic::MagicBlast     >(addComponent);
                    AddComponent::OnDrawTryAddComponentGui<GamePlay::Magic::MagicPlacement >(addComponent);
                    AddComponent::OnDrawTryAddComponentGui<GamePlay::Magic::MagicChannel   >(addComponent);
                    ImGui::TreePop();
                    ImGui::Spacing();
                }

                if (ImGui::TreeNode("MagicCaster"))
                {
                    AddComponent::OnDrawTryAddComponentGui<GamePlay::PlayerAvatar::MagicCaster::StatusPresenter>(addComponent);
                    ImGui::TreePop();
                    ImGui::Spacing();
                }
                if (ImGui::TreeNode("OtherPlayer"))
                {
                    AddComponent::OnDrawTryAddComponentGui<GamePlay::PlayerAvatar::SwordMan::StatusPresenter>(addComponent);
                    ImGui::TreePop();
                    ImGui::Spacing();
                }
                ImGui::TreePop();
                ImGui::Spacing();
            }
            if (ImGui::TreeNode("Npc"))
            {
                if (ImGui::TreeNode("Friendly"))
                {
                    AddComponent::OnDrawTryAddComponentGui<GamePlay::Npc::Friendly::FriendlyNpc>(addComponent);
                    AddComponent::OnDrawTryAddComponentGui<GamePlay::Npc::Friendly::FriendlyNpcReaction>(addComponent);
                    ImGui::TreePop();
                    ImGui::Spacing();
                }
                if (ImGui::TreeNode("Enemy"))
                {
                    AddComponent::OnDrawTryAddComponentGui<GameCore::Npc::Enemy::SampleEnemy>(addComponent);
                    AddComponent::OnDrawTryAddComponentGui<GamePlay::Npc::Enemy::TrainingDummy>(addComponent);
                    AddComponent::OnDrawTryAddComponentGui<GamePlay::Npc::Enemy::FirstEventDragon>(addComponent);
                    AddComponent::OnDrawTryAddComponentGui<GamePlay::Npc::Enemy::Hyena>(addComponent);
                    AddComponent::OnDrawTryAddComponentGui<GamePlay::Npc::Enemy::Tyrannosaurus>(addComponent);
                    AddComponent::OnDrawTryAddComponentGui<GamePlay::Npc::Enemy::DesertScorpion>(addComponent);
                    AddComponent::OnDrawTryAddComponentGui<GamePlay::Npc::Enemy::SandWorm>(addComponent);
                    AddComponent::OnDrawTryAddComponentGui<GamePlay::Npc::Enemy::SkeletonDragon>(addComponent);
                    AddComponent::OnDrawTryAddComponentGui<GamePlay::Npc::Enemy::AncientDragon>(addComponent);
                    AddComponent::OnDrawTryAddComponentGui<GamePlay::Npc::Enemy::NetworkBehaviourTree>(addComponent);
                    if (ImGui::TreeNode("Attack"))
                    {
                        AddComponent::OnDrawTryAddComponentGui<GamePlay::Npc::Enemy::AttackProjectile>(addComponent);
                        AddComponent::OnDrawTryAddComponentGui<GameCore::Npc::Enemy::AttackArea>(addComponent);
                        ImGui::TreePop();
                        ImGui::Spacing();
                    }
                    ImGui::TreePop();
                    ImGui::Spacing();
                }
                ImGui::TreePop();
                ImGui::Spacing();
            }

            if (ImGui::TreeNode("Prop"))
            {
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Prop::AirShip        >(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Prop::AirShipWingFlap>(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Prop::Canon          >(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Prop::IslandPedestial>(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Prop::CharacterPodium>(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Prop::MerchantStall>(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Prop::EventNoticeBoard>(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Prop::HerbPatch>(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Prop::RestorationGate>(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Prop::ConditionalObject>(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Prop::FloatingStone>(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Prop::ReturningIsland>(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Prop::TreasureChest>(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Prop::DestructibleObject>(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Prop::ChargeStuckObstacle>(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Prop::ChargeBreakPillar>(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Prop::Tumbleweed>(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Prop::StormHeart>(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Prop::FloatingDrift>(addComponent);
                if (ImGui::TreeNode("Grass"))
                {
                    AddComponent::OnDrawTryAddComponentGui<GamePlay::Prop::Grassable    >(addComponent);
                    AddComponent::OnDrawTryAddComponentGui<GamePlay::Prop::GrassRenderer>(addComponent);
                    ImGui::TreePop();
                    ImGui::Spacing();
                }
                ImGui::TreePop();
                ImGui::Spacing();
            }
            if (ImGui::TreeNode("Shader"))
            {
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Prop::TreeLeafSway        >(addComponent);
                ImGui::TreePop();
                ImGui::Spacing();
            }
            if (ImGui::TreeNode("Environment"))
            {
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Weather::WindZone>(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Weather::Sandstorm>(addComponent);
                ImGui::TreePop();
                ImGui::Spacing();
            }
            if (ImGui::TreeNode("Sound"))
            {
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Sound::SoundPlayer>(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Sound::BgmPlayObject>(addComponent);
                AddComponent::OnDrawTryAddComponentGui<GamePlay::Sound::SpawnSound>(addComponent);
                ImGui::TreePop();
                ImGui::Spacing();
            }
            ImGui::TreePop();
            ImGui::Spacing();
        }
    }

    void OnDrawGameMenuGui(ComponentPtr& addComponent)
    {
        OnDrawGameCoreGui(addComponent);
        OnDrawGamePlayGui(addComponent);
    }

    const bool registered = AddComponent::RegisterMenu(&OnDrawGameMenuGui);
}
