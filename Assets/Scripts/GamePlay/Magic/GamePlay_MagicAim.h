#pragma once
#include <memory>

#include <glm/vec3.hpp>
#include <glm/gtc/quaternion.hpp>
#include "Scripts/Core/Game/Damage/Physics/Game_Damage_PhysicsPower.h"

namespace NanamiEngine::Module::GameObject
{
    class IGameObject;
}

namespace NanamiEngine::Module::Asset
{
    class PrefabGameObjectFile;
}

namespace GameCore::Magic
{
    class IMagicCaster;
}

namespace GamePlay::Magic
{
    // NOTE: 撃ち手の水平な正面
    [[nodiscard]] glm::vec3 CasterForward(const GameCore::Magic::IMagicCaster& caster);
    // NOTE: ロックオン中は対象の重心、していなければ撃ち手の正面 range 先
    [[nodiscard]] glm::vec3 AimPoint(const GameCore::Magic::IMagicCaster& caster, float range);
    // NOTE: point の少し上から真下へ地面を探す。見つからなければ point のまま
    [[nodiscard]] glm::vec3 ProjectToGround(const glm::vec3& point);
    // NOTE: -Z を from から to へ向ける回転。向きが決まらなければ fallback
    [[nodiscard]] glm::quat LookRotation(const glm::vec3& from, const glm::vec3& to, const glm::quat& fallback);
    [[nodiscard]] GameCore::Damage::PhysicsPower ScaledPower(GameCore::Damage::PhysicsPower base, float rate);
    // NOTE: 対象をこの画面が持っているか。持っていない画面はダメージや回復を入れない
    [[nodiscard]] bool IsSpellApplicableTarget(NanamiEngine::Module::GameObject::IGameObject& targetObject);
    // NOTE: hitObject の持ち主に魔法のダメージを入れる。持ち主をこの画面が持っていなければ何もしない
    void ApplySpellDamage(NanamiEngine::Module::GameObject::IGameObject& from,
                          const std::shared_ptr<NanamiEngine::Module::GameObject::IGameObject>& hitObject,
                          GameCore::Damage::PhysicsPower power);
    // NOTE: 撃ち手の画面でだけ、hitObject の持ち主にダメージ表記を出す。ダメージを入れる画面とは限らない
    void ShowSpellDamageText(const std::weak_ptr<NanamiEngine::Module::GameObject::IGameObject>& caster,
                             const std::shared_ptr<NanamiEngine::Module::GameObject::IGameObject>& hitObject,
                             GameCore::Damage::PhysicsPower power,
                             const glm::vec3& position);
    // NOTE: 表記のプレハブを撃ち手から取らずに prefab を使う版
    void ShowSpellDamageText(const std::weak_ptr<NanamiEngine::Module::GameObject::IGameObject>& caster,
                             const std::shared_ptr<NanamiEngine::Module::GameObject::IGameObject>& hitObject,
                             GameCore::Damage::PhysicsPower power,
                             const glm::vec3& position,
                             NanamiEngine::Module::Asset::PrefabGameObjectFile& prefab);
    // NOTE: 撃ち手の画面でだけ、hitObject の持ち主が敵ならカメラを揺らす。揺れは重なるので、揺らしたかを返す
    bool ShakeOnSpellHit(const std::weak_ptr<NanamiEngine::Module::GameObject::IGameObject>& caster,
                         const std::shared_ptr<NanamiEngine::Module::GameObject::IGameObject>& hitObject,
                         float intensity,
                         float duration_secs);
    // NOTE: 部位のコライダーの重心。コライダーがなければ Transform の位置
    [[nodiscard]] glm::vec3 HitPartPosition(NanamiEngine::Module::GameObject::IGameObject& part);
}
