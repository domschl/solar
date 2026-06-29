#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <SDL3/SDL.h>
#include "physics.hpp"
#include "renderer.hpp"

int main(int argc, char* argv[]) {
    std::cout << "Initializing Newtonian N-Body Solar System Simulator (Phase 2)..." << std::endl;

    // 1. Load Initial Extended State from JSON
    std::vector<Body> massive_bodies;
    std::vector<Body> minor_bodies;
    std::vector<Star> stars;
    std::string epoch_date = "";
    double epoch_jd = 2461219.5;
    std::string data_path = "extended_state.json";
    
    if (argc > 1) {
        data_path = argv[1];
    }

    std::cout << "Loading data from " << data_path << "..." << std::endl;
    if (!load_extended_state(data_path, massive_bodies, minor_bodies, stars, epoch_date, epoch_jd)) {
        std::cerr << "Warning: Could not load extended state. Checking for fallback initial_state.json..." << std::endl;
        data_path = "initial_state.json";
        std::vector<Body> dummy_minor;
        std::vector<Star> dummy_stars;
        if (!load_extended_state(data_path, massive_bodies, dummy_minor, dummy_stars, epoch_date, epoch_jd)) {
            std::cerr << "Error: FAILED to load fallback state as well. Aborting." << std::endl;
            return 1;
        }
    }

    std::cout << "Loaded system successfully:" << std::endl;
    std::cout << "  Massive Major Bodies:  " << massive_bodies.size() << std::endl;
    std::cout << "  Massless Minor Bodies: " << minor_bodies.size() << std::endl;
    std::cout << "  Fixed Background Stars: " << stars.size() << std::endl;
    std::cout << "  Initial Epoch:          " << epoch_date << std::endl;

    // 2. Initialize SDL3 Window and Renderer
    SimulationRenderer sim_renderer(1280, 720);
    if (!sim_renderer.init()) {
        std::cerr << "Failed to initialize renderer." << std::endl;
        return 1;
    }

    // 3. Set up simulation loop controls
    bool is_paused = false;
    double sim_speed_factor = 86400.0; // Default: 1.0 simulated day per second
    double current_time_offset = 0.0;

    Uint64 last_ticks = SDL_GetTicks();
    std::cout << "Simulation loop starting. Hotkeys: [S] Stars, [A] Asteroids, [T] Trails, [Space] Pause" << std::endl;

    // Main Simulation Loop
    while (!sim_renderer.should_close()) {
        Uint64 current_ticks = SDL_GetTicks();
        double frame_duration = (double)(current_ticks - last_ticks) / 1000.0; // seconds
        last_ticks = current_ticks;

        // Cap frame duration to prevent coordinate explosions on lag spikes
        if (frame_duration > 0.1) {
            frame_duration = 0.1;
        }

        // Process OS Window Events
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            sim_renderer.handle_event(event, massive_bodies, minor_bodies, stars, sim_speed_factor, is_paused, current_time_offset, epoch_jd);
        }

        // Physics Solver Execution
        if (!is_paused && frame_duration > 0.0) {
            double simulated_time_step = frame_duration * sim_speed_factor;
            current_time_offset += simulated_time_step;

            // Determine safe timestep dt based on the closest distance in massive body grid
            double min_r = 1e30;
            for (size_t i = 0; i < massive_bodies.size(); ++i) {
                for (size_t j = i + 1; j < massive_bodies.size(); ++j) {
                    double dx = massive_bodies[j].pos[0] - massive_bodies[i].pos[0];
                    double dy = massive_bodies[j].pos[1] - massive_bodies[i].pos[1];
                    double dz = massive_bodies[j].pos[2] - massive_bodies[i].pos[2];
                    double dist = std::sqrt(dx*dx + dy*dy + dz*dz);
                    if (dist < min_r) {
                        min_r = dist;
                    }
                }
            }

            double max_dt = 1800.0; // Default: 30 minutes
            if (min_r < 2.0e7) {
                max_dt = 10.0;  // Extremely close orbits (e.g. Phobos)
            } else if (min_r < 5.0e8) {
                max_dt = 100.0; // Major planetary moon orbits (e.g. Earth Moon)
            } else {
                max_dt = 1800.0; // Planets and deep space
            }

            int substeps = (int)std::ceil(std::abs(simulated_time_step) / max_dt);
            if (substeps < 1) substeps = 1;
            if (substeps > 2000) substeps = 2000; // Cap to prevent simulation hang

            double dt = simulated_time_step / substeps;

            // Step both massive bodies and massless particles in parallel
            for (int step = 0; step < substeps; ++step) {
                step_physics(massive_bodies, dt);
                step_physics_massless(massive_bodies, minor_bodies, dt);
            }

            // Update trails at regular intervals (only trails comets & major bodies internally)
            update_trails(massive_bodies, 1000);
            update_trails(minor_bodies, 1000);
        }

        // Render everything
        sim_renderer.render(massive_bodies, minor_bodies, stars, epoch_date, sim_speed_factor, is_paused, current_time_offset, epoch_jd);
        
        // Frame rate delimiter (~60 FPS)
        SDL_Delay(16);
    }

    std::cout << "Closing simulator. Clean exit." << std::endl;
    return 0;
}
