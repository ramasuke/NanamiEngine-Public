#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include <atomic>
#include <chrono>
#include <cstddef>
#include <mutex>
#include <optional>
#include <string>
#include <thread>
#include <vector>

#include "DistRequest.h"
#include "DistStepContext.h"

namespace NanamiEngine::AssetUpdater::Dist
{
    class Rclone;

    // NOTE: アセット配信の 1 ステップをワーカースレッドで動かし、出力を行ごとに溜める
    class NANAMI_API DistJob final
    {
    public:
        DistJob() = default;
        ~DistJob();
        DistJob(const DistJob&)            = delete;
        DistJob& operator=(const DistJob&) = delete;

        // NOTE: 前回の出力を捨てて始める。実行中なら false
        bool Start(DistRequest request);
        // NOTE: 次のファイルの区切りか、実行中の rclone を止めた時点で終わる。終了は待たない
        void Cancel();

        [[nodiscard]] bool                          IsRunning   () const;
        // NOTE: 実行中と、まだ一度も動かしていないときは空
        [[nodiscard]] std::optional<DistStepResult> Result      () const;
        // NOTE: "m:ss" の形にした、直近の Start からの経過時間。終了後は止まる
        [[nodiscard]] std::string                   ElapsedLabel() const;
        // NOTE: from 行目以降を out に足し、全体の行数を返す
        size_t                                      CopyLines   (std::vector<std::string>& out, size_t from) const;

    private:
        // NOTE: ステップに渡す実行環境。出力行と中止の状態をワーカースレッドと画面で共有する
        class NANAMI_API StepContext final : public IDistStepContext
        {
        public:
            void Print(std::string line) override;
            [[nodiscard]] bool IsCanceled() const override;
            void SetActiveRclone(Rclone* rclone) override;

            void   Reset    ();
            void   Cancel   ();
            size_t CopyLines(std::vector<std::string>& out, size_t from) const;

        private:
            std::atomic<bool>        canceled_ = false;
            mutable std::mutex       mutex_;
            Rclone*                  rclone_ = nullptr;
            std::vector<std::string> lines_;
        };

        void Run(const DistRequest& request);
        void Join();

        StepContext       context_;
        std::thread       worker_;
        std::atomic<bool> running_ = false;

        mutable std::mutex                    mutex_;
        std::optional<DistStepResult>         result_;
        std::chrono::steady_clock::time_point startTime_;
        std::chrono::steady_clock::time_point endTime_;
    };
}
