{
  description = "Astryx Engine development environment";

  inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixos-26.11";

  outputs =
    { nixpkgs, ... }:
    let
      forAllSystems = nixpkgs.lib.genAttrs [ "x86_64-linux" ];
    in
    {
      formatter = forAllSystems (system: nixpkgs.legacyPackages.${system}.nixfmt);

      devShells = forAllSystems (
        system:
        let
          pkgs = nixpkgs.legacyPackages.${system};
        in
        {
          default = pkgs.mkShell {
            nativeBuildInputs = with pkgs; [
              cmake
              ninja
              pkg-config
              git
              gh
              xvfb-run
              curl
              zip
              unzip
              vcpkg
            ];

            buildInputs = with pkgs; [
              libx11
              libxrandr
              libxinerama
              libxcursor
              libxi
              mesa
              libglvnd
              zlib
            ];

            shellHook = ''
              if [ -z "''${VCPKG_ROOT:-}" ]; then
                export VCPKG_ROOT="''${XDG_CACHE_HOME:-$HOME/.cache}/astryx-engine/vcpkg-root"
                mkdir -p "$VCPKG_ROOT"
                for entry in "${pkgs.vcpkg}/share/vcpkg"/* "${pkgs.vcpkg}/share/vcpkg"/.[!.]*; do
                  [ -e "$entry" ] || continue
                  name="$(basename "$entry")"
                  case "$name" in
                    vcpkg|buildtrees|downloads|packages|installed) continue ;;
                  esac
                  ln -sfn "$entry" "$VCPKG_ROOT/$name"
                done
                ln -sfn "${pkgs.vcpkg}/bin/vcpkg" "$VCPKG_ROOT/vcpkg"
                export VCPKG_DOWNLOADS="$VCPKG_ROOT/downloads"
              fi

              if ! "$VCPKG_ROOT/vcpkg" version >/dev/null 2>&1; then
                echo "warning: '$VCPKG_ROOT/vcpkg' does not run; set VCPKG_ROOT to a working vcpkg checkout or unset it to use the Nix-provided one"
              fi
              echo "Astryx-Engine devshell: cmake=$(cmake --version | head -1), VCPKG_ROOT=''${VCPKG_ROOT:-unset}"
              echo "Configure: cmake -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_POLICY_VERSION_MINIMUM=3.5 -DCMAKE_TOOLCHAIN_FILE=\$VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake -DVCPKG_OVERLAY_TRIPLETS=\$PWD/cmake/triplets -G Ninja"
              echo "Build:     cmake --build build --parallel"
              echo "Test:      xvfb-run -a ctest --test-dir build --output-on-failure"
            '';
          };
        }
      );
    };
}
