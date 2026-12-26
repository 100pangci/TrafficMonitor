#include "stdafx.h"
#include "PdhHardwareQuery/GpuMemory.h"
#include "PdhHardwareQuery/GpuUsage.h"
#include "PdhHardwareQuery/GpuRecovery.h"
#include <cassert>

class TestQuery : public CPdhQuery
{
public:
    TestQuery() : CPdhQuery(L"invalid counter path") {}
    void Exercise()
    {
        assert(!isInitialized && !query && !counter);
        // A real wildcard counter available even on headless Windows runners.
        fullCounterPath = L"\\Process(*)\\ID Process";
        for (int i = 0; i < 3; ++i)
        {
            Reopen();
            std::vector<CounterValueItem> items;
            for (int attempt = 0; attempt < 10 && !QueryValues(items); ++attempt)
                Sleep(50);
            assert(!items.empty());
            Close();
            assert(!query && !counter && !isInitialized && !QueryValues(items));
        }
    }
};

int main()
{
    TestQuery().Exercise();
    CGpuMemory memory;
    CPdhGPUUsage engine;
    GpuRecovery::Sampler sampler;
    for (int i = 0; i < 5; ++i)
    {
        const auto sample = sampler.Poll(i * 3000, true, true, L"missing-device", memory, engine);
        assert(sample.refreshSensors && !sample.memory.valid && sample.Usage(50) == -1);
    }
}
