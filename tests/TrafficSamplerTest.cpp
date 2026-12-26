#include "../TrafficMonitor/TrafficSampler.h"
#include <cassert>
int main()
{
    TrafficSampler s;
    const auto boundary = 1ULL << 32;
    assert(s.Update({{1,{boundary-1,0}}, {2,{100,50}}}, 1000).bytes.in == 0);
    auto a = s.Update({{2,{5,70}}, {1,{boundary+7,10}}}, 1500);
    assert(a.bytes.in == 8 && a.bytes.out == 30 && a.rate.in == 16);
    assert(s.Update({{1,{boundary+9,10}}}, 1500).rate.in == 0);
    auto b = s.Update({{1,{boundary+11,10}}, {3,{900,0}}}, 2500);
    assert(b.bytes.in == 4 && b.rate.in == 4);
    s.Reset();
    assert(s.Update({{1,{100,100}}}, 90000).bytes.in == 0);
    assert(s.Update({}, 91000).bytes.out == 0);
    assert(s.Update({{1,{500,600}}}, 92000).bytes.out == 0);
    assert(s.Update({{1,{800,900}}}, 91000).rate.out == 0);
}
