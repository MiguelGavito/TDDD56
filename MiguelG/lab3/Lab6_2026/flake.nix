{
  description = "Lab 3 SkePU development environment";

  inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixos-25.11";

  outputs = { self, nixpkgs }:
    let
      system = "x86_64-linux";

      pkgs = import nixpkgs {
        inherit system;
        config.allowUnfree = true;
        config.cudaSupport = true;
      };

    in {
      packages.${system}.default = pkgs.stdenv.mkDerivation {
        name = "Lab3";
        
      };

      devShells.${system}.default = pkgs.mkShell {
        packages = [
          pkgs.gnumake
          pkgs.clang-tools
        ];

        buildInputs = [
          pkgs.llvm
          pkgs.clang
        ];

        shellHook = ''
          echo "Lab3 SkePU dev env start"
        '';
      };
    };
}