#include "../TrafficMonitor/PdhHardwareQuery/GpuSelection.h"
#include "../TrafficMonitor/HistoryReader.h"
#include "../TrafficMonitor/PingHistory.h"
#include <cassert>
#include <sstream>

struct Counter
{
    std::wstring name;
    double value;
};

int main()
{
    using namespace GpuSelection;
    constexpr std::uint64_t GiB = 1ULL << 30;
    std::vector<Adapter> adapters{
        {L"igpu", L"Integrated", 2, GiB},
        {L"dgpu", L"Discrete", 0xABC00000001ULL, 8 * GiB}
    };
    const auto* selected = Choose(adapters, L"");
    assert(selected && selected->key == L"dgpu");
    assert(!Choose(adapters, L"unplugged"));
    assert(Matches(L"pid_16_luid_0x00000abc_0x00000001_phys_0_eng_0_engtype_3D", selected->luid));
    assert(!Matches(L"luid_0xABC_0x00000001_phys_", selected->luid));
    assert(!Matches(L"luid_0x0_0x000000002_phys_0", 2));
    const std::vector<Counter> values{
        {L"luid_0x00000ABC_0x00000001_phys_0", 7.5 * GiB},
        {L"luid_0x00000abc_0x00000001_phys_1", 0.25 * GiB},
        {L"luid_0x00000000_0x00000002_phys_0", 0.50 * GiB},
        {L"_Total", 8.25 * GiB},
        {L"luid_0x00000abc_0x1_phys_2", -1}
    };
    Reading reading{};
    assert(reading.Percent() == -1);
    reading.total = selected->dedicated;
    reading.valid = Sum(values, selected->luid, reading.used);
    assert(reading.valid && reading.used == 31 * GiB / 4 && reading.Percent() == 97);
    assert(Sum(values, Choose(adapters, L"igpu")->luid, reading.used) && reading.used == GiB / 2);
    assert(!Sum(values, 42, reading.used));
    const std::vector<Counter> idle{{L"luid_0x0_0x2_phys_0", 0}};
    assert(Sum(idle, 2, reading.used) && !reading.used);

    PingHistory ping;
    assert(ping.Loss() < 0);
    ping.Add(-2);  // local ICMP setup error
    assert(!ping.Sent());
    ping.Add(-1);
    ping.Add(0);
    assert(ping.Loss() == 50 && ping.Delay() == 0);
    for (int i = 0; i < 59; ++i)
        ping.Add(10);
    assert(ping.samples.size() == 60 && ping.Loss() == 0 && ping.Sent() == 60);
    ping.Reset();
    assert(ping.Delay() == -1 && !ping.Sent());
    for (int i = 0; i < 61; ++i)
        ping.Add(-1);
    assert(ping.Lost() == 60 && ping.Loss() == 100);

    std::vector<HistoryReader::Day> rows;
    std::istringstream good("lines: \"2\"\r\n2026/12/26 0/0\r\n2026/12/25 4294967297\r\n");
    assert(HistoryReader::Read(good, rows));
    assert(rows.size() == 2 && rows[1].mixed && rows[1].down == 4294967297ULL);
    for (const char* input : {"", "lines: \"2\"\n2026/12/26 1/2\n", "lines: \"1\"\n2026/12/26 4/",
                              "lines: \"1\"\n2026/12/26 -1", "lines: \"1\"\n2026/12/26 18446744073709551616"})
    {
        std::istringstream bad(input);
        assert(!HistoryReader::Read(bad, rows));
        assert(rows.size() == 2 && rows[1].down == 4294967297ULL);
    }
    std::istringstream failed;
    failed.setstate(std::ios::badbit);
    assert(!HistoryReader::Read(failed, rows));
}
