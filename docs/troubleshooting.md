# Troubleshooting PHYSICA

## Application does not start (Linux)
- Ensure `libSDL2-2.0.so.0` and `libSDL2_ttf-2.0.so.0` are installed.
- Run from a terminal to see error messages: `./PHYSICA`
- If on a FUSE or noexec mount, copy the binary to `/tmp` and run from there.

## Application does not start (Windows)
- Extract the full ZIP (do not run the EXE from inside the archive).
- Ensure `SDL2.dll` and `SDL2_ttf.dll` sit next to `PHYSICA.exe`.
- On very locked-down systems, SmartScreen may warn; the binary is open-source.

## No text visible
- Install a system TrueType font package (`fonts-dejavu-core`, `ttf-liberation`, etc.).
- The application searches common system font paths.

## Simulation looks unstable or tunnels
- High velocities + discrete steps can produce tunneling.
- Use lower initial speeds or the higher internal step rate (default 120 Hz).
- Continuous collision detection is planned for a future release.

## Build fails with “SDL2 not found”
- Install development packages (`libsdl2-dev`, `libsdl2-ttf-dev` on Debian/Ubuntu).
- Ensure `pkg-config --modversion sdl2` returns a version.

## Cross-compiling for Windows
- Requires MinGW-w64 toolchain and the official SDL2/SDL2_ttf MinGW development packages.
- A resource file (`.rc`) is used to embed the application icon and version information.

## Energy values look unexpected
- Potential energy is computed relative to the bottom of the world and scaled for display readability.
- Numerical drift is expected with discrete integrators and iterative solvers; the values are for qualitative monitoring.
