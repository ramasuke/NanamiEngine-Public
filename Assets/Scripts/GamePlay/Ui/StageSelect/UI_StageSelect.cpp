#include "UI_StageSelect.h"

#include <Engine/Core/Coroutine/Coroutine.h>
#include <Engine/Core/Coroutine/Awaitable/Yield/Coroutine_WaitYield.h>
#include "Scripts/Core/Game/Game.h"
#include "Scripts/Core/Game/Scene/Main/Group/Main_GameSceneGroup.h"
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace GamePlay::Ui
{
    void StageSelectUi::OnStart()
    {
        Coroutine::StartCoroutine(StartStageSelectAsync());
    }

    void StageSelectUi::OnDestroy()
    {
        ComponentBase::OnDestroy();
    }

    std::vector<std::weak_ptr<StageSelectStageUi>> StageSelectUi::Stages() const
    {
        std::vector<std::weak_ptr<StageSelectStageUi>> result;
        result.reserve(stageSelectButtons_.size());
        for (const auto& stage : stageSelectButtons_)
        {
            result.push_back(stage.get());
        }
        return result;
    }

    void StageSelectUi::HighlightSelectedStage(const size_t selectedIndex)
    {
        for (size_t i = 0; i < stageSelectButtons_.size(); ++i)
        {
            stageSelectButtons_[i]->SetHighlighted(i == selectedIndex);
        }
    }

    void StageSelectUi::SetWorldEnterButtonEnabled(const bool isEnabled)
    {
        const auto& sprite = isEnabled ? worldEnterButtonActiveSprite_ : worldEnterButtonDisabledSprite_;
        if (const auto renderer = worldEnterButton_->Components().Catch<NanamiEngine::Module::NanamiUi::IInteractivableRenderer>().lock())
        {
            renderer->SetSprite(sprite.get());
        }
        worldEnterButtonGlow_->SetEnable(isEnabled);
    }

    void StageSelectUi::ShowMapMarker(const glm::vec2& position, const bool isCleared)
    {
        if (const auto entity = mapMarker_->Entity().lock())
        {
            entity->SetEnable(true);
        }
        mapMarker_->MoveTo(position);
        mapMarker_->SetCleared(isCleared);
    }

    void StageSelectUi::HideMapMarker()
    {
        if (const auto entity = mapMarker_->Entity().lock())
        {
            entity->SetEnable(false);
        }
    }

    void StageSelectUi::ShowStageDetail(const NanamiEngine::Module::Asset::StageData& stage)
    {
        detailPreview_->SetSprite(stage.ThumbnailSprite());
        detailPreview_->SetEnable(true);
        detailElement_->SetSprite(stage.ElementSprite());
        detailElement_->SetEnable(true);
        detailLabel_->SetEnable(true);
        detailTitle_->SetText(stage.DisplayName());
        detailTag_->SetText(stage.TagText());
        detailDifficulty_->SetDifficulty(stage.Difficulty());
        SetDetailDifficultyVisible(true);

        const auto& lines = stage.DescriptionLines();
        for (size_t i = 0; i < detailDescriptionLines_.size(); ++i)
        {
            detailDescriptionLines_[i]->SetText(i < lines.size() ? lines[i] : "");
        }
    }

    void StageSelectUi::ShowLockedStageDetail(const NanamiEngine::Module::Asset::StageData& stage)
    {
        detailPreview_->SetEnable(false);
        detailElement_->SetEnable(false);
        detailLabel_->SetEnable(false);
        detailTitle_->SetText("？？？");
        detailTag_->SetText("");
        SetDetailDifficultyVisible(false);

        const auto& lines = stage.LockedDescriptionLines();
        for (size_t i = 0; i < detailDescriptionLines_.size(); ++i)
        {
            detailDescriptionLines_[i]->SetText(i < lines.size() ? lines[i] : "");
        }
    }

    void StageSelectUi::ShowNoSelectionDetail()
    {
        detailPreview_->SetEnable(false);
        detailElement_->SetEnable(false);
        detailLabel_->SetEnable(false);
        detailTitle_->SetText(noSelectionTitle_);
        detailTag_->SetText("");
        SetDetailDifficultyVisible(false);

        for (const auto& line : detailDescriptionLines_)
        {
            line->SetText("");
        }
    }

    void StageSelectUi::SetDetailDifficultyVisible(const bool isVisible)
    {
        if (const auto entity = detailDifficulty_->Entity().lock())
        {
            entity->SetEnable(isVisible);
        }
    }

    Coroutine::Task<void> StageSelectUi::StartStageSelectAsync()
    {
        co_await AppearBackGroundMaskAsync();
    }

    Coroutine::Task<void> StageSelectUi::AppearBackGroundMaskAsync()
    {
        Coroutine::StartCoroutine(FadeBlendRateAsync(backGround_.get(), 0, 255));
        co_await FadeBlendRateAsync(backGroundMask_.get(), 0, backGroundMaskBlendRate_);
    }

    void StageSelectUi::EnterWorld(const GameCore::Scene::Main::SceneType sceneType)
    {
        // NOTE: 連打で同じ遷移を積み直さない。遷移が済めばこの UI ごと拠点のシーンと一緒に消える
        if (isEnteringWorld_)
            return;

        isEnteringWorld_ = true;
        GameCore::Game::Instance().Scenes().RequestChangeScene(sceneType);
    }

    Coroutine::Task<void> StageSelectUi::FadeBlendRateAsync(
        const std::weak_ptr<NanamiEngine::Module::NanamiUi::BlendImageRenderer> renderer, const int from, const int to)
    {
        const int step = to > from ? 1 : -1;
        for (int rate = from; rate != to; rate += step)
        {
            // WARNING: shared_ptr を持ったまま待つと、閉じた後もレンダラーが生き残って描画され落ちる
            {
                const auto locked = renderer.lock();
                if (!locked)
                    co_return;

                locked->SetBlendRate(rate);
            }
            co_await Coroutine::WaitYield();
        }

        if (const auto locked = renderer.lock())
            locked->SetBlendRate(to);
    }

    Coroutine::Task<void> StageSelectUi::FadeBlendRateAsync(
        const std::weak_ptr<NanamiEngine::Module::NanamiUi::MovieRenderer> renderer, const int from, const int to)
    {
        const int step = to > from ? 1 : -1;
        for (int rate = from; rate != to; rate += step)
        {
            // WARNING: shared_ptr を持ったまま待つと、閉じた後もレンダラーが生き残って描画され落ちる
            {
                const auto locked = renderer.lock();
                if (!locked)
                    co_return;

                locked->SetBlendRate(rate);
            }
            co_await Coroutine::WaitYield();
        }

        if (const auto locked = renderer.lock())
            locked->SetBlendRate(to);
    }

    void StageSelectUi::OnDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("bgm_", bgm_);
        LibCore::ImGuiHelper::OnDrawInputField("backGroundMask_", backGroundMask_);
        LibCore::ImGuiHelper::OnDrawInputField("backGroundMaskBlendRate_", backGroundMaskBlendRate_);
        LibCore::ImGuiHelper::OnDrawInputField("stageSelectButtons_", stageSelectButtons_, [this]
        {
            if (ImGui::Button("Add"))
            {
                stageSelectButtons_.emplace_back();
            }
        });
        LibCore::ImGuiHelper::OnDrawInputField("stageSelectBackGroundMask_", stageSelectBackGroundMask_);
        LibCore::ImGuiHelper::OnDrawInputField("stageSelectBackGroundMaskBlendRate_", stageSelectBackGroundMaskBlendRate_);
        LibCore::ImGuiHelper::OnDrawInputField("worldMovieRenderer_", worldMovieRenderer_);
        LibCore::ImGuiHelper::OnDrawInputField("worldEnterButton_", worldEnterButton_);
        LibCore::ImGuiHelper::OnDrawInputField("worldEnterButtonGlow_", worldEnterButtonGlow_);
        LibCore::ImGuiHelper::OnDrawInputField("backGround_", backGround_);
        LibCore::ImGuiHelper::OnDrawInputField("worldEnterButtonActiveSprite_", worldEnterButtonActiveSprite_);
        LibCore::ImGuiHelper::OnDrawInputField("worldEnterButtonDisabledSprite_", worldEnterButtonDisabledSprite_);
        LibCore::ImGuiHelper::OnDrawInputField("mapMarker_", mapMarker_);
        LibCore::ImGuiHelper::OnDrawInputField("detailPreview_", detailPreview_);
        LibCore::ImGuiHelper::OnDrawInputField("detailElement_", detailElement_);
        LibCore::ImGuiHelper::OnDrawInputField("detailLabel_", detailLabel_);
        LibCore::ImGuiHelper::OnDrawInputField("detailTitle_", detailTitle_);
        LibCore::ImGuiHelper::OnDrawInputField("detailTag_", detailTag_);
        LibCore::ImGuiHelper::OnDrawInputField("detailDifficulty_", detailDifficulty_);
        LibCore::ImGuiHelper::OnDrawInputField("detailDescriptionLines_", detailDescriptionLines_, [this]
        {
            if (ImGui::Button("Add Description Line"))
            {
                detailDescriptionLines_.emplace_back();
            }
        });
        LibCore::ImGuiHelper::OnDrawInputField("noSelectionTitle_", noSelectionTitle_);
        LibCore::ImGuiHelper::OnDrawInputField("roomUi_", roomUi_);
    }
}

#pragma region SerializationMacro
ENGINE_REGISTER_COMPONENT(GamePlay::Ui::StageSelectUi);
#pragma endregion
