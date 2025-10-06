let
  nixpkgs-src = builtins.fetchTarball {
    url = "https://github.com/NixOS/nixpkgs/archive/nixos-23.05.tar.gz";
  };

  pkgs = import nixpkgs-src {
    config = {
      allowUnfree = false;
    };
  };

  lib-path = with pkgs; lib.makeLibraryPath [ SDL2 tomlc99 glew ];

  shell = pkgs.mkShell {
    buildInputs = [
        pkgs.clang-tools
        pkgs.cmake
        pkgs.gdb

        pkgs.gtest

        pkgs.SDL2
        pkgs.gcc
        pkgs.clang
        pkgs.gnumake
        pkgs.glew
        pkgs.tomlc99

        pkgs.bear

        pkgs.git
        pkgs.openssh
        pkgs.rsync
    ];

    shellHook = ''
      export "LD_LIBRARY_PATH=$LD_LIBRARY_PATH:${lib-path}"
      export "LIBCLANG_PATH=${pkgs.libclang.lib}/lib";
    '';
  };
in shell
