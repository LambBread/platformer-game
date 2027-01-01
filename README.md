# Cube Dungeon

A platformer game written in C++. Try to escape the maze.

Controls:

- `R` - go to start of level
- `O` - reset level
- `Z` - read dialogue
- arrow keys, `WASD` - move, jump
- space - jump

Controller input is also supported, as described in the main menu. 
*Only PlayStation controllers have been tested.*

## Building

### Support

Cube Dungeon officially supports Windows, macOS (untested), 
Linux, FreeBSD, and Emscripten, and theoretically any platform
supporting raylib and tomlplusplus.

The systems that have been tested are:

 - Windows 11 25H2 with MSVC (VS 2026)
 - Windows 11 25H2 with MinGW gcc 16.2
 - Debian 13 with gcc 14.2
 - Ubuntu 26.04 with gcc 15.2
 - NixOS 26.05/26.11/27.05 with gcc 16.2
 - Arch Linux with gcc 16.2
 - FreeBSD 15.2 with clang 21.1
 - Emscripten

### Nix (recommended)

Prerequisites:

- Nix package manager, with flakes enabled

At the root of the project, run:

```bash
nix build

# Alternatively:
# nix develop
# make
```

To build for the web, run:
```bash
nix develop
make em_build
```

### CMake

Prerequisites:

- A C++ compiler supporting C++20 or later
- CMake >= 3.28, latest recommended
- A build system, e.g. Ninja, Make
- Git, if `CD_USE_FETCHCONTENT` is on (default)
- Emscripten (optional)
- clang-format (optional)
- raylib >= 5.5 installed via system package manager if option 
  `CD_USE_FETCHCONTENT` is off
- tomlplusplus v3 installed via system package manager if
  option `CD_USE_FETCHCONTENT` is off

At the root of the project, run:

```bash
cmake -S . -B build -GNinja -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

For the web, run:

```bash
emcmake cmake -S . -B build -GNinja -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

## License

Cube Dungeon's source code is under the GPLv3-or-later and its assets are under CC-BY-SA-4.0.

Third Party Licenses:

- [raylib](https://github.com/raysan5/raylib) by Ramon Santamaria (Zlib license)
- [tomlplusplus](https://github.com/marzer/tomlplusplus) by Mark Gillard (MIT license)

See [`LICENSE`](./LICENSE), [`share/CubeDungeon/res/licenses`](./share/CubeDungeon/res/licenses),
and [`share/CubeDungeon/COPYRIGHT.md`](./share/CubeDungeon/COPYRIGHT.md) for details.
