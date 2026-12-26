#pragma once
#include "GpuSelection.h"

namespace GpuRecovery
{
    inline bool SameAdapters(const std::vector<GpuSelection::Adapter>& a,
                             const std::vector<GpuSelection::Adapter>& b)
    {
        if (a.size() != b.size())
            return false;
        for (std::size_t i = 0; i < a.size(); ++i)
            if (a[i].key != b[i].key || a[i].luid != b[i].luid)
                return false;
        return true;
    }

    // Allow PDH rate counters to warm up. Keep probing unsupported counters
    // at a bounded rate, independently of the other, working data sources.
    class Retry
    {
    public:
        void Observe(bool valid)
        {
            if (valid)
                *this = {};
            else if (misses < 3)
                ++misses;
        }

        bool Due(std::uint64_t now)
        {
            if (misses < 3 || now < next)
                return false;
            misses = 0;
            next = now + delay;
            delay = delay < 15000 ? delay * 2 : 30000;
            return true;
        }

    private:
        unsigned misses{};
        std::uint64_t next{}, delay{ 2000 };
    };

    // A successful library call can still lose just one GPU sensor.
    // Do not keep restarting a GPU that never supported that metric.
    class Sensors
    {
    public:
        void Observe(float usage, float temperature)
        {
            hadLoad |= usage >= 0;
            hadTemperature |= temperature >= 0;
            retry.Observe((!hadLoad || usage >= 0) && (!hadTemperature || temperature >= 0));
        }

        bool Due(std::uint64_t now) { return retry.Due(now); }

    private:
        Retry retry;
        bool hadLoad{}, hadTemperature{};
    };

    struct Sample
    {
        GpuSelection::Reading memory;
        int usage{ -1 };
        bool refreshSensors{};

        // Windows counters are tied to the current adapter. The hardware
        // library does not expose a LUID, so it is only a fallback in Auto.
        int Usage(float sensor) const
        {
            if (usage < 0 && memory.preference.empty() && sensor >= 0 && sensor <= 100)
                return static_cast<int>(sensor);
            return usage;
        }
    };

    // Owned by the sampling thread. No PDH or DXGI handles cross threads.
    class Sampler
    {
    public:
        template<class Memory, class Engine>
        Sample Poll(std::uint64_t now, bool displayChanged, bool devicesChanged,
                    const std::wstring& preference, Memory& memory, Engine& engine)
        {
            // Coalesce display resets, but keep the trailing notification.
            pendingDisplay |= displayChanged;
            const bool reload = memory.Stale() || (pendingDisplay && now >= nextDisplay);
            if (reload)
            {
                pendingDisplay = false;
                nextDisplay = now + 2000;
                engineRetry = {};
                memoryRetry = {};
            }
            const bool retryEngine = engineRetry.Due(now);
            const bool retryMemory = memoryRetry.Due(now);
            // Generic device notifications also include unrelated USB changes.
            // Recheck the topology without disturbing healthy GPU counters.
            const bool probe = reload || retryMemory || retryEngine || devicesChanged;
            const bool changed = probe && memory.Refresh(reload || retryMemory);
            if (reload || changed || retryEngine)
                engine.Reopen();

            Sample result;
            result.memory = memory.Sample(preference);
            const auto* adapter = memory.Selected();
            if (adapter || preference.empty())
                engine.GetGpuUsage(result.usage, adapter ? &adapter->luid : nullptr);
            engineRetry.Observe(result.usage >= 0);
            memoryRetry.Observe(adapter && result.memory.valid);
            result.refreshSensors = reload || changed;
            return result;
        }

    private:
        Retry engineRetry, memoryRetry;
        std::uint64_t nextDisplay{};
        bool pendingDisplay{};
    };
}
