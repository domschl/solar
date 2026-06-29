# Newtonian N-Body Solar System Simulator (Phase 2)

A high-performance Newtonian gravity simulation of the solar system featuring **3,650+ objects** (Sun, planets, Pluto, 20 major moons, 2,000+ real asteroids, famous comets, Kuiper Belt dwarf planets, and Oort Cloud detached objects), set against a backdrop of **1,600+ real fixed background stars** from the Yale Bright Star Catalog.

## Phase 2 Features

- **Massless Particles Optimization (Restricted N-Body)**: The physics engine simulates thousands of asteroids and comets in real time by dividing bodies into massive bodies ($O(N^2)$ gravity interactions) and massless particles ($O(N \cdot M)$ gravity interactions where particles are attracted by massive bodies but don't attract each other).
- **Famous Comets**: Simulates highly eccentric comet orbits (e.g. 1P/Halley, 2P/Encke, Hale-Bopp) with glowing cyan cores and trailing traces.
- **Fixed Stars Background**: Projects 1,604 real stars (visual magnitude $< 5.0$, parsed from the Yale Bright Star Catalog via VizieR) onto the celestial sphere. Stars rotate in 3D with the camera but remain invariant to camera panning (0 parallax).
- **Keplerian Drift Calibration**: Continuously tracks the numerical integration drift error of Earth compared to its analytical Keplerian J2000 orbit relative to the Sun, displaying it in real time on the HUD.
- **Improved HUD Overlay**: Displays active object tallies, star/trail/asteroid toggles, and supports camera focusing/centering on comets.

---

## Quick Start

### 1. Requirements

Install `SDL3` and `nlohmann-json` using Homebrew (macOS):
```bash
brew install sdl3 nlohmann-json
```

Ensure Python and `uv` are available.

### 2. Fetch Extended Orbital & Star States
Run the data exporter to query JPL Horizons (massive planets), the JPL Small-Body Database (2,200 asteroids and comets), and VizieR (fixed stars) for our simulation epoch (`2026-06-28`):
```bash
# This will write extended_state.json
uv run python fetch_extended_state.py --asteroids-limit 2200
```

### 3. Build the Simulator (C++)
Use CMake and Ninja to compile:
```bash
cmake -B build -G Ninja
cmake --build build --config Release
```

### 4. Run
```bash
./build/solar
```

---

## Interactive Controls

### Viewport Camera Controls
- **Left Mouse Drag**: Rotate camera yaw and pitch (view the orbital plane from any 3D angle).
- **Right Mouse Drag**: Pan the camera viewport parallel to the screen.
- **Scroll Wheel**: Zoom in and out.
- **`[Tab]`**: Cycle camera focus targets (Overview -> Sun -> Planets -> Moons -> Comets).
- **`[R]`**: Reset camera offsets and rotation to default top-down overview.

### Simulation Controls
- **`[Space]`**: Pause / Resume physics propagation.
- **`[` and `]`**: Decrease / Increase simulation time warp speed.
- **`[S]`**: Toggle background stars ON / OFF.
- **`[A]`**: Toggle asteroids and comets display ON / OFF.
- **`[T]`**: Toggle orbital trails.
- **`[L]`**: Toggle body sizing (Logarithmic Visibility vs. Physical Scale).
- **`[H]`**: Toggle HUD layout ON / OFF.

---

## Codebase Architecture

- [fetch_extended_state.py](file:///Users/dsc/Codeberg/solar/fetch_extended_state.py): Python data query script. Solves Kepler's equations to compute Cartesian coordinates from Keplerian elements for asteroids/comets, downloads Yale Bright Stars coordinates, and compiles everything into a JSON state.
- [src/physics.hpp](file:///Users/dsc/Codeberg/solar/src/physics.hpp): Declares the `Body` and `Star` structures, solver updates, and the [get_earth_drift](file:///Users/dsc/Codeberg/solar/src/physics.cpp#L236) error tracking metric.
- [src/physics.cpp](file:///Users/dsc/Codeberg/solar/src/physics.cpp): Implements N-body and restricted N-body Verlet solvers, and the Keplerian orbit solver for Earth.
- [src/renderer.hpp](file:///Users/dsc/Codeberg/solar/src/renderer.hpp): Declares the renderer parameters.
- [src/renderer.cpp](file:///Users/dsc/Codeberg/solar/src/renderer.cpp): Implements the coordinate projection matrix ([project](file:///Users/dsc/Codeberg/solar/src/renderer.cpp#L292) and [project_star](file:///Users/dsc/Codeberg/solar/src/renderer.cpp#L326)) and the Sinclair 8x8 font HUD.
- [src/main.cpp](file:///Users/dsc/Codeberg/solar/src/main.cpp): Program entry loop driving the sub-stepping physics engine and coordinating frames.

---

## Credits and Acknowledgements

- **Planetary Textures**: Equirectangular projection maps for the Sun, planets, and moons are sourced from Jerome Etienne's open-source [threex.planets](https://github.com/jeromeetienne/threex.planets) project, which contains images originally compiled from NASA, ESA, Solar System Scope, and Planet Pixel Emporium.
- **Image Loading Library (`stb_image.h`)**: Single-header image parsing library written by Sean Barrett (nothings) and community contributors. Released under the Public Domain (MIT License option).

