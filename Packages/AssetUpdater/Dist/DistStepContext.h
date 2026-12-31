#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include <cstddef>
#include <optional>
#include <string>
#include <vector>

#include "DistRequest.h"
#include "Packages/AssetUpdater/Manifest/AssetManifest.h"

namespace NanamiEngine::AssetUpdater::Dist
{
    class Rclone;

    // NOTE: 警告や一覧で並べる件数の上限
    constexpr std::size_t DIST_STEP_SAMPLE_LIMIT = 10;

    // NOTE: ステップから見た実行環境。ステップはワーカースレッドで動く
    class NANAMI_API IDistStepContext
    {
    public:
        virtual ~IDistStepContext() = default;

        virtual void Print(std::string line) = 0;
        [[nodiscard]] virtual bool IsCanceled() const = 0;
        // NOTE: Cancel が実行中の rclone を止められるよう登録する。nullptr で外す
        virtual void SetActiveRclone(Rclone* rclone) = 0;

        // NOTE: 先頭の DIST_STEP_SAMPLE_LIMIT 件だけを字下げして出す
        void PrintSamples(const std::vector<std::string>& lines);
    };

    // NOTE: 生きている間だけ rclone を context に登録しておく
    class NANAMI_API DistActiveRcloneScope final
    {
    public:
        DistActiveRcloneScope(IDistStepContext& context, Rclone& rclone);
        ~DistActiveRcloneScope();
        DistActiveRcloneScope(const DistActiveRcloneScope&)            = delete;
        DistActiveRcloneScope& operator=(const DistActiveRcloneScope&) = delete;

    private:
        IDistStepContext& context_;
    };

    // NOTE: 配信先とやり取りするステップの前提。Remote の設定と手元の manifest.json がそろっていなければ、理由を出して nullopt を返す
    [[nodiscard]] NANAMI_API std::optional<AssetManifest> LoadManifestForRemote(IDistStepContext& context, const DistRequest& request);
}
