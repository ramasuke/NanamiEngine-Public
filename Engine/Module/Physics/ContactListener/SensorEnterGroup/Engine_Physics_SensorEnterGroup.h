#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include <mutex>
#include <vector>

#include "Engine/Module/Physics/ContactListener/ContactedData/Engine_Physics_ContactedData.h"

namespace NanamiEngine::Module::Physics
{
    class NANAMI_API SensorEnterGroup final
    {
    public:
        void Reserve(size_t size);

        void Add(const PendingEnter& enter);
        void Clear();
        void Dispatch();
        void RemoveByCollider(const JPH::BodyID& id);

    private:
        std::vector<PendingEnter> pending_;
        // WARNING: OnContactAdded は Jolt のジョブスレッドから同時に呼ばれ得るため、書き込みだけ保護する
        std::mutex addMutex_;
    };
}
