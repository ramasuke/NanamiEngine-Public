#include "AsyncLoad.h"

#include <DxLib.h>

namespace NanamiEngine::Platform::AsyncLoad
{
    SyncLoadScope::SyncLoadScope()
        : wasAsync_(GetUseASyncLoadFlag() != FALSE)
    {
        SetUseASyncLoadFlag(FALSE);
    }

    SyncLoadScope::~SyncLoadScope()
    {
        SetUseASyncLoadFlag(wasAsync_ ? TRUE : FALSE);
    }

    bool IsEnabled()
    {
        return GetUseASyncLoadFlag() != FALSE;
    }

    bool IsHandleLoading(const ModelHandle handle)
    {
        return CheckHandleASyncLoad(handle.AsPrimitive()) == TRUE;
    }

    bool IsHandleLoading(const GraphHandle handle)
    {
        return CheckHandleASyncLoad(handle.AsPrimitive()) == TRUE;
    }

    bool IsHandleLoading(const SoundHandle handle)
    {
        return CheckHandleASyncLoad(handle.AsPrimitive()) == TRUE;
    }
}
