# Astronomical Julian Date Clock

Julian Date (JD) is a continuous count of days and fractions of a day. Astronomers use it to compare observations without month or year boundaries.

At 00:00 UTC on 1 January 1970 the reading is JD 2440587.500. At noon it is JD 2440588.000. At 12:00 UTC on 1 January 2000 it is JD 2451545.000. The higher-precision mode displays five fractional digits.

## Version 1.0.13

The review reproduced no clock-specific defect in the previous build. The rewrite retains the documented display rules and checks refresh boundaries, failed calls and short output buffers.

This freestanding C++20 module implements the existing version 1 clock interface. It has no dynamic imports, startup constructors or runtime library dependencies. The pinned Common checkout supplies the public interface, test loader and packaging helpers. Neither build requires ICU.

## Build and test

Use a Linux checkout with Git, GNU Make, GCC and G++ with C++20 support, binutils, Bash and dpkg.

```sh
git submodule update --init --recursive
make -j4 check
make -j4 audit-authorities
make -j4 sanitise
```

Use `make deb` for portable amd64 and `make native-deb` for a trained native package. The release workflow tests rewrite branches. Publication runs only on main.

[Illustrated guide](docs/GUIDE.pdf) · [Clock model](docs/MODEL.md) · [Benchmarks](docs/COMPARISON.md) · [Verification](docs/VALIDATION.md) · [Packaging](docs/PACKAGING.md) · [Source history](SOURCE.md)
