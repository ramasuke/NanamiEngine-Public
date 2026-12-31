#include "Engine_Physics_CollisionEnterGroup.h"

#include "Engine/Module/Component/ComponentBase.h"
#include "Engine/Module/GameObject/ComponentGroup/ComponentGroup.h"
#include "Engine/Module/Physics/ContactCallback/ICollisionEnterable/Engine_Physics_ICollisionEnterable.h"
#include "Engine/Module/Physics/UserData/Engine_Physics_UserData.h"

namespace NanamiEngine::Module::Physics
{
    void CollisionEnterGroup::Reserve(const size_t size)
    {
        pending_.reserve(size);
    }

    void CollisionEnterGroup::Add(const PendingEnter& enter)
    {
        std::lock_guard lock(addMutex_);
        pending_.push_back(enter);
    }

    void CollisionEnterGroup::RemoveByCollider(const JPH::BodyID& id)
    {
        pending_.erase(
            std::ranges::remove_if(pending_,
                [&](const PendingEnter& e)
                {
                    return e.key_.a_ == id || e.key_.b_ == id;
                }).begin(),
            pending_.end()
        );
    }

    void CollisionEnterGroup::Dispatch()
    {
        for (const auto& enter : pending_)
        {
            if (enter.key_.a_ == enter.key_.b_)
                continue;

            auto* aData = enter.sensorUserData_;
            auto* bData = enter.otherUserData_;

            if (aData->IsExpired() || bData->IsExpired())
                continue;

            for (const auto& weak : aData->Components().Catches<Callback::ICollisionEnterable>())
            {
                if (const auto comp = weak.lock())
                {
                    comp->OnCollisionEnter(
                        enter.maniFold_,
                        bData->Entity().lock()
                    );
                }
            }

            for (const auto& weak : bData->Components().Catches<Callback::ICollisionEnterable>())
            {
                if (const auto comp = weak.lock())
                {
                    comp->OnCollisionEnter(
                        enter.maniFold_,
                        aData->Entity().lock()
                    );
                }
            }
        }

        pending_.clear();
    }
}
