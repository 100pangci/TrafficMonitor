#include "../TrafficMonitor/SpeedFormat.h"
#include "../TrafficMonitor/PingMonitor.h"
#include <cassert>
#include <atomic>
#include <future>

using namespace std::chrono_literals;

namespace
{
    std::promise<void> started;
    std::promise<void> releaseOld;
    std::promise<void> newStarted;
    std::promise<void> releaseNew;
    std::atomic<int> calls{ 0 };

    int Probe(const std::wstring& address)
    {
        ++calls;
        if (address == L"old")
        {
            started.set_value();
            releaseOld.get_future().wait();
            return 99;
        }
        if (address == L"new")
        {
            newStarted.set_value();
            releaseNew.get_future().wait();
            return 0;
        }
        return -1;
    }
}

int main()
{
    for (bool compact : {false, true})
    {
        for (bool bytes : {false, true})
        {
            unsigned long long k = bytes ? 1024 : 128;
            auto automatic = [=](unsigned long long size) {
                return SpeedFormat::Select(size, SpeedUnit::AUTO, bytes, compact, -1);
            };
            assert(automatic(10*k-1).places == 2-compact);
            assert(automatic(10*k).places == 1-compact);
            assert(automatic(1000*k-1).unit == L'K');
            assert(automatic(1000*k).unit == L'M');
            assert(automatic(1000*k).places == 2-compact);
            assert(automatic(1024000*k).unit == L'G');
            assert(automatic(1024000*k).places == 2);
            for (int places = 0; places <= 8; ++places)
            {
                for (auto unit : {SpeedUnit::AUTO, SpeedUnit::KBPS, SpeedUnit::MBPS})
                {
                    auto speed = SpeedFormat::Select(1536*k, unit, bytes, compact, places);
                    assert(speed.places == places);
                    assert(speed.value == (unit == SpeedUnit::KBPS ? 1536.0 : 1.5));
                    assert(speed.unit == (unit == SpeedUnit::KBPS ? L'K' : L'M'));
                }
            }
        }
    }
    assert(SpeedFormat::Precision(100) == -1 && SpeedFormat::Precision(-2) == -1);

    PingMonitor ping(Probe);
    ping.Configure(L"", 1);
    assert(calls == 0 && ping.Delay() == -1);
    ping.Configure(L"old", 3600);
    assert(started.get_future().wait_for(3s) == std::future_status::ready);
    ping.Configure(L"new", 3600);
    releaseOld.set_value();
    assert(newStarted.get_future().wait_for(3s) == std::future_status::ready);
    assert(ping.Delay() == -1);
    releaseNew.set_value();
    for (int i = 0; ping.Delay() < 0 && i < 300; ++i)
        std::this_thread::sleep_for(10ms);
    assert(ping.Delay() == 0);
    PingHistory snapshot;
    assert(ping.Read(snapshot) && snapshot.Sent() == 1 && snapshot.Delay() == 0);
    assert(!ping.Read(snapshot));
    ping.Configure(L"new", 3600);
    assert(ping.Delay() == 0);
    ping.Configure(L"", 3600);
    assert(ping.Delay() == -1);
    assert(ping.Read(snapshot) && !snapshot.Sent());
    ping.Stop();
    assert(calls == 2);
}
