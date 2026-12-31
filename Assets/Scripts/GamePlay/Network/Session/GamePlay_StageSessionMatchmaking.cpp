#include "GamePlay_StageSessionMatchmaking.h"

#include <random>
#include <utility>
#include <Engine/Core/Application/Time/Time.h>
#include <Engine/Core/Coroutine/Awaitable/WaitUntil/Coroutine_WaitUntil.h>
#include <Engine/Core/Coroutine/Awaitable/Yield/Coroutine_WaitYield.h>
#include <Engine/Core/Network/Discovery/LanSessionFinder.h>
#include <Engine/Module/Log/NanamiEngine_Module_Log.h>
#include "Scripts/GamePlay/Network/Game_CustomNetworkRunner.h"
#include "Scripts/GamePlay/Network/Relay/RelayServerSettings.h"

namespace GamePlay::Network
{
    namespace
    {
        constexpr double STAGE_SESSION_SEARCH_SECS          = 1.0;
        // NOTE: 同時に入った 2 人が揃ってホストにならないよう、探す長さを人ごとにずらす
        constexpr double STAGE_SESSION_SEARCH_JITTER_SECS   = 0.5;
        constexpr double STAGE_SESSION_CONNECT_TIMEOUT_SECS = 5.0;
    }

    void StageMatchmaker::SetNextRoom(
        RelayRoom room)
    {
        nextRoom_ = std::move(room);
    }

    Coroutine::Task<std::optional<std::string>> StageMatchmaker::JoinOrHostAsync(
        std::weak_ptr<CustomNetworkRunner> runner,
        std::string stageKey)
    {
        return JoinOrHostAsync(std::move(runner), std::move(stageKey), std::exchange(nextRoom_, RelayRoom{}));
    }

    bool StageMatchmaker::IsConnectAttemptSettled(const std::weak_ptr<CustomNetworkRunner>& runner, const double startedSecs)
    {
        const auto locked = runner.lock();
        return !locked
            || locked->GetConnectionState() != NanamiEngine::Core::Network::ConnectionState::Connecting
            || NanamiEngine::Time::RealtimeSinceStartup() - startedSecs >= STAGE_SESSION_CONNECT_TIMEOUT_SECS;
    }

    Coroutine::Task<std::optional<std::string>> StageMatchmaker::JoinOrHostAsync(
        const std::weak_ptr<CustomNetworkRunner> runner, const std::string stageKey, const RelayRoom room)
    {
        // NOTE: 中継サーバーに任せる。公開部屋は失敗したら LAN で探し、非公開部屋はそこで諦める
        const auto relay = RelayServerSettings::Load();
        if (room.IsPrivate() && !relay.IsEnabled())
            co_return std::string("中継サーバーを使う設定になっていないので、部屋を使えません");

        if (relay.IsEnabled())
        {
            {
                const auto locked = runner.lock();
                if (!locked)
                    co_return std::nullopt;
                
                locked->StartRelay(stageKey, relay, room);
            }

            const double relayStartedSecs = NanamiEngine::Time::RealtimeSinceStartup();
            co_await Coroutine::WaitUntil([runner, relayStartedSecs] { return IsConnectAttemptSettled(runner, relayStartedSecs); });

            const auto locked = runner.lock();
            if (!locked || locked->GetConnectionState() == NanamiEngine::Core::Network::ConnectionState::Connected)
                co_return std::nullopt;

            if (room.IsPrivate())
            {
                // NOTE: Shutdown で理由も消えるので先に読む
                const std::string failure = locked->RelayFailure().value_or("中継サーバーにつながりませんでした");
                NanamiEngine::Module::LogWarning("StageSession: 非公開の部屋に入れませんでした: " + failure);
                locked->Shutdown();
                co_return failure;
            }

            NanamiEngine::Module::LogWarning("StageSession: 中継サーバー経由で参加できなかったので、LAN で探します");
            locked->Shutdown();
        }

        // WARNING: runner は待っている間にシーンごと消えうるので、待機をまたいで握らない
        std::optional<NanamiEngine::Core::Network::HostEndpoint> host;
        {
            NanamiEngine::Core::Network::LanSessionFinder finder(stageKey);
            static std::mt19937 jitterEngine{ std::random_device{}() };
            const double searchSecs  = STAGE_SESSION_SEARCH_SECS + std::uniform_real_distribution<double>(0.0, STAGE_SESSION_SEARCH_JITTER_SECS)(jitterEngine);
            const double startedSecs = NanamiEngine::Time::RealtimeSinceStartup();
            while (true)
            {
                finder.Update();
                if (finder.Found() || NanamiEngine::Time::RealtimeSinceStartup() - startedSecs >= searchSecs)
                    break;
                
                co_await Coroutine::WaitYield();
            }
            host = finder.Found();
        }

        if (host)
        {
            {
                const auto locked = runner.lock();
                if (!locked)
                    co_return std::nullopt;
                locked->StartClient(*host);
            }

            const double connectStartedSecs = NanamiEngine::Time::RealtimeSinceStartup();
            co_await Coroutine::WaitUntil([runner, connectStartedSecs] { return IsConnectAttemptSettled(runner, connectStartedSecs); });

            const auto locked = runner.lock();
            if (!locked || locked->GetConnectionState() == NanamiEngine::Core::Network::ConnectionState::Connected)
                co_return std::nullopt;

            // NOTE: 見つけたホストが直前に抜けた・満員だった
            NanamiEngine::Module::LogWarning("StageSession: " + host->address + " に参加できなかったので、自分がホストになります");
            locked->Shutdown();
            locked->StartHost(stageKey);
            co_return std::nullopt;
        }

        if (const auto locked = runner.lock())
            locked->StartHost(stageKey);
        
        co_return std::nullopt;
    }
}
