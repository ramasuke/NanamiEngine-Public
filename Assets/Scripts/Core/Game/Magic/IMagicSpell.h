#pragma once
#include <memory>
#include <string>

#include "MagicCastMotion.h"
#include "MagicCastTarget.h"
#include <Engine/Module/Guid/Guid.h>
#include "Scripts/Core/Game/StatusParameter/Mana/Mana.h"

namespace NanamiEngine::Module::Asset
{
    class SpriteFile;
    class SoundFile;
    class PrefabGameObjectFile;
}

namespace GameCore::Magic
{
    class IMagicCaster;

    // NOTE: 魔法1つ分。使う側はこれだけを見て、中で何が起きるかは知らない
    class IMagicSpell
    {
    public:
        virtual ~IMagicSpell() = default;
        [[nodiscard]] virtual const std::string&                 DisplayName           () const = 0;
        [[nodiscard]] virtual std::shared_ptr<NanamiEngine::Module::Asset::SpriteFile> IconSprite            () const = 0;
        [[nodiscard]] virtual std::shared_ptr<NanamiEngine::Module::Asset::SoundFile>  CastSound             () const = 0;
        [[nodiscard]] virtual StatusParameter::Mana                              ManaCost              () const = 0;
        [[nodiscard]] virtual float                              Cooldown_secs         () const = 0;
        // NOTE: Cast State に入ってから撃つまでの秒数
        [[nodiscard]] virtual float                              CastFireTime_secs     () const = 0;
        // NOTE: Cast State 全体の長さ
        [[nodiscard]] virtual float                              CastTotalDuration_secs() const = 0;
        [[nodiscard]] virtual MagicCastMotion                    CastMotion            () const = 0;
        // NOTE: Cast State の頭から撃ち手の足元に出す演出。無ければ nullptr
        [[nodiscard]] virtual std::shared_ptr<NanamiEngine::Module::Asset::PrefabGameObjectFile> CastEffectPrefab() const = 0;
        [[nodiscard]] virtual const Guid&                        SpellGuid             () const = 0;
        [[nodiscard]] virtual MagicCastTarget Aim(const IMagicCaster& caster) const = 0;
        virtual void Execute(const IMagicCaster& caster, const MagicCastTarget& target) const = 0;
    };
}
