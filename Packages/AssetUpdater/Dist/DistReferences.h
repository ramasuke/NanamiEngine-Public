#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include <filesystem>
#include <functional>
#include <optional>
#include <string>
#include <vector>

namespace NanamiEngine::AssetUpdater::Dist
{
    class  DistHashCache;
    struct DistScanResult;

    constexpr auto DIST_REASON_OUTSIDE  = "Assets の外";
    constexpr auto DIST_REASON_EXCLUDED = "配信対象外";

    struct NANAMI_API DistUnshippedRef
    {
        // NOTE: 参照している側の、リポジトリルートからの '/' 区切りのパス
        std::string path;
        // NOTE: ファイルに書かれているとおりの参照
        std::string ref;
        std::string reason;
    };

    struct NANAMI_API DistRefReport
    {
        std::vector<DistUnshippedRef> unshipped;
        // NOTE: 壊れているか知らない形式で、参照を読み出せなかったファイル
        std::vector<std::string>      unreadable;
        bool                          canceled = false;
    };

    // NOTE: .efkefc の INFO チャンクにある、.efkefc からの相対のアセットパス。読めなければ nullopt
    // NOTE: チャンクを解析できなければ UTF-16 テキストからパスらしいものを拾う
    [[nodiscard]] NANAMI_API std::optional<std::vector<std::string>> EfkefcAssetPaths(const std::string& bytes);

    // NOTE: "MV11" + dst u32 + src u32 + key u8 + DXArchive LZ の形の .mv1 を本体に展開する。壊れていれば nullopt
    [[nodiscard]] NANAMI_API std::optional<std::string> Mv1Decode(const std::string& bytes);

    // NOTE: .mv1 が参照するテクスチャの、.mv1 からの相対パス。重複は除く
    // NOTE: 展開した本体から画像拡張子で終わる文字列を拾うだけ。元 FBX の絶対パスも混ざりうる
    [[nodiscard]] NANAMI_API std::optional<std::vector<std::string>> Mv1TexturePaths(const std::string& bytes);

    // NOTE: .efkefc か .mv1 の path の中にある参照を、書かれているとおりに返す。読めなければ nullopt
    [[nodiscard]] NANAMI_API std::optional<std::vector<std::string>> ReferencesOf(const std::filesystem::path& path);

    // NOTE: 配信する .efkefc / .mv1 が、この PC にはあるが配信されないファイルを参照していないか調べる
    [[nodiscard]] NANAMI_API DistRefReport FindUnshippedRefs(const DistScanResult& scan, const std::filesystem::path& repoRoot, const std::filesystem::path& assetsRoot,
                                                             DistHashCache& cache, const std::function<bool()>& isCanceled = {});
}
