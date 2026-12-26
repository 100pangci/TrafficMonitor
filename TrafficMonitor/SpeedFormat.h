#pragma once

enum class SpeedUnit { AUTO, KBPS, MBPS };

struct SpeedFormat
{
    double value;
    wchar_t unit;
    int places;

    static int Precision(int places)
    {
        return places >= 0 && places <= 8 ? places : -1;
    }

    static SpeedFormat Select(unsigned long long bytes, SpeedUnit mode, bool byteUnit, bool compact, int places)
    {
        const double kb = static_cast<double>(bytes) / (byteUnit ? 1024 : 128);
        const bool automatic = mode == SpeedUnit::AUTO;
        int digits = Precision(places);
        if (mode == SpeedUnit::KBPS || (automatic && kb < 1000))
        {
            if (digits < 0)
                digits = (kb < 10 ? 2 : 1) - (compact ? 1 : 0);
            return { kb, L'K', digits };
        }
        if (!automatic || kb < 1024 * 1000)
            return { kb / 1024, L'M', digits < 0 ? (compact ? 1 : 2) : digits };
        return { kb / (1024 * 1024), L'G', digits < 0 ? 2 : digits };
    }
};
