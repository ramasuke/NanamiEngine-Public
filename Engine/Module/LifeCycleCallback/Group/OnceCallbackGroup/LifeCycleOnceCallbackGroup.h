#pragma once
#include <functional>
#include <memory>
#include <mutex>
#include <stack>
#include <string>
#include <string_view>
#include <typeinfo>

#include "Engine/Module/SafeExecute/Engine_Module_SafeExecute.h"
#include "Engine/Module/Log/NanamiEngine_Module_Log.h"

namespace NanamiEngine::Core::Application
{
    template <typename T>
    class LifeCycleOnceCallbackGroup final
    {
    public:
        void Add(std::weak_ptr<T> add);
        void AddedContentPop();
        void Invoke(const std::function<void(T&)>& func);
        void OnUpdatePushedContents();
        void Clear();

    private:
        // NOTE: デシリアライズ中のワーカースレッドからも積まれるので mutex で守る
        std::stack<std::weak_ptr<T>> addContentStack_;
        std::mutex addContentMutex_;
        std::stack<std::weak_ptr<T>> contents_;
    };

    template <typename T>
    void LifeCycleOnceCallbackGroup<T>::Add(std::weak_ptr<T> add)
    {
        std::lock_guard lock(addContentMutex_);
        addContentStack_.push(add);
    }

    template <typename T>
    void LifeCycleOnceCallbackGroup<T>::AddedContentPop()
    {
        std::lock_guard lock(addContentMutex_);
        if (!addContentStack_.empty())
        {
            addContentStack_.pop();
        }
    }

    template <typename T>
    void LifeCycleOnceCallbackGroup<T>::Clear()
    {
        std::lock_guard lock(addContentMutex_);
        addContentStack_ = {};
        contents_        = {};
    }

    template <typename T>
    void LifeCycleOnceCallbackGroup<T>::OnUpdatePushedContents()
    {
        std::lock_guard lock(addContentMutex_);
        while (!addContentStack_.empty())
        {
            auto wp = addContentStack_.top();
            contents_.push(wp);
            addContentStack_.pop();
        }
    }

    template <typename T>
    void LifeCycleOnceCallbackGroup<T>::Invoke(const std::function<void(T&)>& func)
    {
        while (!contents_.empty())
        {
            auto shared = contents_.top().lock();
            contents_.pop();

            if (shared)
            {
                T* rawPtr = shared.get();
                std::string errorMessage;
                if (!Module::SafeExecutor::Execute([&func, rawPtr]() { func(*rawPtr); }, errorMessage))
                {
                    const std::string_view fullName = typeid(*rawPtr).name();
                    const size_t lastColon = fullName.rfind("::");
                    const std::string_view shortName = lastColon != std::string_view::npos ? fullName.substr(lastColon + 2) : fullName;
                    Module::LogError("[LifeCycleCallback] " + std::string(shortName) + " (" + rawPtr->GetGuid().Value() + "): " + errorMessage);
                }
            }
        }
    }
}