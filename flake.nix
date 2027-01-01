{
    description = "A platformer game written in raylib.";
    inputs = {
        nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";
        flake-utils.url = "github:numtide/flake-utils";
    };

    outputs =
        {
            self,
            nixpkgs,
            flake-utils
        }:
        flake-utils.lib.eachDefaultSystem (
            system:
            let
                pkgs = import nixpkgs { inherit system; };
                cubeDungeon = pkgs.stdenv.mkDerivation {
                    pname = "cube-dungeon-platformer";
                    version = "0.2.9";
                    src = ./.;
                    nativeBuildInputs = with pkgs; [
                        cmake
                        ninja
                        pkg-config
                    ];

                    cmakeFlags = [
                        "-GNinja"
                        "-DCMAKE_BUILD_TYPE=Release"
                        "-DCD_FORMAT=OFF"
                        "-DCD_USE_FETCHCONTENT=OFF"
                    ];

                    buildInputs = with pkgs; [
                        libx11
                        libxcursor
                        libxinerama
                        libxi
                        libGL
                        raylib
                        tomlplusplus
                    ];

                    meta = {
                        description = "A platformer game where you try to escape the maze.";
                        homepage = "https://github.com/LambBread/platformer-game";
                        license = pkgs.lib.licenses.gpl3Plus;
                        mainProgram = "CubeDungeon";
                    };
                };
            in
            {
                packages.default = cubeDungeon;
                apps.default = flake-utils.lib.mkApp {
                    drv = cubeDungeon;
                    exePath = "/bin/CubeDungeon";
                };

                devShells.default = pkgs.mkShell {
                    inputsFrom = [ cubeDungeon ];
                    packages = with pkgs; [
                        clang-tools
                        gdb
                        emscripten
                        python3
                        dpkg
                        rpm
                    ];
                    shellHook = ''
                        echo "Cube Dungeon development environment loaded!"
                        echo "Compiler: $(gcc --version | head -n 1)"
                    '';
                };

            }
        );
}
