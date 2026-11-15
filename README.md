# Cube Dungeon

A platformer game written in C++ using [raylib](https://github.com/raysan5/raylib).

Controls:

- `R` - go to start of level
- `Ctrl+R` - reset level
- `Z` - read dialogue
- arrow keys, `WASD` - move, jump
- space - jump

## Building

### Nix (recommended)

Install Nix with flake support enabled.

```bash
nix build

# Alternatively:
# nix develop
# make
```

### CMake

Install raylib, CMake, and `make` and type

```
make
```
