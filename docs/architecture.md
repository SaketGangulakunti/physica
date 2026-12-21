# Architecture

## High-Level Layers

1. **Core Physics** (`include/physica/`, `src/world.cpp`)
   - `Vec2`, `Body`, `World`, `Spring`, `Contact`
   - Independent of rendering.

2. **Application / Presentation** (`src/main.cpp`)
   - SDL2 window, renderer, event loop
   - Font rendering, UI panel, experiment switching
   - Trail recording

3. **Build & Packaging**
   - CMake
   - Tests
   - Assets & documentation

## Data Flow (per frame)

```
Input events → AppState
     ↓
if not paused: World::step(dt)
     ↓
  integrate → springs → detect contacts → resolve velocity → resolve position → walls
     ↓
Update trails
     ↓
Render (grid, trails, springs, bodies, UI panel)
```

## Design Goals

- Clarity over maximum performance
- Educational readability of the physics code
- Minimal external dependencies
- Easy to extend with new experiments and constraints
