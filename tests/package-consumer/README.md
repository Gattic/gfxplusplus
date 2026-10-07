# Public CMake package regression

Build and install ShmeaDB and gfxplusplus first, then run from gfxplusplus:

```sh
cmake -S tests/package-consumer -B build/package-consumer -DCMAKE_PREFIX_PATH="$HOME/.local" -Dgfxplusplus_DIR="$HOME/.local/share/gfxplusplus/cmake"
cmake --build build/package-consumer --parallel 2
ctest --test-dir build/package-consumer --output-on-failure
```

The consumer requests C++98 and links only `gfxplusplus`. The package must supply
C++23, matching backend definitions, dependency includes/libraries, and static
archive ordering. Tests exercise input, vector math, borrowed event trackers,
listener ownership, and (when enabled) SDL software rendering/pixel readback.
Repeat with OpenGL, SDL2, and both backend builds. For build-tree exports, set
`gfxplusplus_DIR` to the library's `build/` directory instead.
