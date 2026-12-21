# PHYSICA v0.1.1 Release Notes

**Release date:** 2026-12-21  
**Author:** Saket Gangulakunti  
**License:** GPL-3.0-only

## Highlights

- Upgraded to a more accurate and configurable 2D physics core
- 120 Hz fixed time step by default for better numerical behaviour
- Velocity Verlet integrator option + improved Semi-implicit Euler
- Live kinetic and potential energy monitoring
- Eight scientific experiments (Elastic Collision Study, High-Energy Impacts, etc.)
- Polished UI panel with energy readout
- Windows x64 portable executable with **embedded custom icon** and version resource
- Fresh screenshots captured from the live application
- Expanded documentation and DESCRIPTION.txt for repository clarity

## Packages

- `PHYSICA-Windows-x64.zip` — portable Windows package (EXE + DLLs + LICENSE)
- `PHYSICA-Linux-x64.zip` — Linux binary package
- Source tree ready for GitHub under `SaketGangulakunti/PHYSICA`

## Known Limitations

- 2D only (3D model loading and 3D physics are roadmap items)
- Box–box collisions not yet implemented
- Orbital demo uses spring approximation rather than true 1/r² force
- No continuous collision detection
- Limited interactive editing (keyboard-driven)

## Testing Status

- Unit tests: PASS
- Linux application launch and all experiments: PASS
- Screenshots: captured from running application
- Windows EXE: cross-compiled with MinGW, icon embedded, portable ZIP produced
  (not launched on physical Windows hardware in the build environment)

## Attribution

PHYSICA — Developed by Saket Gangulakunti  
Copyright (C) 2026 Saket Gangulakunti  
Licensed under the GNU General Public License v3.0 only.
