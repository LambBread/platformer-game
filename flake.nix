{
    description = "A platformer game written in raylib.";
    inputs = {
        nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";
        flake-utils.url = "github:numtide/flake-utils";
        # lipsum-cpp.url = "github:LambBread/lipsum-cpp";
        # lipsum-cpp.inputs.nixpkgs.follows = "nixpkgs";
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
                    version = "0.1.10";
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
                    ];

                    buildInputs = with pkgs; [
                        libx11
                        libxcursor
                        libxinerama
                        libxi
                        libGL
                        raylib
                        #lipsum-cpp.packages.${system}.default
                    ];

                    meta = {
                        description = "A platformer game written in raylib.";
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
                    ];
                    shellHook = ''
                        echo "Raylib development environment loaded!"
                        echo "Compiler: $(gcc --version | head -n 1)"
                    '';
                };

            }
        );
}
