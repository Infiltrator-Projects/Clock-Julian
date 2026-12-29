// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
// Test-only model. Deliberately does not include any provider header.
#include <bitset>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <numbers>
#include <string>

namespace reference {
using namespace std::chrono;
using Time = std::int64_t;
constexpr Time S=1'000'000, D=86'400*S;
struct Case { Time t; int z; bool fine; double lat,lon; };
inline Time wrap(Time x,Time d) { return (x%d+d)%d; }
inline std::string digits(Time x,int width=2)
{
    const auto s=std::to_string(x);
    return std::string(s.size()<static_cast<unsigned>(width) ? width-s.size() : 0,'0')+s;
}
inline std::string hms(Time t,bool fine)
{
    return digits(t/3600)+":"+digits(t/60%60)+(fine?":"+digits(t%60):"");
}
inline std::string expected_label(Case x)
{
    const Time unit=x.fine?100000:1000;
    const auto date=floor<days>(microseconds{x.t}).count();
    const auto scaled=(date+2440587)*unit+unit/2+wrap(x.t,D)*unit/D;
    return std::string(scaled<0?"JD -":"JD ")+std::to_string(std::abs(scaled)/unit)
        +"."+digits(std::abs(scaled)%unit,x.fine?5:3);
}
} // namespace reference
