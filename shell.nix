{ pkgs ? import <nixpkgs> {} }:

pkgs.mkShell {
  nativeBuildInputs = with pkgs; [
    pkg-config
    ninja
    clang-tools
    cmake
    gcc
  ];

  buildInputs = with pkgs; [
    libx11
    libx11.dev
    libxcursor
    libxrandr
    libxinerama
    libxi
    libGL
    raylib
  ];

  shellHook = ''
    echo "Raylib development environment loaded!"
    echo "Compiler: $(gcc --version | head -n 1)"
  '';
}
