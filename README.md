# Advent of Code - 2026

This project is tracking my progress on the 2026 Advent of Code challenge, with me going for a full C++23 implementation.

# Configuring

- Install a C++ compiler (on macOS: `xcode-select --install`)
- Install [Meson](https://mesonbuild.com/Getting-meson.html) and [Ninja](https://ninja-build.org/) (on macOS: `brew install meson ninja`)

Then, from the root project directory, create the release and debug build directories (Catch2 is downloaded
automatically on the first setup):

```
$ meson setup build/release --buildtype=release
$ meson setup build/debug --buildtype=debug
```

# Building

```
$ meson compile -C build/release
```

Use `build/debug` instead for a debug build.

# Testing

```
$ meson test -C build/release
```

Add `--print-errorlogs` to see Catch2's output for failing tests.

# Running

Executables can be found in `./build/release/days/<day>/<day>` (or `build/debug/...`). All solutions read their
inputs from standard input, so you'll need to pipe the input into the program. For example:

```
$ ./build/release/days/day01/day01 --part 2 < days/day01/test.txt
```

The `.zed/` folder has tasks to set up, build and test, plus run tasks and debugger configurations for each day
(`dayNN part 1|2`) that feed in that day's `test.txt`.

# Adding a day

1. Create `days/day03/src/main.cpp`, plus `days/day03/test.txt` for the puzzle's example input
2. Create `days/day03/meson.build` containing:

   ```
   executable(day, 'src/main.cpp', dependencies: aoc_common_dep)
   ```

3. Add `'day03'` to the `days` list in the root `meson.build`

# Layout

- `meson.build` - the project, and the list of days
- `libs/aoc-common/` - shared helpers (reading input, splitting lines, parsing numbers) and their Catch2 tests
- `days/dayNN/` - one CLI per day (`src/main.cpp`, `meson.build`, `test.txt`)
- `subprojects/catch2.wrap` - Catch2, fetched by Meson from WrapDB
