#pragma once
#include <memory>
#include <string>
#include <vector>

#include "BoardListCursor.h"
#include "Data/Restoration/Data_RestorationFacility.h"

namespace GameCore::PlayerAvatar
{
    class Wallet;
}

namespace GamePlay::Ui
{
    enum class RestorationBoardState
    {
        Open,
        // NOTE: 前提の StoryFlag / 施設がまだ。貼り出すが直せない
        Locked,
        Restored,
    };

    // NOTE: 掲示板の「復興」に並べる普請1件
    struct RestorationBoardEntry
    {
        std::shared_ptr<NanamiEngine::Module::Asset::RestorationFacility> facility;
        RestorationBoardState state = RestorationBoardState::Open;
        // NOTE: Open のときだけ意味がある。所持金で足りるか
        bool isAffordable = false;
        std::string costText;
        std::string stateText;
        // NOTE: 札の2行目。前提の文言・「直せる」・「お金が足りない」・「直した」
        std::string noteText;
    };

    // NOTE: 復興の一覧のModel。StoryFlag::RestorationStarted までは空
    // NOTE: 直した施設が次の前提になるので、直すたびに全件を読み直す
    class RestorationBoardModel final
    {
    public:
        // NOTE: wallet はプレイヤーがいなければ nullptr。そのときは所持金 0 として出し、直せない
        RestorationBoardModel(
            const std::vector<std::shared_ptr<NanamiEngine::Module::Asset::RestorationFacility>>& facilities,
            GameCore::PlayerAvatar::Wallet* wallet,
            size_t visibleRowCount);

        [[nodiscard]] const std::vector<RestorationBoardEntry>& Entries() const { return entries_; }
        [[nodiscard]] const RestorationBoardEntry* Selected() const;
        [[nodiscard]] BoardListCursor&       Cursor()       { return cursor_; }
        [[nodiscard]] const BoardListCursor& Cursor() const { return cursor_; }
        [[nodiscard]] GameCore::StatusParameter::Money Balance() const;

        // NOTE: 選んでいる普請にお金を払って直す。直せなければ何もせず false
        bool RestoreSelected();
        // NOTE: 所持金と StoryProgress から状態を読み直す
        void Reevaluate();

    private:
        std::vector<RestorationBoardEntry> entries_;
        GameCore::PlayerAvatar::Wallet* wallet_ = nullptr;
        BoardListCursor cursor_;
    };
}
