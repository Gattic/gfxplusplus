# Install, Compile, and Run

Windows development installs use `%USERPROFILE%\dev\installed` via
`dev-build.bat` / `windows-dev`. Release installs use `C:\GatticSDK` via
`build-and-install.bat` / `windows-release`. Build ShmeaDB into the same prefix
first. See [the shared build guide](../InformationGattic/build-guide.md).

---

## Dependencies

### Debian

`cmake`

`make`

`g++`

`libfreetype6-dev`

SDL2 graphics library
`libsdl2-dev`

SDL2 TTF for GUI
`libsdl2-ttf-dev`

SDL2 Image for GUI
`libsdl2-image-dev`

`sudo apt-get install libglfw3 libglfw3-dev`

### Fedora

sudo dnf install -y gcc gcc-c++ clang cmake make
sudo dnf install -y freetype-devel
sudo dnf install -y libasan

sudo dnf install -y mesa-libGL-devel mesa-libGLU-devel libglvnd-devel
sudo dnf install -y glfw-devel

### Windows

See the [Windows](#windows-build) section below.

---

## Linux build and package tests

Use CMake 3.25 or newer for the presets, Make, a C++23 compiler, and FreeType
headers. Build and install sibling ShmeaDB first. OpenGL builds require OpenGL
and GLFW development packages; SDL2 builds require SDL2, SDL2_ttf, SDL2_image,
and pkg-config development packages. On Fedora the SDL packages are
`SDL2-devel SDL2_ttf-devel SDL2_image-devel`; on Debian they are
`libsdl2-dev libsdl2-ttf-dev libsdl2-image-dev`.

From the repository root:

```sh
bash build-and-install.sh                 # OpenGL/GLFW (default)
bash build-and-install.sh sdl2            # SDL2 only
bash build-and-install.sh both            # both backends
bash dev-build.sh                         # OpenGL, source Shmea headers
bash dev-build.sh sdl2                    # SDL2, source Shmea headers
bash dev-build.sh both                    # both, source Shmea headers
```

Installed packages supply C++23, backend ABI definitions, dependency headers and
libraries, and static component ordering. Consumers only need
`find_package(gfxplusplus REQUIRED CONFIG)` and
`target_link_libraries(app PRIVATE gfxplusplus)`. The root convenience header is
installed as `gfxplusplus/main.h`, leaving ShmeaDB's `main.h` intact.
See [the package regression](tests/package-consumer/README.md) for consumer tests
covering each backend.

All helpers accept quoted CMake `-DNAME=VALUE` overrides and stop on failure.
For a custom dependency/install prefix, for example:

```sh
bash build-and-install.sh -DCMAKE_INSTALL_PREFIX="$HOME/libs" -DCMAKE_PREFIX_PATH="$HOME/libs"
```

When changing from an existing cached dependency, also pass
`-Dshmea_DIR="$HOME/libs/share/shmea/cmake"`. Use
`CMAKE_BUILD_PARALLEL_LEVEL=4` to adjust build concurrency (default: 8).
Run helpers from any working directory; they resolve their own repository path.
Builds reuse `build/` incrementally. Development headers for glades-ml and
gfxplusplus live under `build/shmea-include/` and do not modify source `include/`
folders. ShmeaDB still needs to be built and installed for linking.

---

## Windows Build

### Prerequisites

1. **Visual Studio 2022 Build Tools** with the "Desktop development with C++" workload
2. **vcpkg** with `VCPKG_ROOT` environment variable set:
   ```powershell
   vcpkg install freetype:x64-windows
   ```
3. **Ninja** (included with VS Build Tools or install separately)
4. **ShmeaDB** built and installed:
   ```powershell
   cd ShmeaDB
   .\build-and-install.bat
   ```

### Prod build

Uses shmea headers from the installed ShmeaDB. Default backend is OpenGL.

```powershell
.\build-and-install.bat
```

With SDL2 backend:
```powershell
.\build-and-install.bat 2022 sdl2
```

### Dev build

Copies shmea headers from the ShmeaDB source tree (expected at `..\ShmeaDB`) into `build/shmea-include/`. Shmea must still be installed for linking.

```powershell
.\dev-build.bat
```

### Dev vs Prod

| | Prod (`build-and-install.bat`) | Dev (`dev-build.bat`) |
|---|---|---|
| Shmea headers | From installed shmea | Copied from ShmeaDB source tree |
| Shmea library | Installed (`shmea.dll`) | Installed (`shmea.dll`) |
| `build/shmea-include/` folder | Not created | Created with fresh headers |
| Use case | CI, releases, end users | Active development |

The `build/shmea-include/` directory is gitignored and updated on each dev configure.
