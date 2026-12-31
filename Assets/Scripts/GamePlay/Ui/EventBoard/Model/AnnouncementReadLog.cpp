#include "AnnouncementReadLog.h"

#include <cereal/types/string.hpp>
#include <cereal/types/unordered_set.hpp>
#include <Engine/Module/LocalPrefs/Engine_Module_LocalPrefs.h>

namespace GamePlay::Ui
{
    AnnouncementReadLog::AnnouncementReadLog()
        : readGuids_(NanamiEngine::Module::LocalPrefs::LoadOrDefault<std::unordered_set<std::string>>(
            ANNOUNCEMENT_READ_LOG_SAVE_KEY,
            std::unordered_set<std::string>()))
    {
    }

    bool AnnouncementReadLog::IsRead(const std::string& guid) const
    {
        return readGuids_.contains(guid);
    }

    bool AnnouncementReadLog::MarkRead(const std::string& guid)
    {
        if (!readGuids_.insert(guid).second)
            return false;

        NanamiEngine::Module::LocalPrefs::Save(ANNOUNCEMENT_READ_LOG_SAVE_KEY, readGuids_);
        return true;
    }
}
