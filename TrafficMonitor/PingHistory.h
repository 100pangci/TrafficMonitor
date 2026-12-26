#pragma once
#include <algorithm>
#include <vector>

struct PingHistory
{
    static constexpr int Capacity = 60;
    std::vector<int> samples;
    unsigned revision{};

    void Reset()
    {
        samples.clear();
        ++revision;
    }

    void Add(int delay)
    {
        if (samples.size() == Capacity)
            samples.erase(samples.begin());
        samples.push_back(delay);
        ++revision;
    }

    int Delay() const { return samples.empty() ? -1 : samples.back(); }
    int Lost() const { return static_cast<int>(std::count(samples.begin(), samples.end(), -1)); }
    int Sent() const { return static_cast<int>(std::count_if(samples.begin(), samples.end(), [](int v) { return v >= -1; })); }
    double Loss() const
    {
        const int sent = Sent();
        return sent ? 100.0 * Lost() / sent : -1.0;
    }
};
