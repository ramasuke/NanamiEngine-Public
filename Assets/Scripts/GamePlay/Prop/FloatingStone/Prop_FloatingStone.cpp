#include "Prop_FloatingStone.h"

#include <Engine/Core/Application/Time/Time.h>
#include <Engine/Core/Coroutine/Awaitable/WaitUntil/Coroutine_WaitUntil.h>
#include <Engine/Core/Coroutine/Awaitable/Yield/Coroutine_WaitYield.h>
#include <Engine/Module/GameObject/Transform/Transform.h>
#include <Engine/Module/Scene/GameObject/Helper/GameObject.h>
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>
#include "Prop_StoryMovieParts.h"
#include "Scripts/Core/Game/Story/Story_IslandHeartDeparture.h"

namespace GamePlay::Prop
{
    namespace
    {
        glm::vec3 StoneCenter(NanamiEngine::Module::GameObject::IGameObject& stone, const float centerHeight)
        {
            const auto& transform = stone.Transform();
            return transform.GetWorldPos() + transform.GetWorldRot() * glm::vec3(0.0f, centerHeight * transform.GetWorldScale().y, 0.0f);
        }

        // NOTE: 飛んでいる石の中心に重ねる光の尾
        class FlightTrail final
        {
        public:
            FlightTrail(std::shared_ptr<NanamiEngine::Module::Asset::PrefabGameObjectFile> prefab, NanamiEngine::Module::GameObject::IGameObject& stone, const float centerHeight)
                : prefab_(std::move(prefab)), stone_(stone), centerHeight_(centerHeight)
            {
            }
            ~FlightTrail() { Destroy(); }

            void Spawn()
            {
                if (prefab_)
                    trail_ = NanamiEngine::Scene::GameObject::Instantiate(prefab_, StoneCenter(stone_, centerHeight_));
            }

            void Move() const
            {
                if (const auto trail = trail_.lock())
                    trail->Transform().SetWorldPos(StoneCenter(stone_, centerHeight_));
            }

            void Destroy()
            {
                if (const auto trail = trail_.lock())
                    trail->OnDestroy();
                trail_.reset();
            }

        private:
            std::shared_ptr<NanamiEngine::Module::Asset::PrefabGameObjectFile> prefab_;
            NanamiEngine::Module::GameObject::IGameObject& stone_;
            float centerHeight_;
            std::weak_ptr<NanamiEngine::Module::GameObject::IGameObject> trail_;
        };
    }

    void FloatingStone::SetVisible(const bool isVisible)
    {
        const auto stone = Entity().lock();
        if (!stone)
            return;

        // WARNING: GameObject を無効にしても Effekseer の再生は残るので、パーティクルは先に止める
        if (!isVisible)
            StoryMovie::SetChildParticlesPlaying(*stone, false);
        stone->SetEnable(isVisible);
        if (isVisible)
            StoryMovie::SetChildParticlesPlaying(*stone, true);
    }

    Coroutine::Task<void> FloatingStone::PlayDepartAsync(std::weak_ptr<GameCore::IPlayerAvatar> playerAvatar)
    {
        // WARNING: シーンを抜けて破棄されても、このコルーチンが終わるまでは this と石を生かしておく
        const auto self  = Components().Catch<FloatingStone>().lock();
        const auto stone = Entity().lock();
        const DepartShot shot = departShot_;

        float wait_secs = 0.0f;
        while (wait_secs < shot.delay_secs)
        {
            co_await Coroutine::WaitYield();
            if (IsCanceled())
                co_return;
            wait_secs += NanamiEngine::Time::DeltaTime();
        }

        auto& transform = stone->Transform();
        const glm::vec3 basePos = transform.GetWorldPos();
        const glm::quat baseRot = transform.GetWorldRot();
        const glm::vec3 risenPos = basePos + glm::vec3(0.0f, shot.riseHeight, 0.0f);

        StoryMovie::CameraScope scope(playerAvatar, camera_.get(), stone, StoneCenter(*stone, shot.stoneCenterHeight) - basePos);
        scope.Begin();
        FlightTrail trail(flightParticle_.get(), *stone, shot.stoneCenterHeight);
        StoryMovie::SkipInput skip;

        const float riseStart_secs = shot.shake_secs;
        const float flyStart_secs  = riseStart_secs + shot.rise_secs;
        const float holdStart_secs = flyStart_secs + shot.fly_secs;
        const float end_secs       = holdStart_secs + shot.hold_secs;

        float elapsed_secs = 0.0f;
        bool isLifted = false;
        while (elapsed_secs < end_secs)
        {
            co_await Coroutine::WaitYield();
            if (IsCanceled())
                co_return;
            elapsed_secs += NanamiEngine::Time::DeltaTime();
            if (skip.IsSkipped() && elapsed_secs >= shot.skipGrace_secs)
                break;

            if (elapsed_secs < riseStart_secs)
            {
                // NOTE: 力が溢れて、だんだん強く震える
                const float width = shot.shakeWidth * StoryMovie::Rate(elapsed_secs, shot.shake_secs);
                const glm::vec3 shake(std::sin(elapsed_secs * 53.0f), 0.0f, std::cos(elapsed_secs * 41.0f));
                transform.SetWorldPos(basePos + shake * width);
                continue;
            }

            if (!isLifted)
            {
                isLifted = true;
                StoryMovie::SetChildParticlesPlaying(*stone, false);
                if (burstParticle_)
                    NanamiEngine::Scene::GameObject::Instantiate(burstParticle_.get(), basePos);
                trail.Spawn();
                // NOTE: 心臓に引かれて集まっていた獣が散りはじめる
                GameCore::Story::IslandHeartDeparture::Notify(stone, basePos);
            }

            if (elapsed_secs < flyStart_secs)
            {
                const float t = StoryMovie::Rate(elapsed_secs - riseStart_secs, shot.rise_secs);
                transform.SetWorldPos(glm::mix(basePos, risenPos, StoryMovie::EaseOutCubic(t)));
                transform.SetWorldRot(StoryMovie::Yaw(shot.riseTurnDegrees * StoryMovie::EaseInOutSine(t)) * baseRot);
            }
            else
            {
                const float t = StoryMovie::Rate(elapsed_secs - flyStart_secs, shot.fly_secs);
                transform.SetWorldPos(risenPos + shot.flyOffset * StoryMovie::EaseInCubic(t));
                transform.SetWorldRot(StoryMovie::Yaw(shot.riseTurnDegrees + shot.flyTurnDegrees * StoryMovie::EaseInCubic(t)) * baseRot);
            }
            trail.Move();
        }

        // NOTE: 飛び去った石は隠し、置き場所だけ元へ戻しておく
        SetVisible(false);
        transform.SetWorldPos(basePos);
        transform.SetWorldRot(baseRot);
        trail.Destroy();
        scope.End();
    }

    Coroutine::Task<void> FloatingStone::PlayReturnAsync(
        std::weak_ptr<GameCore::IPlayerAvatar> playerAvatar, std::function<bool()> canStart, std::function<void()> onDocked)
    {
        const auto self  = Components().Catch<FloatingStone>().lock();
        const auto stone = Entity().lock();
        const ReturnShot shot = returnShot_;

        // WARNING: シーン切り替え直後は DeltaTime が 0 で、コルーチンごと凍る
        co_await Coroutine::WaitUntil([] { return NanamiEngine::Time::DeltaTime() > 0.0f; });
        if (IsCanceled())
            co_return;
        while (canStart && !canStart())
        {
            co_await Coroutine::WaitYield();
            if (IsCanceled())
                co_return;
        }
        float wait_secs = 0.0f;
        while (wait_secs < shot.delay_secs)
        {
            co_await Coroutine::WaitYield();
            if (IsCanceled())
                co_return;
            wait_secs += NanamiEngine::Time::DeltaTime();
        }

        auto& transform = stone->Transform();
        const glm::vec3 dockPos     = transform.GetWorldPos();
        const glm::quat dockRot     = transform.GetWorldRot();
        const glm::vec3 startPos    = dockPos + shot.startOffset;
        const glm::vec3 approachPos = dockPos + shot.approachOffset;

        bool isDocked = false;
        const auto dock = [&]
        {
            if (isDocked)
                return;
            isDocked = true;
            transform.SetWorldPos(dockPos);
            transform.SetWorldRot(dockRot);
            StoryMovie::SetChildParticlesPlaying(*stone, true);
            if (onDocked)
                onDocked();
        };

        SetVisible(true);
        StoryMovie::SetChildParticlesPlaying(*stone, false);
        transform.SetWorldPos(startPos);

        StoryMovie::CameraScope scope(playerAvatar, camera_.get(), stone, StoneCenter(*stone, shot.stoneCenterHeight) - startPos);
        scope.Begin();
        FlightTrail trail(flightParticle_.get(), *stone, shot.stoneCenterHeight);
        trail.Spawn();
        StoryMovie::SkipInput skip;

        const float settleStart_secs = shot.fly_secs;
        const float holdStart_secs   = settleStart_secs + shot.settle_secs;
        const float end_secs         = holdStart_secs + shot.hold_secs;

        float elapsed_secs = 0.0f;
        while (elapsed_secs < end_secs)
        {
            co_await Coroutine::WaitYield();
            if (IsCanceled())
            {
                dock();
                co_return;
            }
            elapsed_secs += NanamiEngine::Time::DeltaTime();
            if (skip.IsSkipped() && elapsed_secs >= shot.skipGrace_secs)
                break;

            if (elapsed_secs < settleStart_secs)
            {
                // NOTE: 回りながら飛んできて、底の真下で勢いを落とす
                const float t = StoryMovie::EaseOutCubic(StoryMovie::Rate(elapsed_secs, shot.fly_secs));
                transform.SetWorldPos(glm::mix(startPos, approachPos, t));
                transform.SetWorldRot(StoryMovie::Yaw(shot.flyTurnDegrees * (1.0f - t)) * dockRot);
                trail.Move();
            }
            else if (elapsed_secs < holdStart_secs)
            {
                const float t = StoryMovie::EaseInOutSine(StoryMovie::Rate(elapsed_secs - settleStart_secs, shot.settle_secs));
                transform.SetWorldPos(glm::mix(approachPos, dockPos, t));
                transform.SetWorldRot(dockRot);
                trail.Move();
            }
            else if (!isDocked)
            {
                trail.Destroy();
                if (burstParticle_)
                    NanamiEngine::Scene::GameObject::Instantiate(burstParticle_.get(), StoneCenter(*stone, shot.stoneCenterHeight));
                dock();
            }
        }

        dock();
        trail.Destroy();
        scope.End();
    }

    void FloatingStone::OnDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("camera_",         camera_);
        LibCore::ImGuiHelper::OnDrawInputField("flightParticle_", flightParticle_);
        LibCore::ImGuiHelper::OnDrawInputField("burstParticle_",  burstParticle_);
        if (ImGui::TreeNode("departShot_"))
        {
            departShot_.OnDrawGui();
            ImGui::TreePop();
        }
        if (ImGui::TreeNode("returnShot_"))
        {
            returnShot_.OnDrawGui();
            ImGui::TreePop();
        }
    }

    void DepartShot::OnDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("skipGrace_secs",    skipGrace_secs);
        LibCore::ImGuiHelper::OnDrawInputField("stoneCenterHeight", stoneCenterHeight);
        LibCore::ImGuiHelper::OnDrawInputField("delay_secs",        delay_secs);
        LibCore::ImGuiHelper::OnDrawInputField("shake_secs",        shake_secs);
        LibCore::ImGuiHelper::OnDrawInputField("rise_secs",         rise_secs);
        LibCore::ImGuiHelper::OnDrawInputField("fly_secs",          fly_secs);
        LibCore::ImGuiHelper::OnDrawInputField("hold_secs",         hold_secs);
        LibCore::ImGuiHelper::OnDrawInputField("shakeWidth",        shakeWidth);
        LibCore::ImGuiHelper::OnDrawInputField("riseHeight",        riseHeight);
        LibCore::ImGuiHelper::OnDrawInputField("riseTurnDegrees",   riseTurnDegrees);
        LibCore::ImGuiHelper::OnDrawInputField("flyTurnDegrees",    flyTurnDegrees);
        LibCore::ImGuiHelper::OnDrawInputField("flyOffset",         flyOffset);
    }

    void ReturnShot::OnDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("skipGrace_secs",    skipGrace_secs);
        LibCore::ImGuiHelper::OnDrawInputField("stoneCenterHeight", stoneCenterHeight);
        LibCore::ImGuiHelper::OnDrawInputField("delay_secs",        delay_secs);
        LibCore::ImGuiHelper::OnDrawInputField("fly_secs",          fly_secs);
        LibCore::ImGuiHelper::OnDrawInputField("settle_secs",       settle_secs);
        LibCore::ImGuiHelper::OnDrawInputField("hold_secs",         hold_secs);
        LibCore::ImGuiHelper::OnDrawInputField("flyTurnDegrees",    flyTurnDegrees);
        LibCore::ImGuiHelper::OnDrawInputField("startOffset",       startOffset);
        LibCore::ImGuiHelper::OnDrawInputField("approachOffset",    approachOffset);
    }
}

#pragma region SerializationMacro
ENGINE_REGISTER_COMPONENT(GamePlay::Prop::FloatingStone);
#pragma endregion
