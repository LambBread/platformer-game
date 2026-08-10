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
    xorg.libX11
    xorg.libX11.dev
    xorg.libXcursor
    xorg.libXrandr
    xorg.libXinerama
    xorg.libXi
    libGL
  ];

  shellHook = ''
    echo "Raylib development environment loaded!"
    echo "Compiler: $(gcc --version | head -n 1)"
  '';
}
