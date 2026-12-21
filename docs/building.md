# Building PHYSICA

## Prerequisites

- CMake ≥ 3.16
- C++17 compiler (GCC 9+, Clang 10+, MSVC 2019+)
- SDL2 development package
- SDL2_ttf development package

### Ubuntu / Debian
```bash
sudo apt install build-essential cmake libsdl2-dev libsdl2-ttf-dev
```

### Fedora
```bash
sudo dnf install cmake gcc-c++ SDL2-devel SDL2_ttf-devel
```

## Build Steps

```bash
mkdir build && cd build
cmake ..
cmake --build . -j$(nproc)
```

The executable `PHYSICA` (or `PHYSICA.exe` on Windows) appears in the build directory.

## Running Tests
```bash
ctest --output-on-failure
# or
./physica_tests
```

## Common Issues

- **SDL2 not found**: Set `SDL2_DIR` or ensure pkg-config can locate it.
- **Missing fonts at runtime**: The application tries several system font paths; install `fonts-dejavu` or `ttf-liberation` if text is missing.
