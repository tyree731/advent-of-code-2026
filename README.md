# Advent of Code - 2026

This project is tracking my progress on the 2026 Advent of Code challenge, with me going for a full C++23 implementation.

# Configuring

- Install a C++ compiler (on macOS: `xcode-select --install`)
- Install [CMake](https://cmake.org/download/) and [Conan 2](https://docs.conan.io/2/installation.html) (on macOS: `brew install cmake conan`)
- Create a Conan profile and set it to C++23:

```
$ conan profile detect
```

Then set `compiler.cppstd=23` in `~/.conan2/profiles/default`.

# Building

This project uses Conan workspaces, so to build every project you simply run the following within the root project directory:

```
$ conan workspace build
```

To build a single day (along with the common libraries it depends on):

```
$ conan workspace build --pkg day01/0.1
```

For a debug build, add `-s build_type=Debug`.

# Running

Executables can be found in `./days/<day>/build/Release/` (or `build/Debug/` for debug builds). All solutions read their
inputs from standard input, so you'll need to pipe the input into the program. For example:

```
$ ./days/day01/build/Release/day01 < days/day01/test.txt
```

# Layout

- `libs/aoc-common/` - shared helpers (reading input, splitting lines, parsing numbers)
- `days/dayNN/` - one CLI per day
- `conanws.yml` - the list of workspace packages; add a new day with `conan workspace add days/dayNN`
