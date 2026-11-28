#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include "Engine/Core/Api/NanamiModule.h"
#include <filesystem>
#include <string>
#include <vector>

// NOTE: エディタ専用のゲーム DLL の読み込みと差し替え
// NOTE: リンカが元を上書きできるよう、DLL は HotReload/<世代>/ にコピーしてから読む
namespace NanamiEngine::Core::Application::HotReload
{
    class NANAMI_API GameModule final
    {
    public:
        static GameModule& Instance();

        // NOTE: source を世代フォルダへコピーして読む。失敗なら false と理由
        bool LoadInitial(const std::filesystem::path& source, std::string& outError);
        void RequestReload();
        // NOTE: ScreenFlip の後のフレームの切れ目に呼ぶ
        void OnFrameEnd();

        [[nodiscard]] bool         IsLoaded     () const { return current_.IsValid(); }
        [[nodiscard]] ModuleHandle CurrentModule() const { return current_; }
        [[nodiscard]] int          Generation   () const { return generation_; }
        [[nodiscard]] const std::filesystem::path& SourcePath() const { return source_; }
        [[nodiscard]] const std::string& LastReport() const { return lastReport_; }
        // NOTE: true なら古い DLL を FreeLibrary しない。取り残しがあっても落ちないための保険で、LocalPrefs に保存する
        [[nodiscard]] bool KeepOldModules() const { return keepOldModules_; }
        void SetKeepOldModules(bool keep);

    private:
        GameModule();
        bool LoadGeneration(std::string& outError);
        void Reload();
        void ClearStagingRoot() const;

        std::filesystem::path source_;
        std::filesystem::path stagingRoot_;
        ModuleHandle              current_;
        std::vector<ModuleHandle> retired_;
        int                   generation_      = 0;
        bool                  reloadRequested_ = false;
        bool                  keepOldModules_  = true;
        std::string           lastReport_;
    };
}
