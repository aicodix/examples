# CLAUDE.md

Small standalone programs that show how to use the
[dsp](https://github.com/aicodix/dsp) header-only library: FM demodulation,
interpolation, down conversion, the Hilbert transform and channel estimation.
README.md has one section per program.

The library is a sibling checkout found by `-I../dsp`, so clone it next to this
repository. Its CLAUDE.md describes its headers and their conventions. Fix
problems in the examples here and leave the library alone. When an example only
breaks because a dsp interface changed, adapt the example.

## Building and checking

```
make
make clean
```

Every program has its own target in the Makefile, and is listed in `all` and
`clean`. The default compiler is `clang++ -stdlib=libc++`. If libc++ is not
installed, run `make CXX=g++`. Build with both compilers when you can: each one
catches problems the other lets through. The build must have no errors and no
warnings under `-W -Wall`.

The flags are `-std=c++11 -O3 -ffast-math -fno-exceptions -fno-rtti
-march=native`. Newer clang deprecates `-Ofast`, so spell it out like this. So:

- don't use exceptions or RTTI;
- stay within C++11;
- stay correct under `-ffast-math`. Don't rely on NaN or infinity checks or a
  strict order of floating-point operations. The `NaN` that some programs print
  are only column separators for gnuplot.

There are no tests. Check a change by running the programs it touches:

- Plotting programs (`fdzp`, `hermite`, `hermite2`, `uniform`) print columns for
  the gnuplot command in README.md. Compare their output, or the plot, with
  the one before the change. Most use random data, so expect the same shape, not
  the same numbers.
- WAV tools (`cdc`, `hilbert`) take `OUTPUT INPUT [COMPLEX|POLAR|FREQ]`. Feed them
  a generated tone and check the result. For example, FREQ mode on a 6 kHz sine
  at 48 kHz gives 0.25 for `hilbert` and -0.5 for `cdc`, in units of the output
  Nyquist frequency.
- The FM receivers (`fmdemod`, `fmstereo`) need an `rtl_sdr` stream. Without
  one, check that they build.

Say how you checked a change.

## Includes

- Include the standard headers a program uses itself, such as `<cstring>` for
  `strcmp`. Don't rely on another header to pull them in.
- The dsp headers include no standard headers and leave unqualified calls such
  as `min`, `abs` or `sqrt` to the includer. Declare them before the dsp includes,
  for example `using std::min;` as in `nclms.cc` and `cdc.cc`.
- Include standard headers with angle brackets first, then the dsp headers with
  quotes.

## Code style

- Every file starts with a short C comment block: a one-line description,
  a blank line, then `Copyright <year> Ahmet Inan <inan@aicodix.de>`.
- Indent with tabs and use K&R braces. Keep the programs short and direct: a
  single `main()` and no abstraction an example does not need.
- A new program gets a Makefile target, an entry in `all` and `clean`, and a
  README.md section like the existing ones: a link to the source, a sentence with
  links to the relevant Wikipedia articles, and a usage line or gnuplot command,
  plus a PNG of the plot if it produces one.

## Workflow

- Work on the `master` branch.
- Commit messages are a single short lowercase line, such as
  "added option to output polar form" or "use new and simpler interface".
  There is no body and no trailers: no `Co-Authored-By`, no session links.
- Don't push. Deliver changes as a `git format-patch` patch for the maintainer
  to review and apply.
