# PHYSICA

<p align="center">
  <img src="assets/branding/physica_logo.png" alt="PHYSICA Logo" width="280"/>
</p>

<p align="center">
  <strong>Open-Source 2D Physics Engine & Scientific Laboratory</strong><br/>
  Developed by <strong>Saket Gangulakunti</strong>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/license-GPL--3.0--only-blue.svg" alt="License"/>
  <img src="https://img.shields.io/badge/version-0.1.0-green.svg" alt="Version"/>
  <img src="https://img.shields.io/badge/platform-Linux%20%7C%20Windows%20(source)-lightgrey.svg" alt="Platform"/>
  <img src="https://img.shields.io/badge/language-C%2B%2B17-orange.svg" alt="Language"/>
</p>

---

## Introduction

**PHYSICA** is an open-source 2D rigid-body physics simulation laboratory written in modern C++.  
It provides a real-time interactive environment for exploring Newtonian mechanics, collisions, springs, projectiles, pendulums and simple orbital motion.

The project is designed as both a usable educational tool and a clean, documented codebase for learning physics-engine architecture.

> **Attribution:** PHYSICA — Developed by Saket Gangulakunti  
> **License:** GNU General Public License v3.0 only (GPL-3.0-only)

## Main Features (v0.1.0)

- Real-time 2D rigid-body dynamics (circles + axis-aligned boxes)
- Gravity, linear & angular damping
- Circle–circle and circle–box collision detection & impulse response
- Restitution and Coulomb friction
- Spring constraints with stiffness and damping
- Multiple ready-to-run experiments:
  - Bouncing Balls
  - Projectile Motion
  - Pendulum
  - Spring System
  - Orbital Motion (approximate)
  - Collision Gallery
  - Newton’s Cradle (approximate)
- Velocity vectors and motion trails
- Keyboard-driven experiment selection and controls
- SDL2 + SDL_ttf rendering
- CMake build system
- Basic automated tests
- Full project branding and documentation structure

## Screenshots

| Welcome / Main Interface | Physics Simulation |
|:-------------------------:|:------------------:|
| ![Main](assets/screenshots/02_main_interface.png) | ![Sim](assets/screenshots/03_physics_simulation.png) |

| Projectile Motion | Collision Experiment |
|:-----------------:|:--------------------:|
| ![Projectile](assets/screenshots/05_projectile_motion.png) | ![Collision](assets/screenshots/04_collision_experiment.png) |

| Orbital Simulation | About / Version |
|:------------------:|:---------------:|
| ![Orbital](assets/screenshots/06_orbital_simulation.png) | ![About](assets/screenshots/10_about_and_version.png) |

*Screenshots were captured from the actual running Linux build under a virtual framebuffer.*

## Technology Stack

| Component          | Technology                  |
|--------------------|-----------------------------|
| Language           | C++17                       |
| Build system       | CMake ≥ 3.16                |
| Graphics / Window  | SDL2                        |
| Text rendering     | SDL2_ttf                    |
| Physics            | Custom 2D engine (this repo)|
| Platform tested    | Linux (x86_64)              |

## System Requirements

### Minimum
- 64-bit OS (Linux recommended for current binary; Windows via source)
- x86_64 processor
- 4 GB RAM (8 GB recommended)
- GPU / driver supporting OpenGL 2.1+ or software rendering via SDL
- ~50 MB disk space

### Recommended
- Modern multi-core CPU
- 8–16 GB RAM
- Dedicated or recent integrated GPU
- SSD

**Required runtime libraries (Linux):** `libSDL2-2.0`, `libSDL2_ttf-2.0`

## Installation

### Pre-built packages (this release)

**Windows x64 (portable)**  
Download `PHYSICA-Windows-x64.zip` from the `release/` folder.  
Extract anywhere and double-click `PHYSICA.exe`.  
- Custom application icon is **embedded** in the executable  
- SDL2 + SDL2_ttf DLLs included  
- No installer required  

**Linux x64**  
Download `PHYSICA-Linux-x64.zip`, extract and run `./PHYSICA`.

**Promo video**  
`assets/video/PHYSICA_promo.mp4` — short clip recorded from the live application.

### Build from source

#### Dependencies (Ubuntu/Debian)
```bash
sudo apt update
sudo apt install -y build-essential cmake libsdl2-dev libsdl2-ttf-dev
```

#### Configure & compile
```bash
git clone https://github.com/SaketGangulakunti/PHYSICA.git   # when published
cd PHYSICA
mkdir build && cd build
cmake ..
make -j$(nproc)
./PHYSICA
```

#### Run tests
```bash
./physica_tests
# or
ctest
```

## How to Use

1. Launch `PHYSICA`.
2. Use number keys **1–7** to switch experiments.
3. **Space** — pause / resume.
4. **R** — reset current experiment.
5. **T** — toggle motion trails.
6. **V** — toggle velocity vectors.
7. **Esc** — quit.

The left panel shows experiment list, controls, body count, simulation time, step count and FPS.

## Available Experiments

| Key | Name                    | Description                                      |
|-----|-------------------------|--------------------------------------------------|
| 1   | Bouncing Balls          | Multiple elastic balls under gravity             |
| 2   | Projectile Motion       | Classic projectile with target                   |
| 3   | Pendulum                | Single pendulum with spring constraint           |
| 4   | Spring System           | Coupled masses with springs                      |
| 5   | Orbital Motion          | Approximate central-force orbits                 |
| 6   | Collision Gallery       | High-speed multi-body collisions                 |
| 7   | Newton Cradle (approx)  | Nearly elastic chain of pendulums                |

## Physics Engine Overview

PHYSICA implements a classic impulse-based 2D rigid-body engine:

- **Integration:** Semi-implicit Euler
- **Collision detection:** Pairwise circle–circle and circle–AABB
- **Collision response:** Sequential impulse (velocity + position correction)
- **Constraints:** Distance springs with Hookean force + damping
- **World walls:** Simple reflective boundaries (optional)

See `docs/physics_engine.md` and the Technical Documentation PDF for equations and design details.

## Project Architecture

```
PHYSICA/
├── include/physica/     # Public headers (Vec2, Body, World)
├── src/                 # Implementation + main application
├── tests/               # Basic unit / integration tests
├── assets/              # Branding, screenshots, diagrams
├── docs/                # Markdown + PDF documentation
├── examples/            # Future example scenes
├── .github/             # Issue templates, workflows
└── CMakeLists.txt
```

Core classes:
- `Vec2` — 2D vector math
- `Body` — rigid body state & material properties
- `World` — simulation container, collision, constraints, experiment loader
- SDL application layer — rendering, input, UI panel

## Testing and Validation

- Automated CTest target `physica_tests` covers vector math, body creation, stepping and basic collision separation.
- Manual interactive testing of all shipped experiments.
- See `docs/RELEASE_CHECKLIST.md` for the release verification matrix.

## Performance

On a typical modern CPU the fixed 60 Hz step with a few dozen bodies runs well above real-time.  
Exact numbers depend on body count and collision density; no exaggerated claims are made.

## Known Limitations (v0.1.0)

- No continuous collision detection (tunneling possible at high speeds)
- Box–box collision not yet implemented
- No rotation for boxes (AABB only)
- Orbital experiment uses spring approximation rather than true inverse-square force
- Limited UI (no mouse object editing yet)
- Windows binary not produced in this environment (source is portable)

## Roadmap

- [ ] Proper inverse-square gravity for orbital scenarios
- [ ] Box–box collision & rotated OBBs
- [ ] Mouse interaction (drag, spawn, property editing)
- [ ] Energy / momentum graphs
- [ ] Save / load scene files
- [ ] Windows CI build & packaged release
- [ ] More educational experiment packs

## Contributing

See [CONTRIBUTING.md](CONTRIBUTING.md).  
All contributions must be compatible with GPL-3.0-only.

## License

This project is licensed under the **GNU General Public License v3.0 only**.  
See the [LICENSE](LICENSE) file for the full text.

```
Copyright (C) 2026 Saket Gangulakunti
```

You may redistribute and/or modify this software under the terms of the GPL-3.0-only license.  
There is NO WARRANTY.

## Author

**Saket Gangulakunti**  
PHYSICA — Developed by Saket Gangulakunti

---

*PHYSICA is free software: you are free to use, study, share and improve it.*
