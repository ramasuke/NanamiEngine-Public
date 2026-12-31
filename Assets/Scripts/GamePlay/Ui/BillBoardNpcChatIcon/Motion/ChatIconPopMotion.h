#pragma once
#include <memory>

#include <Engine/Module/Component/ComponentBase.h>
#include <Engine/Module/NanamiUI/BillBoard3D/DrawBillboard3D.h>
#include <Engine/LibCore/Tween/Player/TweenPlayer.h>

namespace GamePlay::Ui
{
    // NOTE: チャットアイコンの演出コンポーネントが共有する、表示された瞬間のポップと基準姿勢の管理
    // NOTE: 演出はこの基準姿勢からのずれとして書き込む
    class ChatIconPopMotion
    {
    public:
        // NOTE: 有効化の検知とポップの進行。表示中でなければ false
        // NOTE: 非表示中は透明にしておくので、呼び出し側は何も書き込まずに戻ってよい
        bool Update(const NanamiEngine::Module::Component::ComponentBase& owner, float popDuration_secs);
        void Apply(const NanamiEngine::Module::Component::ComponentBase& owner, const glm::vec3& offset, float scaleRate, float angle) const;

        [[nodiscard]] float ShownTime() const { return shownTime_secs_; }
        [[nodiscard]] float PopScale () const { return popScale_.Value(); }
        [[nodiscard]] float Alpha    () const { return popAlpha_.Value(); }
        [[nodiscard]] float BaseAngle() const { return baseAngle_; }

    private:
        void PlayPop(float popDuration_secs);

        bool      isCaptured_     = false;
        bool      wasEnabled_     = false;
        float     shownTime_secs_ = 0.0f;
        glm::vec3 basePos_        = {};
        glm::vec3 baseScale_      = {};
        float     baseAngle_      = 0.0f;

        LibCore::Tween::TweenPlayer<float> popScale_;
        LibCore::Tween::TweenPlayer<float> popAlpha_;
        std::weak_ptr<NanamiEngine::Module::NanamiUi::Billboard3D> billboard_;
    };
}
