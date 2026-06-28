#pragma once

#include <SDL3/SDL.h>
#include <vector>
#include <string>
#include "physics.hpp"

struct Camera {
    double offset[3] = {0.0, 0.0, 0.0}; // Manual pan offset in relative space
    double yaw = 0.0;                  // Camera rotation around Z-axis (radians)
    double pitch = 0.0;                // Camera rotation around X'-axis (radians)
    double distance = 6.0e12;          // Viewing scale distance (meters, default ~40 AU)
    int focused_index = -1;            // Index of focused body (-1 for SSB, 0..N-1 massive, N.. comets)
};

class SimulationRenderer {
public:
    SimulationRenderer(int width = 1200, int height = 800);
    ~SimulationRenderer();

    bool init();
    void handle_event(const SDL_Event& event, std::vector<Body>& massive_bodies, std::vector<Body>& minor_bodies, double& sim_speed_factor, bool& is_paused);
    void render(const std::vector<Body>& massive_bodies, const std::vector<Body>& minor_bodies, const std::vector<Star>& stars, const std::string& epoch_date, double sim_speed_factor, bool is_paused, double current_time_offset);
    
    bool should_close() const { return close_requested; }
    void update_dimensions();

private:
    int window_width;
    int window_height;
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    Camera camera;
    bool close_requested = false;
    bool show_ui = true;
    bool show_trails = true;
    bool show_stars = true;
    bool show_asteroids = true;
    bool logarithmic_size = true; // Use logarithmic sizing for bodies to make them visible
    
    // Mouse state
    bool mouse_left_pressed = false;
    bool mouse_right_pressed = false;
    float mouse_last_x = 0.0f;
    float mouse_last_y = 0.0f;

    void project(double x, double y, double z, float& sx, float& sy, float& sz, const std::vector<Body>& massive_bodies, const std::vector<Body>& minor_bodies) const;
    void project_star(double ra, double dec, float& sx, float& sy) const;
    void draw_ui(const std::vector<Body>& massive_bodies, const std::vector<Body>& minor_bodies, const std::string& epoch_date, double sim_speed_factor, bool is_paused, double current_time_offset);
    void draw_filled_circle(float cx, float cy, float radius);
    void draw_char(char c, float x, float y, float scale = 1.0f);
    void draw_string(const std::string& str, float x, float y, float scale = 1.0f);
    void reset_camera(const std::vector<Body>& massive_bodies, const std::vector<Body>& minor_bodies);
    int get_total_focus_targets(const std::vector<Body>& massive_bodies, const std::vector<Body>& minor_bodies) const;
    std::string get_focused_name(const std::vector<Body>& massive_bodies, const std::vector<Body>& minor_bodies) const;
};
