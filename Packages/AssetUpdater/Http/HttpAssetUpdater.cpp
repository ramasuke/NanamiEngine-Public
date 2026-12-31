#include "HttpAssetUpdater.h"

#include <algorithm>
#include <chrono>
#include <thread>
#include <utility>
#include <vector>

#include "WinHttpClient.h"
#include "Packages/AssetUpdater/Hash/Sha256.h"
#include "Packages/AssetUpdater/Text/Utf8.h"
#include "Packages/AssetUpdater/Text/VersionString.h"

namespace NanamiEngine::AssetUpdater
{
    namespace
    {
        constexpr wchar_t HTTP_ASSET_UPDATER_USER_AGENT[]     = L"NanamiEngine AssetUpdater";
        constexpr int     HTTP_ASSET_UPDATER_ATTEMPTS         = 3;
        constexpr int     HTTP_ASSET_UPDATER_RETRY_WAIT_MSEC  = 500;
    }

    HttpAssetUpdater::HttpAssetUpdater(HttpAssetUpdaterSettings settings)
        : settings_(std::move(settings))
    {
    }

    UpdateCheckResult HttpAssetUpdater::CheckForUpdates()
    {
        UpdateCheckResult result;

        WinHttpClient client(HTTP_ASSET_UPDATER_USER_AGENT, settings_.timeoutMilliSeconds);
        const HttpGetResult response = client.GetString(settings_.manifestUrl);
        if (!response.ok)
        {
            result.status = UpdateCheckStatus::Failed;
            result.error  = "マニフェストを取得できませんでした: " + response.error;
            return result;
        }

        std::string parseError;
        if (!AssetManifest::TryParse(response.body, result.remote, parseError))
        {
            result.status = UpdateCheckStatus::Failed;
            result.error  = "マニフェストを読めませんでした: " + parseError;
            return result;
        }
        result.remoteJson = response.body;

        if (!result.remote.requiredClientVersion.empty() &&
            IsOlderVersion(settings_.clientVersion, result.remote.requiredClientVersion))
        {
            result.status = UpdateCheckStatus::ClientTooOld;
            result.error  = "ゲーム本体が古いため更新できません (必要 " + result.remote.requiredClientVersion
                          + " / 現在 " + settings_.clientVersion + ")";
            return result;
        }

        AssetManifest installed;
        if (std::filesystem::exists(settings_.paths.installedState))
        {
            // NOTE: 壊れた installed.json は何も入っていない扱いにで、全件を更新対象として出す
            std::string installedError;
            if (!AssetManifest::TryLoadFile(settings_.paths.installedState, installed, installedError))
                installed = AssetManifest();
        }

        result.diff   = ManifestDiff::Between(installed, result.remote);
        result.status = result.diff.IsUpToDate() ? UpdateCheckStatus::UpToDate : UpdateCheckStatus::UpdateAvailable;
        return result;
    }

    DownloadResult HttpAssetUpdater::Download(
        const UpdateCheckResult& update,
        DownloadProgress& progress,
        const std::stop_token& stopToken)
    {
        DownloadResult result;
        const std::vector<ManifestBlob> blobs = update.diff.BlobsToInstall();

        std::uint64_t totalBytes = 0;
        for (const ManifestBlob& blob : blobs)
            totalBytes += blob.size;
        
        progress.receivedBytes.store(0);
        progress.totalBytes   .store(totalBytes);
        progress.finishedFiles.store(0);
        progress.totalFiles   .store(static_cast<std::uint32_t>(blobs.size()));

        const std::filesystem::path filesDirectory = settings_.paths.StagedBlobDirectory();
        std::error_code error;
        std::filesystem::create_directories(filesDirectory, error);
        if (error)
        {
            result.error = "一時フォルダを作れません: " + WideToUtf8(filesDirectory.wstring());
            return result;
        }

        // NOTE: 落とす分に加えて、適用時に Assets/ 側へ同じ量を書き出す
        const std::filesystem::space_info space = std::filesystem::space(filesDirectory, error);
        if (!error && space.available < totalBytes * 2)
        {
            result.error = "ディスクの空き容量が足りません";
            return result;
        }

        WinHttpClient client(HTTP_ASSET_UPDATER_USER_AGENT, settings_.timeoutMilliSeconds);
        for (const auto& [hash, size, path] : blobs)
        {
            if (stopToken.stop_requested())
            {
                result.cancelled = true;
                return result;
            }

            // NOTE: 前回途中で止まっていても、照合済みのものはそのまま使う
            const std::filesystem::path staged = settings_.paths.StagedBlobPath(hash);
            if (Sha256OfFile(staged) != hash)
            {
                std::filesystem::path part = staged;
                part += L".part";

                std::string lastError;
                bool        fetched = false;
                for (int attempt = 0; attempt < HTTP_ASSET_UPDATER_ATTEMPTS && !fetched; ++attempt)
                {
                    if (attempt > 0)
                        std::this_thread::sleep_for(std::chrono::milliseconds(HTTP_ASSET_UPDATER_RETRY_WAIT_MSEC * attempt));

                    std::uint64_t received = 0;
                    const HttpDownloadResult response = client.DownloadToFile(update.remote.baseUrl + hash, part, stopToken,
                        [&](const std::uint64_t bytes)
                        {
                            received += bytes;
                            progress.receivedBytes.fetch_add(bytes);
                        });
                    progress.receivedBytes.fetch_sub(received);

                    if (response.cancelled)
                    {
                        std::filesystem::remove(part, error);
                        result.cancelled = true;
                        return result;
                    }
                    if (!response.ok)
                    {
                        lastError = response.error;
                        continue;
                    }
                    if (Sha256OfFile(part) != hash)
                    {
                        lastError = "中身がマニフェストと一致しません";
                        continue;
                    }
                    std::filesystem::rename(part, staged, error);
                    if (error)
                    {
                        lastError = "一時フォルダに保存できません";
                        continue;
                    }
                    fetched = true;
                }

                std::filesystem::remove(part, error);
                if (!fetched)
                {
                    result.error = path + " を取得できませんでした: " + lastError;
                    return result;
                }
            }

            progress.receivedBytes.fetch_add(size);
            progress.finishedFiles.fetch_add(1);
        }

        result.ok = true;
        return result;
    }
}
