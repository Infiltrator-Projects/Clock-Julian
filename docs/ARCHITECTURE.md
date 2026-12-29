# How the clock works

The [entry points](../src/provider.cpp) expose immutable metadata and two callbacks. The provider validates input before calculating a reading. The [formatter](../src/format.hpp) measures the UTF-8 bytes before committing any output. A buffer needs the entire label plus its final zero byte. Failed calls preserve the previous buffer and length.

[Clock rules](../src/clock.hpp) select the next visible transition from the supplied instant. Timers are positive integral milliseconds. All evaluation state is private to the call. There is no heap, file access, global locale or background polling thread.

Split Unix microseconds into floor-divided days and a nonnegative phase. Add the epoch day 2440587, advance the integer day when UTC phase reaches noon, and shift the fractional phase by half a day modulo one day. Floor the fraction at 1000 or 100000 ticks per day. Format the signed scaled value and schedule the next exact tick with upward millisecond rounding.

[The ABI check](../tools/check-elf.sh) fails the build on unexpected exports, imports, shared libraries or startup hooks. The final Debian payload is extracted and tested again.
