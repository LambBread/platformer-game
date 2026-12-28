# Cube Dungeon

A platformer game written in C++. Try to escape
the maze.

Controls:

- `R` - go to start of level
- `O` - reset level
- `Z` - read dialogue
- arrow keys, `WASD` - move, jump
- space - jump

Controller input is also supported, as described in the main menu. 
*Only PlayStation controllers have been tested.*

## Building

*Note: macOS, \*BSD, and mobile operating systems are not yet supported. Currently, the only
supported platforms are Linux, Emscripten, and Windows. The only systems that have been tested
are NixOS with gcc, Emscripten on NixOS, and Windows with MinGW.*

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
- CMake >= 3.16, latest recommended
- A build system, e.g. Ninja, Make
- Emscripten (optional)
- clang-format (optional)
- raylib installed via system package manager (default), or
  set option `CD_USE_FETCHCONTENT` on (default on Emscripten and Windows)
- tomlplusplus installed via system package manager (default), or
  set option `CD_USE_FETCHCONTENT` on (default on Emscripten and Windows)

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

See [`LICENSE`](./LICENSE) and [`share/res/licenses`](./share/res/licenses) for details.
