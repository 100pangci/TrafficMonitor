#include "../TrafficMonitor/PdhHardwareQuery/GpuRecovery.h"
#include <cassert>
#include <limits>

using GpuSelection::Adapter;
const Adapter integrated{ L"i", L"Integrated", 1, 128 };
const Adapter discrete{ L"d", L"Discrete", 2, 8192 };

struct Memory
{
    std::vector<Adapter> devices{ integrated, discrete }, cached{ devices };
    bool stale{}, broken{};
    int reopens{};
    const Adapter* selected{};

    bool Stale() const { return stale; }
    bool Refresh(bool reopen)
    {
        stale = false;
        const bool changed = !GpuRecovery::SameAdapters(devices, cached);
        if (reopen || changed)
            ++reopens;
        cached = devices;
        return changed;
    }
    GpuSelection::Reading Sample(const std::wstring& key)
    {
        selected = GpuSelection::Choose(cached, key);
        GpuSelection::Reading result;
        result.preference = key;
        result.valid = selected && !broken;
        return result;
    }
    const Adapter* Selected() const { return selected; }
};

struct Engine
{
    int reopens{}, usage{};
    std::uint64_t requested{};
    bool warmup{}, broken{}, stale{};
    void Reopen() { ++reopens; stale = false; warmup = true; }
    void GetGpuUsage(int& value, const std::uint64_t* id)
    {
        requested = id ? *id : 0;
        if (!stale && !broken && !warmup)
            value = usage;
        warmup = false;
    }
};

int main()
{
    Memory memory;
    Engine engine;
    GpuRecovery::Sampler sampler;
    auto poll = [&](unsigned ms, bool display = false, bool devices = false, const wchar_t* key = L"d")
    {
        return sampler.Poll(ms, display, devices, key, memory, engine);
    };
    for (int i = 0; i < 20; ++i)
        assert(poll(i * 100).Usage(76) == 0);
    assert(!poll(2000, false, true).refreshSensors && engine.reopens == 0);

    // Driver disappears. Manual mode must never substitute integrated GPU load.
    memory.devices.pop_back();
    memory.stale = true;
    auto offline = poll(3000);
    assert(offline.refreshSensors && !offline.memory.valid && offline.Usage(42) == -1);
    assert(engine.reopens == 1 && memory.reopens == 1);
    poll(4000);
    poll(5000);
    // No arrival event. Rediscover by PCI key with a different LUID.
    memory.devices.push_back(discrete);
    memory.devices.back().luid = 99;
    auto warmup = poll(6000);
    assert(warmup.refreshSensors && warmup.memory.valid && warmup.Usage(42) == -1);
    engine.usage = 37;
    assert(poll(7000).Usage(-1) == 37 && engine.requested == 99);
    assert(engine.reopens == 2 && memory.reopens == 2);

    // Same-LUID driver reset, with repeated display events and automatic fallback.
    assert(poll(8000, true, false, L"").Usage(11) == 11);
    assert(poll(8200, true).Usage(88) == 37);
    assert(!poll(9500).refreshSensors && poll(10000).refreshSensors);
    assert(engine.reopens == 4);
    assert(poll(11000).usage == 37);
    memory.devices.back().luid = 101;
    assert(poll(12000, false, true).refreshSensors && engine.requested == 101);
    assert(poll(13000).usage == 37);

    // Missing VRAM on an otherwise working GPU never restarts engine queries.
    const int before = engine.reopens;
    memory.broken = true;
    for (int i = 0; i < 1200; ++i)
        assert(poll(14000 + 100 * i).usage == 37);
    assert(engine.reopens == before && memory.reopens > before && memory.reopens < before + 12);
    memory.broken = false;
    engine.broken = true;
    for (int i = 0; i < 5; ++i)
    {
        auto s = poll(140000 + 1000 * i, false, false, L"");
        assert(s.memory.valid && s.Usage(0) == 0 && s.Usage(100) == 100);
        assert(s.Usage(std::numeric_limits<float>::quiet_NaN()) == -1 && s.Usage(101) == -1);
    }
    assert(engine.reopens == before + 1);
    engine.broken = false;
    assert(poll(145000).usage == 37);

    // No messages or topology change. Only reopening can repair this handle.
    const int memoryBefore = memory.reopens;
    engine.stale = true;
    for (int i = 0; i < 3; ++i)
        assert(poll(146000 + i * 1000).usage == -1 && engine.stale);
    assert(poll(149000).usage == -1 && !engine.stale);
    assert(poll(150000).usage == 37 && memory.reopens == memoryBefore);

    GpuRecovery::Retry retry;
    std::uint64_t now = 0;
    for (const unsigned delay : { 2000, 4000, 8000, 16000, 30000, 30000 })
    {
        for (int i = 0; i < 3; ++i)
            retry.Observe(false);
        assert(retry.Due(now));
        for (int i = 0; i < 3; ++i)
            retry.Observe(false);
        now += delay;
        assert(!retry.Due(now - 1));
    }
    assert(retry.Due(now));

    GpuRecovery::Sensors sensors;
    for (int i = 0; i < 10; ++i)
        sensors.Observe(0, -1);
    assert(!sensors.Due(1000));
    for (int i = 0; i < 3; ++i)
        sensors.Observe(-1, 53);
    assert(sensors.Due(2000));
    sensors.Observe(0, 52);
    assert(!sensors.Due(5000));
}
