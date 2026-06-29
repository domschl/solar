#pragma once

#include <SDL3/SDL.h>
#include <vector>
#include <string>
#include "physics.hpp"

#include <map>

struct Camera {
    double offset[3] = {0.0, 0.0, 0.0}; // Manual pan offset in relative space
    double yaw = 0.0;                  // Camera rotation around Z-axis (radians)
    double pitch = 0.0;                // Camera rotation around X'-axis (radians)
    double distance = 6.0e12;          // Viewing scale distance (meters, default ~40 AU)
    int focused_index = -1;            // Index of focused body (-1 for SSB, 0..N-1 massive, N.. comets)
};

struct Texture {
    unsigned char* data = nullptr;
    int width = 0;
    int height = 0;
    int channels = 0;
};

struct PointOfInterest {
    std::string name;
    std::string body_name;
    double latitude;
    double longitude;
    double elevation;
    std::string description;
};

class SimulationRenderer {
public:
    SimulationRenderer(int width = 1200, int height = 800);
    ~SimulationRenderer();

    bool init();
    void handle_event(const SDL_Event& event, std::vector<Body>& massive_bodies, std::vector<Body>& minor_bodies, const std::vector<Star>& stars, double& sim_speed_factor, bool& is_paused, double& current_time_offset, double epoch_jd);
    void render(const std::vector<Body>& massive_bodies, const std::vector<Body>& minor_bodies, const std::vector<Star>& stars, const std::string& epoch_date, double sim_speed_factor, bool is_paused, double current_time_offset, double epoch_jd);
    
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
    
    // Time tracking variables
    double current_jd = 2461219.5;
    double current_t_j2000 = 0.0;
    double starting_epoch_jd = 2461219.5;

    // POI Camera Mode
    std::vector<PointOfInterest> pois;
    int current_poi_index = -1; // -1 for standard space camera

    // Planet Texture cache
    std::map<std::string, Texture> body_textures;

    // Mouse state
    bool mouse_left_pressed = false;
    bool mouse_right_pressed = false;
    float mouse_last_x = 0.0f;
    float mouse_last_y = 0.0f;
    float mouse_click_start_x = 0.0f;
    float mouse_click_start_y = 0.0f;

    // Label toggles and click selection
    bool show_star_labels = false;
    bool show_asteroid_labels = false;
    std::string selected_object_name = "";
    std::string selected_object_type = "";
    float selected_object_screen_x = -1000.0f;
    float selected_object_screen_y = -1000.0f;

    void project(double x, double y, double z, float& sx, float& sy, float& sz, const std::vector<Body>& massive_bodies, const std::vector<Body>& minor_bodies) const;
    void project_star(double ra, double dec, float& sx, float& sy, const std::vector<Body>& massive_bodies) const;
    
    // Surface Projection Helpers
    void project_surface(double x, double y, double z, float& sx, float& sy, float& sz, const std::vector<Body>& massive_bodies) const;
    void project_star_surface(double ra, double dec, float& sx, float& sy, const std::vector<Body>& massive_bodies) const;

    void draw_ui(const std::vector<Body>& massive_bodies, const std::vector<Body>& minor_bodies, const std::string& epoch_date, double sim_speed_factor, bool is_paused, double current_time_offset, double epoch_jd);
    void draw_filled_circle(float cx, float cy, float radius);
    void draw_filled_ellipse(float cx, float cy, float rx, float ry);
    void draw_textured_sphere(float cx, float cy, float radius, const Body& body, const std::vector<Body>& massive_bodies);
    void draw_sky_background(const std::vector<Body>& massive_bodies);
    void draw_ground_and_mountains(const std::vector<Body>& massive_bodies);
    
    void draw_char(char c, float x, float y, float scale = 1.0f);
    void draw_string(const std::string& str, float x, float y, float scale = 1.0f);
    void reset_camera(const std::vector<Body>& massive_bodies, const std::vector<Body>& minor_bodies);
    int get_total_focus_targets(const std::vector<Body>& massive_bodies, const std::vector<Body>& minor_bodies) const;
    std::string get_focused_name(const std::vector<Body>& massive_bodies, const std::vector<Body>& minor_bodies) const;
};
