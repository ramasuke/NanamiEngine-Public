#ifndef NANAMI_GAME_BUILD
#include "DistJob.h"

#include <cstdio>
#include <exception>
#include <utility>

#include "Packages/AssetUpdater/Dist/Build/DistBuildStep.h"
#include "Packages/AssetUpdater/Dist/Remote/DistDiffLiveStep.h"
#include "Packages/AssetUpdater/Dist/Remote/DistUploadStep.h"
#include "Packages/AssetUpdater/Dist/Remote/Rclone.h"

namespace NanamiEngine::AssetUpdater::Dist
{
    DistJob::~DistJob()
    {
        Cancel();
        Join();
    }

    bool DistJob::Start(DistRequest request)
    {
        if (running_)
            return false;
        Join();
        context_.Reset();
        {
            std::scoped_lock lock(mutex_);
            result_.reset();
            startTime_ = std::chrono::steady_clock::now();
            endTime_   = startTime_;
        }
        running_ = true;
        worker_  = std::thread([this, request = std::move(request)] { Run(request); });
        return true;
    }

    void DistJob::Cancel()
    {
        if (running_)
            context_.Cancel();
    }

    bool DistJob::IsRunning() const
    {
        return running_;
    }

    std::optional<DistStepResult> DistJob::Result() const
    {
        std::scoped_lock lock(mutex_);
        return result_;
    }

    std::string DistJob::ElapsedLabel() const
    {
        std::scoped_lock lock(mutex_);
        const auto end     = running_ ? std::chrono::steady_clock::now() : endTime_;
        const auto seconds = std::chrono::duration_cast<std::chrono::seconds>(end - startTime_).count();
        char buffer[32] = {};
        snprintf(buffer, sizeof(buffer), "%d:%02d", static_cast<int>(seconds / 60), static_cast<int>(seconds % 60));
        return buffer;
    }

    size_t DistJob::CopyLines(std::vector<std::string>& out, const size_t from) const
    {
        return context_.CopyLines(out, from);
    }

    void DistJob::Join()
    {
        if (worker_.joinable())
            worker_.join();
    }

    void DistJob::Run(const DistRequest& request)
    {
        DistStepResult result = DistStepResult::Failed;
        try
        {
            switch (request.step)
            {
            case DistStep::Build:    result = RunBuildStep   (request, context_);        break;
            case DistStep::DryRun:   result = RunUploadStep  (request, true, context_);  break;
            case DistStep::Release:  result = RunUploadStep  (request, false, context_); break;
            case DistStep::DiffLive: result = RunDiffLiveStep(request, context_);        break;
            case DistStep::None:     break;
            }
        }
        catch (const DistCanceledError&)
        {
        }
        catch (const std::exception& exception)
        {
            context_.Print(std::string("ERROR: ") + exception.what());
        }

        if (context_.IsCanceled())
        {
            result = DistStepResult::Canceled;
            context_.Print("中止しました");
        }
        {
            std::scoped_lock lock(mutex_);
            result_  = result;
            endTime_ = std::chrono::steady_clock::now();
        }
        running_ = false;
    }

    void DistJob::StepContext::Print(std::string line)
    {
        std::scoped_lock lock(mutex_);
        lines_.push_back(std::move(line));
    }

    bool DistJob::StepContext::IsCanceled() const
    {
        return canceled_;
    }

    void DistJob::StepContext::SetActiveRclone(Rclone* const rclone)
    {
        std::scoped_lock lock(mutex_);
        rclone_ = rclone;
        if (rclone_ && canceled_)
            rclone_->Cancel();
    }

    void DistJob::StepContext::Reset()
    {
        std::scoped_lock lock(mutex_);
        lines_.clear();
        canceled_ = false;
    }

    void DistJob::StepContext::Cancel()
    {
        canceled_ = true;
        std::scoped_lock lock(mutex_);
        if (rclone_)
            rclone_->Cancel();
    }

    size_t DistJob::StepContext::CopyLines(std::vector<std::string>& out, const size_t from) const
    {
        std::scoped_lock lock(mutex_);
        for (size_t i = from; i < lines_.size(); ++i)
            out.push_back(lines_[i]);
        return lines_.size();
    }
}
#endif
