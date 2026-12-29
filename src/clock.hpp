// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 1993-2026 Shannon Smith
#pragma once
#include "format.hpp"

namespace dial {

constexpr bool valid(Input) noexcept { return true; }


// Both supported units divide a UTC day evenly. The epoch includes half
// a day, so integer scaling also works before the zero of the Julian scale.
struct Reading { Time value; bool fine; };
constexpr Time unit(bool fine) noexcept { return fine ? 864'000 : 86'400'000; }
constexpr Reading read(Input x) noexcept
{
    const Time epoch = x.fine ? 244'058'750'000LL : 2'440'587'500LL;
    return {floor_div(x.us,unit(x.fine)) + epoch, x.fine};
}
constexpr std::uint32_t next(Input x) noexcept
{
    const Time step = unit(x.fine);
    return milliseconds(step - modulo(x.us,step));
}
static_assert(read({-2'440'587*day-day/2,0,true,0,0}).value == 0);

inline void write(Text &out, Reading v, bool vertical, const char *) noexcept
{
    out.append("JD");
    out.put(vertical ? '\n' : ' ');
    if (v.value < 0) out.put('-');
    const auto magnitude = static_cast<std::uint64_t>(v.value < 0 ? -v.value : v.value);
    const unsigned scale = v.fine ? 100000 : 1000;
    out.number(magnitude/scale);
    out.put('.');
    out.number(magnitude%scale,v.fine ? 5 : 3);
}
} // namespace dial
