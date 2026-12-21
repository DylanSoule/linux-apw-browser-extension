{
  description = "Dev environment for c++ usage";

  inputs = {
    nixpkgs.url = "github:nixos/nixpkgs/nixos-unstable";
  };

  outputs = { self , nixpkgs ,... }: let
    system = "x86_64-linux";
  in {
    devShells."${system}".default = let
      pkgs = import nixpkgs { inherit system; };
    in pkgs.mkShell {
      # include necessary packages 
      packages = with pkgs; [
        cmake
        pkg-config
        ninja
        ccache
        gcc
        nlohmann_json
      ];
    };
  };
}