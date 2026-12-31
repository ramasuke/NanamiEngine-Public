#pragma once
#include <Engine/Core/Object/Field/Field.h>
#include <Engine/Module/Component/ComponentBase.h>
#include <Engine/Module/Component/ImageRenderer/Animation/ImageAnimationRenderer.h>
#include <Engine/Module/GameObject/Interface/IGameObject.h>
#include <Engine/Module/LifeCycleCallback/Start/IStartable.h>
#include <Engine/Module/LifeCycleCallback/Update/IUpdatable.h>

namespace GamePlay::Ui
{
    // NOTE: OS カーソルの代わりのカーソル。ゲームビルドで、UiFlow の最前面の画面にボタンが出ている間だけ表示する
    class GameCursor final : public NanamiEngine::Module::Component::ComponentBase,
                             public NanamiEngine::Module::LifeCycleCallback::IStartable,
                             public NanamiEngine::Module::LifeCycleCallback::IUpdatable
    {
    private:
        void OnStart() override;
        void OnUpdate() override;

        [[nodiscard]] bool ShouldShow(int mouseX, int mouseY) const;
        void SetVisible(bool visible);
        void SetPressed(bool pressed);
        void UpdatePress(bool isMouseDown);
        void UpdateScale();

        [[serialize(0)]] FIELD(NanamiEngine::Module::GameObject::IGameObject) visualRoot_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::ImageAnimationRenderer) idle_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::ImageAnimationRenderer) press_;
        // NOTE: クリックのアニメを出している時間
        [[serialize(0)]] float pressDuration_secs_ = 0.24f;
        [[serialize(1)]] float baseScale_ = 0.55f;
        // NOTE: 押している間の縮小率
        [[serialize(1)]] float holdScale_ = 0.8f;
        // NOTE: 離した瞬間に跳ねる大きさ
        [[serialize(1)]] float releaseScale_ = 1.2f;
        // NOTE: 目標の大きさへ寄る速さ
        [[serialize(1)]] float scaleSpeed_ = 18.0f;

        bool isVisible_ = false;
        bool wasMouseDown_ = false;
        bool isHolding_ = false;
        float pressRemaining_secs_ = 0.0f;
        float animScale_ = 1.0f;

#pragma region Serialization Function
    public:
        void OnDrawGui() override;

        template<class Archive>
        void save(Archive& archive, const std::uint32_t version) const
        {
            archive(cereal::base_class<NanamiEngine::Module::Component::ComponentBase>(this));
            archive(CEREAL_NVP(visualRoot_));
            archive(CEREAL_NVP(idle_));
            archive(CEREAL_NVP(press_));
            archive(CEREAL_NVP(pressDuration_secs_));
            archive(CEREAL_NVP(baseScale_));
            archive(CEREAL_NVP(holdScale_));
            archive(CEREAL_NVP(releaseScale_));
            archive(CEREAL_NVP(scaleSpeed_));
        }

        template<class Archive>
        void load(Archive& archive, const std::uint32_t version)
        {
            archive(cereal::base_class<NanamiEngine::Module::Component::ComponentBase>(this));
            if (version >= 0) archive(CEREAL_NVP(visualRoot_));
            if (version >= 0) archive(CEREAL_NVP(idle_));
            if (version >= 0) archive(CEREAL_NVP(press_));
            if (version >= 0) archive(CEREAL_NVP(pressDuration_secs_));
            if (version >= 1) archive(CEREAL_NVP(baseScale_));
            if (version >= 1) archive(CEREAL_NVP(holdScale_));
            if (version >= 1) archive(CEREAL_NVP(releaseScale_));
            if (version >= 1) archive(CEREAL_NVP(scaleSpeed_));
        }
#pragma endregion
    };
}

CEREAL_CLASS_VERSION(GamePlay::Ui::GameCursor, 1);
