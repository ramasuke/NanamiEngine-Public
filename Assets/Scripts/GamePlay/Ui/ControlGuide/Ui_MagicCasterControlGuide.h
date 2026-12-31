#pragma once
#include <array>
#include <memory>
#include <string>
#include "Ui_ControlGuide.h"
#include <Engine/Core/Object/Field/Field.h>
#include <Engine/Module/Asset/Sprite/SpriteFile.h>
#include <Engine/Module/Component/ComponentBase.h>
#include "Scripts/Core/Game/PlayerAvatar/InputAction/PlayerAvatarInputDevice.h"
#include "Scripts/Core/Game/PlayerAvatar/MagicCaster/State/Transition/MagicCasterAvatarStateTransition.h"

namespace GamePlay::PlayerAvatar::MagicCaster
{
    class MagicCasterAvatar;
}

namespace GamePlay::Ui
{
    // NOTE: State が宣言する遷移と操作から、どの行に何を出すかを決める。魔法の枠はスペルパレットが出す
    class MagicCasterControlGuide final : public NanamiEngine::Module::Component::ComponentBase,
                                          public NanamiEngine::Module::LifeCycleCallback::IUpdatable
    {
    public:
        void Initialize(const std::weak_ptr<GamePlay::PlayerAvatar::MagicCaster::MagicCasterAvatar>& magicCasterAvatar);

    private:
        // NOTE: State が宣言する遷移と操作を、ガイドの行へ振り分ける
        class RequestCollector;

        // NOTE: 押す操作そのもの。実際に出す絵は接続中の入力機器で選ぶ
        enum class Glyph : std::uint8_t
        {
            Move,
            Cast,
            Run,
            Jump,
            LockOn,
            Interact,
        };

        enum class Label : std::uint8_t
        {
            Move,
            Cast,
            Run,
            Jump,
            LockOn,
            LockOnRelease,
            Chat,
            Open,
            Gather,
            Read,
            Board,
        };

        // NOTE: 下から並ぶ順。行はこの順に生成する
        enum class Row : std::uint8_t
        {
            Move,
            Cast,
            Run,
            Jump,
            LockOn,
            Interact,
            Count,
        };

        struct RowRequest
        {
            bool  isShown  = false;
            bool  isUsable = false;
            Glyph glyph    = Glyph::Move;
            Label label    = Label::Move;
        };

        using RowRequests = std::array<RowRequest, static_cast<std::size_t>(Row::Count)>;

        void OnUpdate() override;

        // NOTE: 調べる行の文言を、いちばん近い対象に合わせる
        void ApplyInteractLabel(const std::shared_ptr<GamePlay::PlayerAvatar::MagicCaster::MagicCasterAvatar>& magicCasterAvatar);

        [[nodiscard]] std::shared_ptr<NanamiEngine::Module::Asset::SpriteFile> GlyphSprite(Glyph glyph) const;
        [[nodiscard]] const std::string& LabelText(Label label) const;

        [[serialize(0)]] FIELD(Ui::ControlGuide) controlGuide_;

        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::SpriteFile) keyMoveSprite_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::SpriteFile) keyCastSprite_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::SpriteFile) keyRunSprite_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::SpriteFile) keyJumpSprite_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::SpriteFile) keyLockOnSprite_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::SpriteFile) keyInteractSprite_;

        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::SpriteFile) padMoveSprite_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::SpriteFile) padCastSprite_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::SpriteFile) padRunSprite_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::SpriteFile) padJumpSprite_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::SpriteFile) padLockOnSprite_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::SpriteFile) padInteractSprite_;

        [[serialize(0)]] std::string moveLabel_;
        [[serialize(0)]] std::string castLabel_;
        [[serialize(0)]] std::string runLabel_;
        [[serialize(0)]] std::string jumpLabel_;
        [[serialize(0)]] std::string lockOnLabel_;
        [[serialize(0)]] std::string lockOnReleaseLabel_;
        [[serialize(0)]] std::string chatLabel_;
        [[serialize(1)]] std::string openLabel_;
        [[serialize(1)]] std::string gatherLabel_;
        [[serialize(1)]] std::string readLabel_;
        [[serialize(1)]] std::string boardLabel_;

        std::weak_ptr<GamePlay::PlayerAvatar::MagicCaster::MagicCasterAvatar> magicCasterAvatar_;
        RowRequests requests_{};
        GameCore::PlayerAvatar::PlayerAvatarInputDevice device_ = GameCore::PlayerAvatar::PlayerAvatarInputDevice::KeyboardMouse;

#pragma region Serialization Function
    public:
        void OnDrawGui() override;

        template<class Archive>
        void save(Archive& archive, const std::uint32_t version) const {
            archive(cereal::base_class<ComponentBase>(this));
            archive(CEREAL_NVP(controlGuide_));
            archive(CEREAL_NVP(keyMoveSprite_));
            archive(CEREAL_NVP(keyCastSprite_));
            archive(CEREAL_NVP(keyRunSprite_));
            archive(CEREAL_NVP(keyJumpSprite_));
            archive(CEREAL_NVP(keyLockOnSprite_));
            archive(CEREAL_NVP(keyInteractSprite_));
            archive(CEREAL_NVP(padMoveSprite_));
            archive(CEREAL_NVP(padCastSprite_));
            archive(CEREAL_NVP(padRunSprite_));
            archive(CEREAL_NVP(padJumpSprite_));
            archive(CEREAL_NVP(padLockOnSprite_));
            archive(CEREAL_NVP(padInteractSprite_));
            archive(CEREAL_NVP(moveLabel_));
            archive(CEREAL_NVP(castLabel_));
            archive(CEREAL_NVP(runLabel_));
            archive(CEREAL_NVP(jumpLabel_));
            archive(CEREAL_NVP(lockOnLabel_));
            archive(CEREAL_NVP(lockOnReleaseLabel_));
            archive(CEREAL_NVP(chatLabel_));
            archive(CEREAL_NVP(openLabel_));
            archive(CEREAL_NVP(gatherLabel_));
            archive(CEREAL_NVP(readLabel_));
            archive(CEREAL_NVP(boardLabel_));
        }

        template<class Archive>
        void load(Archive& archive, const std::uint32_t version) {
            archive(cereal::base_class<ComponentBase>(this));
            if (version >= 0) archive(CEREAL_NVP(controlGuide_));
            if (version >= 0) archive(CEREAL_NVP(keyMoveSprite_));
            if (version >= 0) archive(CEREAL_NVP(keyCastSprite_));
            if (version >= 0) archive(CEREAL_NVP(keyRunSprite_));
            if (version >= 0) archive(CEREAL_NVP(keyJumpSprite_));
            if (version >= 0) archive(CEREAL_NVP(keyLockOnSprite_));
            if (version >= 0) archive(CEREAL_NVP(keyInteractSprite_));
            if (version >= 0) archive(CEREAL_NVP(padMoveSprite_));
            if (version >= 0) archive(CEREAL_NVP(padCastSprite_));
            if (version >= 0) archive(CEREAL_NVP(padRunSprite_));
            if (version >= 0) archive(CEREAL_NVP(padJumpSprite_));
            if (version >= 0) archive(CEREAL_NVP(padLockOnSprite_));
            if (version >= 0) archive(CEREAL_NVP(padInteractSprite_));
            if (version >= 0) archive(CEREAL_NVP(moveLabel_));
            if (version >= 0) archive(CEREAL_NVP(castLabel_));
            if (version >= 0) archive(CEREAL_NVP(runLabel_));
            if (version >= 0) archive(CEREAL_NVP(jumpLabel_));
            if (version >= 0) archive(CEREAL_NVP(lockOnLabel_));
            if (version >= 0) archive(CEREAL_NVP(lockOnReleaseLabel_));
            if (version >= 0) archive(CEREAL_NVP(chatLabel_));
            if (version >= 1) archive(CEREAL_NVP(openLabel_));
            if (version >= 1) archive(CEREAL_NVP(gatherLabel_));
            if (version >= 1) archive(CEREAL_NVP(readLabel_));
            if (version >= 1) archive(CEREAL_NVP(boardLabel_));
        }
#pragma endregion
    };
}

CEREAL_CLASS_VERSION(GamePlay::Ui::MagicCasterControlGuide, 1);
