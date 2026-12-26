#pragma once
#include <cstdint>
#include <map>

// Keep each interface's baseline independent of enumeration order and resets.
class TrafficSampler
{
public:
    using Count = std::uint64_t;
    struct Bytes { Count in{}, out{}; };
    using Snapshot = std::map<Count, Bytes>;
    struct Sample { Bytes bytes, rate; };

    Sample Update(const Snapshot& current, Count now)
    {
        Sample result{};
        if (now > last_tick)
        {
            const Count elapsed = now - last_tick;
            for (const auto& item : current)
            {
                auto prev = previous.find(item.first);
                if (prev == previous.end())
                    continue;
                if (item.second.in >= prev->second.in)
                    result.bytes.in += item.second.in - prev->second.in;
                if (item.second.out >= prev->second.out)
                    result.bytes.out += item.second.out - prev->second.out;
            }
            auto rate = [elapsed](Count bytes) {
                return bytes / elapsed * 1000 + (bytes % elapsed) * 1000 / elapsed;
            };
            result.rate = { rate(result.bytes.in), rate(result.bytes.out) };
        }
        if (now != last_tick || previous.empty())
        {
            previous = current;
            last_tick = now;
        }
        return result;
    }

    void Reset() { previous.clear(); last_tick = 0; }

private:
    Snapshot previous;
    Count last_tick{};
};
