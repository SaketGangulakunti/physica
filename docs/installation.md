# Installation

## Linux (recommended for v0.1.0 binary)

### Runtime dependencies
```bash
sudo apt install libsdl2-2.0-0 libsdl2-ttf-2.0-0
```

### Running the binary
Place the `PHYSICA` executable in any directory and run:
```bash
./PHYSICA
```

## Building from Source

See [building.md](building.md).

## Windows

A pre-compiled Windows x64 package is planned. Until then, build from source using:

- Visual Studio 2019/2022 with CMake, or
- MinGW-w64 + CMake
- SDL2 and SDL2_ttf development libraries

The source is written portably; the same CMakeLists.txt works on Windows once SDL2 is found.
