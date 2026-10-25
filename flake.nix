{
    description = "A work in progress platformer game.";
    inputs = {
        nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";
        flake-utils.url = "github:numtide/flake-utils";
        lipsum-cpp.url = "github:LambBread/lipsum-cpp";
        lipsum-cpp.inputs.nixpkgs.follows = "nixpkgs";
    };

    outputs =
        {
            self,
            nixpkgs,
            flake-utils,
            lipsum-cpp
        }:
        flake-utils.lib.eachDefaultSystem (
            system:
            let
                pkgs = import nixpkgs { inherit system; };
                gameThing = pkgs.stdenv.mkDerivation {
                    pname = "game-thing";
                    version = "0.1.4";
                    src = ./.;
                    nativeBuildInputs = with pkgs; [
                        cmake
                        ninja
                        pkg-config
                    ];

                    cmakeFlags = [
                        "-GNinja"
                        "-DCMAKE_BUILD_TYPE=Release"
                        "-DGAMETHING_FORMAT=OFF"
                    ];

                    buildInputs = with pkgs; [
                        libx11
                        libxcursor
                        libxinerama
                        libxi
                        libGL
                        raylib
                        lipsum-cpp.packages.${system}.default
                    ];
                };
            in
            {
                packages.default = gameThing;
                devShells.default = pkgs.mkShell {
                    inputsFrom = [ gameThing ];
                    packages = with pkgs; [
                        clang-tools
                        gdb
                        emscripten
                        python3
                    ];
                    shellHook = ''
                        echo "Raylib development environment loaded!"
                        echo "Compiler: $(gcc --version | head -n 1)"
                    '';
                };

            }
        );
}
