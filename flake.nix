{
  description = "frdm-mcxn947";

  inputs = {
    nixpkgs.url = "nixpkgs/nixos-25.11";
    flake-utils.url = "github:numtide/flake-utils";
  };

  outputs =
    {
      self,
      nixpkgs,
      flake-utils,
    }:
    { }
    // flake-utils.lib.eachDefaultSystem (
      system:
      let
        pkgs = import nixpkgs {
          inherit system;
        };
      in
      rec {
        devShells.default = pkgs.stdenv.mkDerivation {
          name = "frdm-mcxn947";
          buildInputs =
            with pkgs;
            [
              python313Packages.spsdk
              pkgsCross.arm-embedded.buildPackages.binutils
              pkgsCross.arm-embedded.buildPackages.gcc

              # debugging with MCU-Link
              pkgsCross.arm-embedded.buildPackages.gdb
              openocd

              gcc
              binutils
            ];
        };
      }
    );
}
