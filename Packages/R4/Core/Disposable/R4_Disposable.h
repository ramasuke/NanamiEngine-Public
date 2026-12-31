#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include <concepts>
#include <functional>

#include <rx.hpp>
#include "Packages/R4/Core/CancellationToken/R4_CancellationToken.h"

namespace NanamiEngine::R4
{
    class CompositeDisposable;

    namespace Detail
    {
        // NOTE: rxcpp の add は外さないので、child を parent に積み、child 解除時に parent から外す処理も積む
        NANAMI_API void Attach(const rxcpp::composite_subscription& parent, const rxcpp::composite_subscription& child);
    }

    // NOTE: 購読の寿命。Dispose() で購読解除。コピーしても同じ購読を指す
    class NANAMI_API Disposable final
    {
    public:
        Disposable() = default;
        explicit Disposable(rxcpp::composite_subscription subscription);
        // NOTE: rxcpp の購読はムーブ元が空になり、触ると std::terminate するので、ムーブもコピーとして扱う
        Disposable(const Disposable&) = default;
        Disposable(Disposable&& other) : subscription_(other.subscription_) { }
        Disposable& operator=(const Disposable&) = default;
        Disposable& operator=(Disposable&& other) { subscription_ = other.subscription_; return *this; }
        [[nodiscard]] static Disposable Create(std::function<void()> onDispose);

        void Dispose() const;
        [[nodiscard]] bool IsDisposed() const;

        const Disposable& AddTo(const CompositeDisposable& composite) const;
        const Disposable& RegisterTo(const CancellationToken& token) const;

        // NOTE: DestroyCancellationToken() を持つものが破棄される時に解除する
        template <typename OwnerT>
        requires requires(const OwnerT& owner) { { owner.DestroyCancellationToken() } -> std::convertible_to<CancellationToken>; }
        const Disposable& AddTo(const OwnerT* owner) const
        {
            return RegisterTo(owner->DestroyCancellationToken());
        }

        template <typename OwnerT>
        requires requires(const OwnerT& owner) { { owner.DestroyCancellationToken() } -> std::convertible_to<CancellationToken>; }
        const Disposable& AddTo(const OwnerT& owner) const
        {
            return RegisterTo(owner.DestroyCancellationToken());
        }

        [[nodiscard]] const rxcpp::composite_subscription& Subscription() const { return subscription_; }

    private:
        rxcpp::composite_subscription subscription_;
    };

    // NOTE: 複数の Disposable をまとめて Dispose する。コピーしても同じ入れ物を指す
    class NANAMI_API CompositeDisposable final
    {
    public:
        CompositeDisposable() = default;
        CompositeDisposable(const CompositeDisposable&) = default;
        CompositeDisposable(CompositeDisposable&& other) : subscription_(other.subscription_) { }
        CompositeDisposable& operator=(const CompositeDisposable&) = default;
        CompositeDisposable& operator=(CompositeDisposable&& other) { subscription_ = other.subscription_; return *this; }

        void Add(const Disposable& disposable) const;
        // NOTE: 中身をすべて Dispose する。以降に Add したものは即 Dispose される
        void Dispose() const;
        // NOTE: 中身をすべて Dispose するが、この入れ物は引き続き使える
        void Clear() const;
        [[nodiscard]] bool IsDisposed() const;

    private:
        friend class Disposable;
        rxcpp::composite_subscription subscription_;
    };

    // NOTE: 差し替えると古い方を Dispose する。破棄時にも Dispose し、コピーは空から始まる
    class NANAMI_API SerialDisposable final
    {
    public:
        SerialDisposable() = default;
        SerialDisposable(const SerialDisposable&) { }
        SerialDisposable(SerialDisposable&& other);
        SerialDisposable& operator=(const SerialDisposable&) { return *this; }
        SerialDisposable& operator=(SerialDisposable&& other);
        ~SerialDisposable();

        void Set(Disposable disposable);
        void Dispose();

    private:
        Disposable current_;
    };
}
