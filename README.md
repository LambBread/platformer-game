# Cube Dungeon

A platformer game written in C++ using [raylib](https://github.com/raysan5/raylib). Try to escape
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
- Linux-only: raylib 6.0+ recommended (older versions will likely work)
- Emscripten (optional)
- clang-format (optional)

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

```
Copyright (c) 2026 LambBread

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <https://www.gnu.org/licenses/>.
```

See [`LICENSE`](./LICENSE) for details.
