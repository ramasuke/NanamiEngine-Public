#pragma once
#include <cstdint>
#include <optional>
#include <string>

#include <cereal/types/optional.hpp>
#include <cereal/types/string.hpp>
#include <glm/vec3.hpp>
#include <glm/gtc/quaternion.hpp>
#include <Engine/LibCore/cereal/glm/GlmHelper.h>
#include <Engine/Module/Guid/Guid.h>
#include <Engine/Module/Network/Rpc/Engine_Network_Rpc.h>
#include "Scripts/Core/Game/Damage/Physics/Game_Damage_PhysicsPower.h"
#include "Scripts/Core/Game/Scene/Main/Type/MainSceneType.h"

namespace GameCore::Network
{
    // NOTE: エンジン側の RpcType と被らないよう、ゲーム側は大きな番号から使う
    enum class ERpcType : uint32_t
    {
        WakeUpPlayer = 1'000'000,
        SyncAvatarState,

        // NOTE: 汎用演出RPC
        PlaySe,             
        PlayBgm,            
        SpawnPrefab,        
        SpawnMovingPrefab,  
        PurposeCamera,      
        ScenePurposeCamera, 
        Chat,               
        ChangeMainScene,    
        ShakeCamera,        
        SetStorm,           
        Lightning,          

        // NOTE: 敵固有
        AttackAreaFire,
        EnemyDeath,

        // NOTE: プレイヤー固有
        CastSpell,

        // NOTE: 設置物
        ChargePillarCollapse,

        // NOTE: 汎用演出RPC
        SpawnFollowingPrefab,
        ChargePillarTremble,

        // NOTE: プレイヤーの攻撃
        PlayerAttackDamage,
        DealDamageText,
        SpawnOrientedPrefab,

        // NOTE: 敵固有
        PlayAttackWarning,
        EnemyLeave,

        // NOTE: 骸竜の砂嵐と光の心臓
        BossSandstorm,
        StormHeartShaken,

        // NOTE: 演出中の操作ロック
        PlayerControlLock,

        // NOTE: 敵固有
        EnemyHealth,
        ShowBossHealthGauge,

        // NOTE: 汎用演出RPC
        FadeBgm,
    };

    using WakeUpPlayerRpc    = NanamiEngine::Module::Network::RpcDef<ERpcType::WakeUpPlayer>;
    using SyncAvatarStateRpc = NanamiEngine::Module::Network::RpcDef<ERpcType::SyncAvatarState, uint8_t>;

    using PlaySeRpc             = NanamiEngine::Module::Network::RpcDef<ERpcType::PlaySe, Guid, glm::vec3>;
    using PlayBgmRpc            = NanamiEngine::Module::Network::RpcDef<ERpcType::PlayBgm, Guid>;
    using SpawnPrefabRpc        = NanamiEngine::Module::Network::RpcDef<ERpcType::SpawnPrefab, Guid, glm::vec3, float>;
    using SpawnMovingPrefabRpc  = NanamiEngine::Module::Network::RpcDef<ERpcType::SpawnMovingPrefab, Guid, glm::vec3, glm::quat, glm::vec3, float, bool, Damage::PhysicsPower>;
    // NOTE: 送り先の NetworkGameObject に付いて行くプレハブ
    using SpawnFollowingPrefabRpc = NanamiEngine::Module::Network::RpcDef<ERpcType::SpawnFollowingPrefab, Guid>;
    using PurposeCameraRpc      = NanamiEngine::Module::Network::RpcDef<ERpcType::PurposeCamera, std::string, int>;
    using ScenePurposeCameraRpc = NanamiEngine::Module::Network::RpcDef<ERpcType::ScenePurposeCamera, Guid, int>;
    using ChatRpc               = NanamiEngine::Module::Network::RpcDef<ERpcType::Chat, std::string, Guid>;
    // NOTE: 行き先と、ステージを踏破して戻るか
    using ChangeMainSceneRpc    = NanamiEngine::Module::Network::RpcDef<ERpcType::ChangeMainScene, Scene::Main::SceneType, bool>;
    using ShakeCameraRpc        = NanamiEngine::Module::Network::RpcDef<ERpcType::ShakeCamera, float, float>;
    using SetStormRpc           = NanamiEngine::Module::Network::RpcDef<ERpcType::SetStorm, float, float>;
    using LightningRpc          = NanamiEngine::Module::Network::RpcDef<ERpcType::Lightning, float, float>;

    using AttackAreaFireRpc     = NanamiEngine::Module::Network::RpcDef<ERpcType::AttackAreaFire, Damage::PhysicsPower>;
    using EnemyDeathRpc         = NanamiEngine::Module::Network::RpcDef<ERpcType::EnemyDeath>;
    // NOTE: 倒されずに狩り場から去った敵。記録帳には付けずに消す
    using EnemyLeaveRpc         = NanamiEngine::Module::Network::RpcDef<ERpcType::EnemyLeave>;

    // NOTE: 魔法の guid と、撃った画面で決めた MagicCastTarget
    using CastSpellRpc          = NanamiEngine::Module::Network::RpcDef<ERpcType::CastSpell, Guid, glm::vec3, glm::quat, glm::vec3, float>;

    // NOTE: シーンに置かれた設置物は NetworkObjectId を持たないので、送り手の NetworkObjectId 宛てに送って位置で特定する
    // NOTE: 倒れた柱の位置と倒れる向き
    using ChargePillarCollapseRpc = NanamiEngine::Module::Network::RpcDef<ERpcType::ChargePillarCollapse, glm::vec3, glm::vec3>;
    // NOTE: 揺らす中心と半径
    using ChargePillarTrembleRpc  = NanamiEngine::Module::Network::RpcDef<ERpcType::ChargePillarTremble, glm::vec3, float>;

    // NOTE: 敵はホストの所有物なので、他のピアの攻撃は被弾した対象の持ち主へダメージを頼む
    // NOTE: 攻撃者の NetworkObjectId と威力
    using PlayerAttackDamageRpc  = NanamiEngine::Module::Network::RpcDef<ERpcType::PlayerAttackDamage, NanamiEngine::Core::Network::NetworkObjectId, Damage::PhysicsPower>;
    // NOTE: ダメージ表記のプレハブ guid と位置と値
    using DealDamageTextRpc      = NanamiEngine::Module::Network::RpcDef<ERpcType::DealDamageText, Guid, glm::vec3, Damage::DamageAmount>;
    // NOTE: プレハブ guid と位置、向きと拡大率。向きと拡大率が無ければプレハブのまま
    using SpawnOrientedPrefabRpc = NanamiEngine::Module::Network::RpcDef<ERpcType::SpawnOrientedPrefab, Guid, glm::vec3, std::optional<glm::quat>, std::optional<float>>;
    // NOTE: 送り先の敵のボーンに出す攻撃予兆。IEnemyWarningEffectProvider の guid とボーン名、ボーン空間のオフセット
    using PlayAttackWarningRpc = NanamiEngine::Module::Network::RpcDef<ERpcType::PlayAttackWarning, Guid, std::string, glm::vec3>;

    // NOTE: どちらも骸竜の NetworkObjectId 宛て。砂嵐はホストから全員へ、心臓はクライアントからホストへ
    // NOTE: 骸竜が呼んだ砂嵐を始めるか止めるかと、止めたのが心臓の揺らぎか
    using BossSandstormRpc    = NanamiEngine::Module::Network::RpcDef<ERpcType::BossSandstorm, bool, bool>;
    using StormHeartShakenRpc = NanamiEngine::Module::Network::RpcDef<ERpcType::StormHeartShaken>;

    // NOTE: 演出中に各ピアの Owner の操作を止めるか戻すか。敵の NetworkObjectId 宛て
    using PlayerControlLockRpc = NanamiEngine::Module::Network::RpcDef<ERpcType::PlayerControlLock, bool>;

    // NOTE: SyncParam による敵の HP 同期が届かないので、ホストが減った HP を敵の NetworkObjectId 宛てに全ピアへ送る
    // NOTE: ホストでの現在 HP
    using EnemyHealthRpc = NanamiEngine::Module::Network::RpcDef<ERpcType::EnemyHealth, int>;

    // NOTE: ボスHPゲージの表示開始。ボスの NetworkObjectId 宛て
    using ShowBossHealthGaugeRpc = NanamiEngine::Module::Network::RpcDef<ERpcType::ShowBossHealthGauge>;

    // NOTE: 次に流す BGM、今の BGM を下げる秒数、次の BGM を上げる秒数。次の BGM が無ければ無音にするだけ
    using FadeBgmRpc = NanamiEngine::Module::Network::RpcDef<ERpcType::FadeBgm, std::optional<Guid>, float, float>;
}
