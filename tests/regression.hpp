// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
// Compatibility observations from the release preceding this rewrite.
// Keep fixed evidence separate from the independent mathematical model.
#include <limits>
namespace observations {
struct Face {
    Input x;
    const char *language;
    size_t capacity;
    bool ok;
    const char *value;
    size_t length;
};
struct Tick { Input x; bool ok; uint32_t ms; };
inline uint32_t wait(const API *p,Input x) {
    context=x.time;
    uint32_t ms=0;
    REQUIRE(p->next_tick(p,x.time,x.offset,x.fine,x.north,x.east,&ms) && ms);
    return ms;
}
inline void reject(const API *p,Input x) {
    context=x.time;
    std::array<char,512> b{};
    b.fill('@');
    const auto clean=b;
    size_t n=147;
    uint32_t ms=347;
    REQUIRE(!p->format(p,"en",x.time,x.offset,x.fine,x.vertical,x.north,x.east,b.data(),b.size(),&n));
    REQUIRE(!p->next_tick(p,x.time,x.offset,x.fine,x.north,x.east,&ms));
    REQUIRE(n==147 && ms==347 && b==clean);
}
inline S guarded(const API *p,Input x,const char *tag) {
    context=x.time;
    return checked_text([&](char *b,size_t cap,size_t *len){
        return p->format(p,tag,x.time,x.offset,x.fine,x.vertical,x.north,x.east,b,cap,len);
    });
}
// The expected text comes from the independent model. A tick must be
// the first changing millisecond. An unavailable reading can retry at 60 s.
inline void transition(const API *p,Input x) {
    context=x.time;
    S mark=reading(x);
    REQUIRE(mark==show(p,x));
    auto stacked=x;
    stacked.vertical=true;
    expect(p,stacked);
    auto ms=wait(p,x);
    REQUIRE(ms<=86400000);
    if(x.time>INT64_MAX-I(ms)*1000) return;
    Input at=x; at.time+=I(ms)*1000;
    Input last=at;last.time-=1000;
    REQUIRE(show(p,last)==mark);
    if(mark.starts_with("N/A")) {
        REQUIRE(ms<=60000 && (ms==60000 || show(p,at)!=mark));
    } else REQUIRE(show(p,at)!=mark);
}
inline void repeat(const API *p) {
    std::array<Input,24> inputs{};
    std::array<S,24> values;
    std::array<uint32_t,24> timers{};
    for(int k=0;k<24;++k) {
        inputs[k]={k*7404013327LL-day,39600,-36.4,145.35,bool(k%2),bool(k&2)};
        values[k]=reading(inputs[k]);
        timers[k]=wait(p,inputs[k]);
    }
    concurrent([&](size_t i) {
        const auto k=i%inputs.size();
        REQUIRE(show(p,inputs[k])==values[k] && wait(p,inputs[k])==timers[k]);
    });
}
} // namespace observations
void regression(const API *p,bool extended) {
    using namespace observations;
    constexpr Time hour=3600*second;
    constexpr Time epoch=1704067200000000LL;
    (void)hour; (void)epoch;
    static constexpr Face faces[] = {
        {{INT64_MIN, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "JD -104311403.668", 17},
        {{INT64_MIN, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "JD -104311403.668", 17},
        {{INT64_MIN, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "JD -104311403.668", 17},
        {{INT64_MIN, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "JD\n-104311403.668", 17},
        {{INT64_MIN, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "JD\n-104311403.668", 17},
        {{INT64_MIN, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "JD\n-104311403.668", 17},
        {{INT64_MIN, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "JD -104311403.66731", 19},
        {{INT64_MIN, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "JD -104311403.66731", 19},
        {{INT64_MIN, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "JD -104311403.66731", 19},
        {{INT64_MIN, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "JD\n-104311403.66731", 19},
        {{INT64_MIN, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "JD\n-104311403.66731", 19},
        {{INT64_MIN, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "JD\n-104311403.66731", 19},
        {{INT64_MAX, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "JD 109192578.667", 16},
        {{INT64_MAX, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "JD 109192578.667", 16},
        {{INT64_MAX, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "JD 109192578.667", 16},
        {{INT64_MAX, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "JD\n109192578.667", 16},
        {{INT64_MAX, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "JD\n109192578.667", 16},
        {{INT64_MAX, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "JD\n109192578.667", 16},
        {{INT64_MAX, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "JD 109192578.66730", 18},
        {{INT64_MAX, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "JD 109192578.66730", 18},
        {{INT64_MAX, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "JD 109192578.66730", 18},
        {{INT64_MAX, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "JD\n109192578.66730", 18},
        {{INT64_MAX, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "JD\n109192578.66730", 18},
        {{INT64_MAX, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "JD\n109192578.66730", 18},
        {{-1, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "JD 2440587.499", 14},
        {{-1, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "JD 2440587.499", 14},
        {{-1, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "JD 2440587.499", 14},
        {{-1, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "JD\n2440587.499", 14},
        {{-1, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "JD\n2440587.499", 14},
        {{-1, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "JD\n2440587.499", 14},
        {{-1, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "JD 2440587.49999", 16},
        {{-1, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "JD 2440587.49999", 16},
        {{-1, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "JD 2440587.49999", 16},
        {{-1, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "JD\n2440587.49999", 16},
        {{-1, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "JD\n2440587.49999", 16},
        {{-1, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "JD\n2440587.49999", 16},
        {{0, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "JD 2440587.500", 14},
        {{0, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "JD 2440587.500", 14},
        {{0, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "JD 2440587.500", 14},
        {{0, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "JD\n2440587.500", 14},
        {{0, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "JD\n2440587.500", 14},
        {{0, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "JD\n2440587.500", 14},
        {{0, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "JD 2440587.50000", 16},
        {{0, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "JD 2440587.50000", 16},
        {{0, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "JD 2440587.50000", 16},
        {{0, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "JD\n2440587.50000", 16},
        {{0, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "JD\n2440587.50000", 16},
        {{0, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "JD\n2440587.50000", 16},
        {{946728000000000LL, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "JD 2451545.000", 14},
        {{946728000000000LL, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "JD 2451545.000", 14},
        {{946728000000000LL, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "JD 2451545.000", 14},
        {{946728000000000LL, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "JD\n2451545.000", 14},
        {{946728000000000LL, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "JD\n2451545.000", 14},
        {{946728000000000LL, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "JD\n2451545.000", 14},
        {{946728000000000LL, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "JD 2451545.00000", 16},
        {{946728000000000LL, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "JD 2451545.00000", 16},
        {{946728000000000LL, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "JD 2451545.00000", 16},
        {{946728000000000LL, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "JD\n2451545.00000", 16},
        {{946728000000000LL, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "JD\n2451545.00000", 16},
        {{946728000000000LL, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "JD\n2451545.00000", 16},
        {{1793102400000000LL, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "JD 2461341.000", 14},
        {{1793102400000000LL, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "JD 2461341.000", 14},
        {{1793102400000000LL, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "JD 2461341.000", 14},
        {{1793102400000000LL, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "JD\n2461341.000", 14},
        {{1793102400000000LL, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "JD\n2461341.000", 14},
        {{1793102400000000LL, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "JD\n2461341.000", 14},
        {{1793102400000000LL, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "JD 2461341.00000", 16},
        {{1793102400000000LL, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "JD 2461341.00000", 16},
        {{1793102400000000LL, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "JD 2461341.00000", 16},
        {{1793102400000000LL, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "JD\n2461341.00000", 16},
        {{1793102400000000LL, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "JD\n2461341.00000", 16},
        {{1793102400000000LL, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "JD\n2461341.00000", 16},
        {{-2208943503210877LL, INT32_MIN, 35, 135, false, false}, nullptr, 512, true, "JD 2415021.024", 14},
        {{-2208943503210877LL, INT32_MIN, 35, 135, false, true}, nullptr, 512, true, "JD\n2415021.024", 14},
        {{-2208943503210877LL, INT32_MIN, 35, 135, true, false}, nullptr, 512, true, "JD 2415021.02426", 16},
        {{-2208943503210877LL, INT32_MIN, 35, 135, true, true}, nullptr, 512, true, "JD\n2415021.02426", 16},
        {{-2179154203483188LL, 3600, 51.5, -0.1, false, true}, nullptr, 512, true, "JD\n2415365.807", 14},
        {{-2179154203483188LL, 3600, 51.5, -0.1, true, false}, nullptr, 512, true, "JD 2415365.80783", 16},
        {{-2179154203483188LL, 3600, 51.5, -0.1, true, true}, nullptr, 512, true, "JD\n2415365.80783", 16},
        {{-1404601749546339LL, 19800, 90, 180, false, true}, nullptr, 512, true, "JD\n2424330.535", 14},
        {{-1404601749546339LL, 19800, 90, 180, true, false}, nullptr, 512, true, "JD 2424330.53530", 16},
        {{-1404601749546339LL, 19800, 90, 180, true, true}, nullptr, 512, true, "JD\n2424330.53530", 16},
        {{-761759134940378LL, 19800, -37.8, 144.9, false, true}, nullptr, 512, true, "JD\n2431770.843", 14},
        {{-761759134940378LL, 19800, -37.8, 144.9, true, false}, nullptr, 512, true, "JD 2431770.84334", 16},
        {{-761759134940378LL, 19800, -37.8, 144.9, true, true}, nullptr, 512, true, "JD\n2431770.84334", 16},
        {{13348279834277LL, 50400, 65, 20, false, false}, nullptr, 512, true, "JD 2440741.993", 14},
        {{13348279834277LL, 50400, 65, 20, true, false}, nullptr, 512, true, "JD 2440741.99397", 16},
        {{13348279834277LL, 50400, 65, 20, true, true}, nullptr, 512, true, "JD\n2440741.99397", 16},
        {{806048594475515LL, 50400, -90, -180, false, false}, nullptr, 512, true, "JD 2449916.766", 14},
        {{806048594475515LL, 50400, -90, -180, true, false}, nullptr, 512, true, "JD 2449916.76613", 16},
        {{806048594475515LL, 50400, -90, -180, true, true}, nullptr, 512, true, "JD\n2449916.76613", 16},
        {{938781296789123LL, INT32_MAX, 0, 0, false, false}, nullptr, 512, true, "JD 2451453.024", 14},
        {{938781296789123LL, INT32_MAX, 0, 0, true, false}, nullptr, 512, true, "JD 2451453.02426", 16},
        {{938781296789123LL, INT32_MAX, 0, 0, true, true}, nullptr, 512, true, "JD\n2451453.02426", 16},
        {{967811696789123LL, 0, -65, -20, false, false}, nullptr, 512, true, "JD 2451789.024", 14},
        {{967811696789123LL, 0, -65, -20, false, true}, nullptr, 512, true, "JD\n2451789.024", 14},
        {{967811696789123LL, 0, -65, -20, true, true}, nullptr, 512, true, "JD\n2451789.02426", 16},
        {{999002096789123LL, INT32_MIN, 35, 135, false, false}, nullptr, 512, true, "JD 2452150.024", 14},
        {{999002096789123LL, INT32_MIN, 35, 135, false, true}, nullptr, 512, true, "JD\n2452150.024", 14},
        {{999002096789123LL, INT32_MIN, 35, 135, true, true}, nullptr, 512, true, "JD\n2452150.02426", 16},
        {{1264355547871228LL, 19800, 51.5, -0.1, false, false}, nullptr, 512, true, "JD 2455221.244", 14},
        {{1264355547871228LL, 19800, 51.5, -0.1, false, true}, nullptr, 512, true, "JD\n2455221.244", 14},
        {{1264355547871228LL, 19800, 51.5, -0.1, true, true}, nullptr, 512, true, "JD\n2455221.24476", 16},
        {{1711974896789123LL, INT32_MAX, 90, 180, false, false}, nullptr, 512, true, "JD 2460402.024", 14},
        {{1711974896789123LL, INT32_MAX, 90, 180, false, true}, nullptr, 512, true, "JD\n2460402.024", 14},
        {{1711974896789123LL, INT32_MAX, 90, 180, true, true}, nullptr, 512, true, "JD\n2460402.02426", 16},
        {{1743165296789123LL, INT32_MIN, -37.8, 144.9, false, false}, nullptr, 512, true, "JD 2460763.024", 14},
        {{1743165296789123LL, INT32_MIN, -37.8, 144.9, false, true}, nullptr, 512, true, "JD\n2460763.024", 14},
        {{1743165296789123LL, INT32_MIN, -37.8, 144.9, true, false}, nullptr, 512, true, "JD 2460763.02426", 16},
        {{1772282096789123LL, INT32_MIN, 65, 20, false, false}, nullptr, 512, true, "JD 2461100.024", 14},
        {{1772282096789123LL, INT32_MIN, 65, 20, false, true}, nullptr, 512, true, "JD\n2461100.024", 14},
        {{1772282096789123LL, INT32_MIN, 65, 20, true, false}, nullptr, 512, true, "JD 2461100.02426", 16},
        {{1833021296789123LL, 0, -90, -180, false, false}, nullptr, 512, true, "JD 2461803.024", 14},
        {{1833021296789123LL, 0, -90, -180, false, true}, nullptr, 512, true, "JD\n2461803.024", 14},
        {{1833021296789123LL, 0, -90, -180, true, false}, nullptr, 512, true, "JD 2461803.02426", 16},
        {{1880832105153851LL, -43200, 0, 0, false, false}, nullptr, 512, true, "JD 2462356.390", 14},
        {{1880832105153851LL, -43200, 0, 0, false, true}, nullptr, 512, true, "JD\n2462356.390", 14},
        {{1880832105153851LL, -43200, 0, 0, true, false}, nullptr, 512, true, "JD 2462356.39010", 16},
        {{1880832105153851LL, -43200, 0, 0, true, true}, nullptr, 512, true, "JD\n2462356.39010", 16},
        {{2532083696789123LL, 50400, -65, -20, false, true}, nullptr, 512, true, "JD\n2469894.024", 14},
        {{2532083696789123LL, 50400, -65, -20, true, false}, nullptr, 512, true, "JD 2469894.02426", 16},
        {{2532083696789123LL, 50400, -65, -20, true, true}, nullptr, 512, true, "JD\n2469894.02426", 16},
        {{2671611918726149LL, 3600, 35, 135, false, true}, nullptr, 512, true, "JD\n2471508.934", 14},
        {{2671611918726149LL, 3600, 35, 135, true, false}, nullptr, 512, true, "JD 2471508.93424", 16},
        {{2671611918726149LL, 3600, 35, 135, true, true}, nullptr, 512, true, "JD\n2471508.93424", 16},
        {{3401592725921722LL, 3600, 51.5, -0.1, false, true}, nullptr, 512, true, "JD\n2479957.786", 14},
        {{3401592725921722LL, 3600, 51.5, -0.1, true, false}, nullptr, 512, true, "JD 2479957.78617", 16},
        {{3401592725921722LL, 3600, 51.5, -0.1, true, true}, nullptr, 512, true, "JD\n2479957.78617", 16},
        {{4074714011293492LL, 0, 90, 180, false, true}, nullptr, 512, true, "JD\n2487748.541", 14},
        {{4074714011293492LL, 0, 90, 180, true, false}, nullptr, 512, true, "JD 2487748.54179", 16},
        {{4074714011293492LL, 0, 90, 180, true, true}, nullptr, 512, true, "JD\n2487748.54179", 16},
        {{4104822896789123LL, -43200, -37.8, 144.9, false, false}, nullptr, 512, true, "JD 2488097.024", 14},
        {{4104822896789123LL, -43200, -37.8, 144.9, true, false}, nullptr, 512, true, "JD 2488097.02426", 16},
        {{4104822896789123LL, -43200, -37.8, 144.9, true, true}, nullptr, 512, true, "JD\n2488097.02426", 16},
        {{INT64_MIN, 19800, 65, 20, false, false}, nullptr, 512, true, "JD -104311403.668", 17},
        {{INT64_MIN, 19800, 65, 20, true, false}, nullptr, 512, true, "JD -104311403.66731", 19},
        {{INT64_MIN, 19800, 65, 20, true, true}, nullptr, 512, true, "JD\n-104311403.66731", 19},
        {{INT64_MAX, 19800, -65, -20, false, false}, nullptr, 512, true, "JD 109192578.667", 16},
        {{INT64_MAX, 19800, -65, -20, true, false}, nullptr, 512, true, "JD 109192578.66730", 18},
        {{INT64_MAX, 19800, -65, -20, true, true}, nullptr, 512, true, "JD\n109192578.66730", 18},
        {{-210866803200000000LL, -43200, 90, 180, false, false}, nullptr, 512, true, "JD -0.500", 9},
        {{-210866803200000000LL, -43200, 90, 180, false, true}, nullptr, 512, true, "JD\n-0.500", 9},
        {{-210866803200000000LL, -43200, 90, 180, true, true}, nullptr, 512, true, "JD\n-0.50000", 11},
        {{-210866760000000001LL, 0, -90, -180, false, false}, nullptr, 512, true, "JD -0.001", 9},
        {{-210866760000000001LL, 0, -90, -180, false, true}, nullptr, 512, true, "JD\n-0.001", 9},
        {{-210866760000000001LL, 0, -90, -180, true, true}, nullptr, 512, true, "JD\n-0.00001", 11},
        {{-3506760000000000LL, 19800, 35, 135, false, false}, nullptr, 512, true, "JD 2400000.000", 14},
        {{-3506760000000000LL, 19800, 35, 135, false, true}, nullptr, 512, true, "JD\n2400000.000", 14},
        {{-3506760000000000LL, 19800, 35, 135, true, true}, nullptr, 512, true, "JD\n2400000.00000", 16},
        {{-3506716800000001LL, 19800, -37.8, 144.9, false, false}, nullptr, 512, true, "JD 2400000.499", 14},
        {{-3506716800000001LL, 19800, -37.8, 144.9, false, true}, nullptr, 512, true, "JD\n2400000.499", 14},
        {{-3506716800000001LL, 19800, -37.8, 144.9, true, true}, nullptr, 512, true, "JD\n2400000.49999", 16},
        {{-210866803200000000LL, 0, 0, 0, true, false}, nullptr, 512, true, "JD -0.50000", 11},
    };
    static constexpr Tick ticks[] = {
        {{INT64_MIN, 39600, -36.4, 145.4, false, false}, true, 25976},
        {{INT64_MIN, 39600, -36.4, 145.4, true, false}, true, 56},
        {{INT64_MAX, 39600, -36.4, 145.4, false, false}, true, 60425},
        {{INT64_MAX, 39600, -36.4, 145.4, true, false}, true, 809},
        {{-1, 39600, -36.4, 145.4, false, false}, true, 1},
        {{-1, 39600, -36.4, 145.4, true, false}, true, 1},
        {{0, 39600, -36.4, 145.4, false, false}, true, 86400},
        {{0, 39600, -36.4, 145.4, true, false}, true, 864},
        {{946728000000000LL, 39600, -36.4, 145.4, false, false}, true, 86400},
        {{946728000000000LL, 39600, -36.4, 145.4, true, false}, true, 864},
        {{1793102400000000LL, 39600, -36.4, 145.4, false, false}, true, 86400},
        {{1793102400000000LL, 39600, -36.4, 145.4, true, false}, true, 864},
    };
    for (const auto &r : faces) {
        auto x=r.x;
        context=x.time;
        std::array<char,514> b;
        b.fill('!');
        const auto clean=b;
        size_t n=123456789;
        REQUIRE(r.capacity<=512);
        bool ok=p->format(p,r.language,x.time,x.offset,x.fine,x.vertical,x.north,x.east,
                          b.data()+1,r.capacity,&n);
        REQUIRE(ok==r.ok && n==r.length);
        if(ok) {
            REQUIRE(n<r.capacity && n==std::strlen(r.value));
            REQUIRE(std::memcmp(b.data()+1,r.value,n+1)==0);
            REQUIRE(b.front()=='!' && b[n+2]=='!');
        } else REQUIRE(b==clean);
    }
    for (const auto &r : ticks) {
        auto x=r.x;
        context=x.time;
        uint32_t delay=123456789;
        REQUIRE(p->next_tick(p,x.time,x.offset,x.fine,x.north,x.east,&delay)==r.ok);
        REQUIRE(delay==r.ms);
    }
    const char *tags[]={nullptr,"","en_AU","ja_JP","zh_TW","zh-Hant-HK","ko_KR","ar_EG",
                        "ru_RU","it_IT","fr_FR","pt_BR","de_DE","es_ES","ZH-TW","jaunty"};
    for(auto tag:tags) for(bool fine:{false,true}) for(bool v:{false,true}) {
        Input x{1798540215111222LL,19800,-36.4,145.35,fine,v};
        REQUIRE(guarded(p,x,tag)==show(p,x,tag));
        REQUIRE(wait(p,x)>0);
    }
    for(double x : {std::numeric_limits<double>::infinity(),std::nan("")}) {
        if(latitude) reject(p,{0,0,x,0,false,false});
        if(longitude) reject(p,{0,0,0,x,true,false});
    }
    for (bool fine:{false,true}) for(bool v:{false,true}) {
        for (Input x : {Input{0,0,0,0,fine,v},Input{epoch,0,90,0,fine,v},Input{-1,0,-36.4,145.4,fine,v}})
            REQUIRE(guarded(p,x,"en")==reading(x));
    }
    std::printf("Matched %zu fixed cases and storage boundaries\n",std::size(faces)+std::size(ticks));
    repeat(p);
    // Two deterministic sweeps include the Gregorian century exceptions,
    // extreme offsets, both poles and fractionally displaced observations.
    for (int run=0;run<=(extended?1:0);++run) {
        uint64_t state=20261230;
        const int zone[]={0,19800,39600,-43200,50400,INT32_MIN,INT32_MAX,1234};
        for(int i=0;i<(run?146097:1827);++i) {
            state=state*6364136223846793005ULL+1442695040888963407ULL;
            Time u=(Time(i)+(run?-62091:18628))*day+Time(state%day);
            double y=i%13 ? (int(state%17801)-8900)*0.01 : 90.;
            double z=i%17 ? (int((state>>20)%36001)-18000)*0.01 : -180.;
            for(bool fine:{false,true}) transition(p,{u,zone[i%8],y,z,fine,false});
        }
    }
    for (Time j:{-25567,-1,0,10957,11016,19723,20089,47482})
        for(int d:{-60000001,-1000000,-1001,-1000,-1,0,1,1000,999999,60000000})
            for(bool fine:{false,true}) transition(p,{j*day+d,39600,-36.4,145.35,fine,false});

    constexpr I units=100000;
    for(I k=0;k<units;++k) {
        I edge=(day*k+units-1)/units;
        for(int d:{-1,0,1}) transition(p,{edge+d,0,-36.4,145.35,true,false});
    }
    for(I t:{INT64_MIN,INT64_MAX}) for(int z:{INT32_MIN,INT32_MAX})
        transition(p,{t,z,-36.4,145.35,true,false});
    I zero=-2440587*day-day/2;
    REQUIRE(show(p,{zero-1,0,0,0,true,false})=="JD -0.00001");
    REQUIRE(show(p,{zero,0,0,0,false,false})=="JD 0.000");
    REQUIRE(show(p,{946728000000000LL,0,0,0,false,false})=="JD 2451545.000");
}
