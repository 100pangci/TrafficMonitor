#include "../TrafficMonitor/PingHelper.h"
#include <cassert>

int main()
{
    assert(!CPingHelper::IsValidIP(L""));
    assert(!CPingHelper::IsValidIP(L"1.2.3.256"));
    assert(!CPingHelper::IsValidIP(L"example.org"));
    assert(CPingHelper::Ping(L"invalid") == -1);
    assert(CPingHelper::IsValidIP(L"127.0.0.1"));
    return CPingHelper::Ping(L"127.0.0.1") < 0 ? 1 : 0;
}
