# Astronomical Julian Date Clock

The Julian Date assigns a continuous day count to astronomical instants. The conventional integer boundary is noon, historically convenient for keeping a night’s observations under one number. Its epoch is noon on 1 January 4713 BCE in the proleptic Julian calendar. The Julian calendar and the Julian Date serve separate purposes.

The InfiltratorOS clock resource `julian` implements the rules in the [Astronomical Julian Date Clock manual](docs/GUIDE.pdf). The PDF includes the historical convention, calculations, numerical limits, worked examples, vocabulary, public interface, reconstruction procedure and tests.

- [History, cultural use and regional variants](docs/HISTORY.md) · also in the [manual](docs/GUIDE.pdf#page=12) from page 12
- [Source history](SOURCE.md)

## Build and verify

Use a native GNU/Linux C++20 toolchain with Make, Bash and binutils. The public declarations are included. No Common source checkout or third-party development library is required for a normal build or test.

```sh
make -j2
make check
make audit-authorities
make sanitise
```

The portable resource is `build/Astronomical Julian Date Clock.so`. Use `make deb` in a clean Git checkout for the portable Debian package or `make native-deb` for profile-guided compilation. The existing release workflow retains its source and Common revision identities.

## Model boundary

The mapping assumes nominal POSIX days. An astronomical timestamp also needs a declared time scale such as UT1, TT or TDB. The displayed digits alone cannot recover that information. Five fractional places still represent steps of 0.864 seconds.

## Installed files

The portable and native packages install `/System/Libraries/Clocks/Astronomical Julian Date.so` and `/System/Resources/Manuals/Clocks/Astronomical Julian Date.pdf`. The package identifier remains `clock-julian`.
