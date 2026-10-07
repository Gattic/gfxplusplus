#!/usr/bin/env bash
# Legacy configure/build entry point; also supports invocation via sh.
[ -n "${BASH_VERSION:-}" ] || exec bash "$0" "$@"
set -euo pipefail
source_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
cd "$source_dir"
command -v cmake >/dev/null || { echo "CMake is required" >&2; exit 1; }
preset="linux-release"
cmake_args=()
backend_args=()
for arg in "$@"; do
    case "$arg" in
        opengl|--opengl) backend_args+=(-DENABLE_OPENGL=ON -DENABLE_SDL2=OFF) ;;
        sdl2|sdl|--sdl) backend_args+=(-DENABLE_OPENGL=OFF -DENABLE_SDL2=ON) ;;
        both|--both) backend_args+=(-DENABLE_OPENGL=ON -DENABLE_SDL2=ON) ;;
        sdl=on|--sdl=on) backend_args+=(-DENABLE_SDL2=ON) ;;
        sdl=off|--sdl=off) backend_args+=(-DENABLE_SDL2=OFF) ;;
        opengl=on|--opengl=on) backend_args+=(-DENABLE_OPENGL=ON) ;;
        opengl=off|--opengl=off) backend_args+=(-DENABLE_OPENGL=OFF) ;;
        -D?*=*) cmake_args+=("$arg") ;;
        --help|-h) echo "Usage: sh .configure.sh [opengl|sdl2|both] [-DNAME=VALUE ...]"; exit 0 ;;
        *) echo "Unknown argument: $arg" >&2; exit 2 ;;
    esac
done
cmake --preset "$preset" "${backend_args[@]}" "${cmake_args[@]}"
cmake --build --preset "$preset" --parallel "${CMAKE_BUILD_PARALLEL_LEVEL:-8}"
