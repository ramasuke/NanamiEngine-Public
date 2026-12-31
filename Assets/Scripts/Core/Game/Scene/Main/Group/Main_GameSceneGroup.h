#pragma once
#include <cstdint>
#include <unordered_map>
#include <memory>
#include <optional>
#include <vector>

#include "Scripts/Core/Game/Scene/Main/Base/Main_GameSceneBase.h"
#include "Scripts/Core/Game/Scene/Main/Context/Main_SceneContextBase.h"
#include "Scripts/Core/Game/Scene/Main/Transition/Main_SceneTransitionOptions.h"
#include "Scripts/Core/Game/Scene/Main/Type/MainSceneType.h"

namespace GameCore::Scene::Main
{
    // NOTE: メインシーンをロード画面を挟んで切り替える
    // NOTE: 途中で来た要求は最後の 1 件だけ残す
    class GameSceneGroup final
    {
    public:
        GameSceneGroup(
            std::vector<std::weak_ptr<SceneContextBase>> sceneContexts,
            const std::shared_ptr<Sub::IGameSceneStack>& subSceneStack,
            const std::shared_ptr<GamePlay::Ui::LoadingScreenUi>& loadingScreen);

        void Update();
        void OnDrawGui();
        void RequestChangeScene(SceneType type, SceneTransitionOptions options = {});
        // NOTE: ゲーム終了時用。読み込み中の入場を捨て、今のシーンをセーブせずに外す
        void Dispose();
        // NOTE: 最後に切り替えたシーン。まだ一度も切り替えていなければ空
        [[nodiscard]] std::optional<SceneType> CurrentSceneType() const { return currentSceneType_; }
        // NOTE: 最後の切り替えのオプション。出ていくシーンの Exit からも、入るシーンの Init からも同じものが読める
        [[nodiscard]] const SceneTransitionOptions& TransitionOptions() const { return transitionOptions_; }
        // NOTE: 切り替えの要求が残っているか、ロード画面が覆っている切り替えの途中か
        [[nodiscard]] bool HasPendingChange() const { return pendingRequest_.has_value() || phase_ != Phase::Idle; }
        // NOTE: 入場を終えた今のシーンのコンテキスト。切り替えの途中や入場前は nullptr
        [[nodiscard]] std::shared_ptr<SceneContextBase> CurrentContext() const;
        
        template<typename T>
        requires std::derived_from<T, SceneContextBase>
        std::shared_ptr<T> CatchContext();

        // NOTE: 同じ型の context が複数あるとき、matches を満たす最初のもの
        template<typename T, typename Predicate>
        requires std::derived_from<T, SceneContextBase>
        std::shared_ptr<T> CatchContext(Predicate matches);

        template<typename T>
        requires std::derived_from<T, IGameScene>
        std::shared_ptr<T> Catch(SceneType type) const;

    private:
        struct ChangeRequest
        {
            SceneType              type;
            SceneTransitionOptions options;
        };

        enum class Phase : std::uint8_t
        {
            Idle,
            // NOTE: ロード画面が覆い切るのを待っている
            Covering,
            // NOTE: 新シーンの読み込みと入場を待っている
            Entering,
        };

        // NOTE: 残っている要求をロード画面に載せ、覆い切るのを待ち始める
        void BeginCovering();
        void SwitchScene(const ChangeRequest& request);
        void AddScene(SceneType type, std::shared_ptr<IGameScene> scene);

        std::unordered_map<SceneType, std::shared_ptr<IGameScene>> scenes_;
        std::weak_ptr<IGameScene> currentScene_;
        std::optional<SceneType> currentSceneType_;
        std::vector<std::weak_ptr<SceneContextBase>> sceneContexts_;

        std::shared_ptr<GamePlay::Ui::LoadingScreenUi> loadingScreen_;
        std::optional<ChangeRequest> pendingRequest_;
        std::optional<ChangeRequest> coveringRequest_;
        SceneTransitionOptions transitionOptions_;
        Phase phase_ = Phase::Idle;
    };

    template <typename T>
    requires std::derived_from<T, IGameScene>
    std::shared_ptr<T> GameSceneGroup::Catch(const SceneType type) const
    {
        const auto it = scenes_.find(type);
        if (it == scenes_.end())
            return nullptr;

        return std::dynamic_pointer_cast<T>(it->second);
    }

    template <typename T>
    requires std::derived_from<T, SceneContextBase>
    std::shared_ptr<T> GameSceneGroup::CatchContext()
    {
        return CatchContext<T>([](const T&) { return true; });
    }

    template <typename T, typename Predicate>
    requires std::derived_from<T, SceneContextBase>
    std::shared_ptr<T> GameSceneGroup::CatchContext(Predicate matches)
    {
        for (const auto& context : sceneContexts_)
        {
            if (auto locked = context.lock())
            {
                if (auto typed = std::dynamic_pointer_cast<T>(locked); typed && matches(*typed))
                {
                    return typed;
                }
            }
        }
        return nullptr;
    }
}
