#pragma once
#include <charconv>
#include <istream>
#include <string>
#include <string_view>
#include <vector>

namespace HistoryReader
{
    struct Day
    {
        int year{}, month{}, day{};
        unsigned long long up{}, down{};
        bool mixed{};
    };

    template<typename T>
    bool Number(std::string_view text, T& value)
    {
        if (text.empty())
            return false;
        const auto result = std::from_chars(text.data(), text.data() + text.size(), value);
        return result.ec == std::errc{} && result.ptr == text.data() + text.size();
    }

    inline bool ParseDay(std::string_view line, Day& record)
    {
        if (line.size() < 12 || line[4] != '/' || line[7] != '/' || line[10] != ' ' ||
            !Number(line.substr(0, 4), record.year) || record.year < 1900 || record.year > 3000 ||
            !Number(line.substr(5, 2), record.month) || record.month < 1 || record.month > 12 ||
            !Number(line.substr(8, 2), record.day) || record.day < 1 || record.day > 31)
            return false;
        line.remove_prefix(11);
        const auto slash = line.find('/');
        record.mixed = slash == std::string_view::npos;
        record.up = 0;
        if (record.mixed)
            return Number(line, record.down);
        return Number(line.substr(0, slash), record.up) && Number(line.substr(slash + 1), record.down);
    }

    // Never expose a truncated prefix as a complete history.
    inline bool Read(std::istream& input, std::vector<Day>& rows)
    {
        std::string line;
        if (!std::getline(input, line))
            return false;
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        size_t count{};
        if (line.size() < 10 || line.compare(0, 8, "lines: \"") || line.back() != '"' ||
            !Number(std::string_view(line).substr(8, line.size() - 9), count))
            return false;
        std::vector<Day> parsed;
        while (std::getline(input, line))
        {
            if (!line.empty() && line.back() == '\r')
                line.pop_back();
            if (line.empty())
                continue;
            Day day;
            if (!ParseDay(line, day))
                return false;
            parsed.push_back(day);
        }
        if (input.bad() || !input.eof() || parsed.size() != count)
            return false;
        rows.swap(parsed);
        return true;
    }
}
