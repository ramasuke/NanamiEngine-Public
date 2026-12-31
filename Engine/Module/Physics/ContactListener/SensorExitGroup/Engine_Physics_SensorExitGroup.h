#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include <mutex>
#include <vector>
#include "Engine/Module/Physics/ContactListener/ContactedData/Engine_Physics_ContactedData.h"

namespace JPH
{
    class PhysicsSystem;
}

namespace NanamiEngine::Module::Physics
{
    class NANAMI_API SensorExitGroup final
    {
    public:
        explicit SensorExitGroup(const JPH::PhysicsSystem& physicsSystem);

        void Reserve(size_t size);
        void Add(const PendingExit& exit);
        void Clear();
        void Dispatch();
        void RemoveByCollider(const JPH::BodyID& id);

    private:
        std::vector<PendingExit> pending_;
        const JPH::PhysicsSystem& physicsSystem_;
        // WARNING: Add() は Jolt のジョブスレッドから同時に呼ばれる。他はメインスレッドのみ
        std::mutex addMutex_;
    };
}