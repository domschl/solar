#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include "renderer.hpp"
#include <iostream>
#include <cmath>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <chrono>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
#ifndef M_PI_2
#define M_PI_2 1.57079632679489661923
#endif

// 8x8 pixel font for ASCII 32..126
static const unsigned char font8x8[95][8] = {
    {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}, // 32 (space)
    {0x18,0x3c,0x3c,0x18,0x18,0x00,0x18,0x00}, // 33 !
    {0x6c,0x6c,0x6c,0x00,0x00,0x00,0x00,0x00}, // 34 "
    {0x36,0x36,0x7f,0x36,0x7f,0x36,0x36,0x00}, // 35 #
    {0x18,0x3e,0x60,0x3c,0x06,0x7c,0x18,0x00}, // 36 $
    {0x00,0x66,0x6c,0x18,0x30,0x66,0x46,0x00}, // 37 %
    {0x38,0x6c,0x38,0x76,0xdc,0xcc,0x76,0x00}, // 38 &
    {0x18,0x18,0x30,0x00,0x00,0x00,0x00,0x00}, // 39 '
    {0x0c,0x18,0x30,0x30,0x30,0x18,0x0c,0x00}, // 40 (
    {0x30,0x18,0x0c,0x0c,0x0c,0x18,0x30,0x00}, // 41 )
    {0x00,0x66,0x3c,0xff,0x3c,0x66,0x00,0x00}, // 42 *
    {0x00,0x18,0x18,0x7e,0x18,0x18,0x00,0x00}, // 43 +
    {0x00,0x00,0x00,0x00,0x00,0x18,0x18,0x30}, // 44 ,
    {0x00,0x00,0x00,0x7e,0x00,0x00,0x00,0x00}, // 45 -
    {0x00,0x00,0x00,0x00,0x00,0x18,0x18,0x00}, // 46 .
    {0x00,0x02,0x0c,0x18,0x30,0x60,0x40,0x00}, // 47 /
    {0x3c,0x66,0x6e,0x76,0x66,0x66,0x3c,0x00}, // 48 0
    {0x18,0x18,0x38,0x18,0x18,0x18,0x7e,0x00}, // 49 1
    {0x3c,0x66,0x06,0x0c,0x30,0x60,0x7e,0x00}, // 50 2
    {0x3c,0x66,0x06,0x1c,0x06,0x66,0x3c,0x00}, // 51 3
    {0x06,0x0e,0x1e,0x36,0x7e,0x06,0x06,0x00}, // 52 4
    {0x7e,0x60,0x7c,0x06,0x06,0x66,0x3c,0x00}, // 53 5
    {0x3c,0x60,0x7c,0x66,0x66,0x66,0x3c,0x00}, // 54 6
    {0x7e,0x06,0x0c,0x18,0x30,0x30,0x30,0x00}, // 55 7
    {0x3c,0x66,0x66,0x3c,0x66,0x66,0x3c,0x00}, // 56 8
    {0x3c,0x66,0x66,0x3e,0x06,0x0c,0x38,0x00}, // 57 9
    {0x00,0x18,0x18,0x00,0x00,0x18,0x18,0x00}, // 58 :
    {0x00,0x18,0x18,0x00,0x00,0x18,0x18,0x30}, // 59 ;
    {0x0c,0x18,0x30,0x60,0x30,0x18,0x0c,0x00}, // 60 <
    {0x00,0x00,0x7e,0x00,0x7e,0x00,0x00,0x00}, // 61 =
    {0x30,0x18,0x0c,0x06,0x0c,0x18,0x30,0x00}, // 62 >
    {0x3c,0x66,0x06,0x0c,0x18,0x00,0x18,0x00}, // 63 ?
    {0x3c,0x66,0x6e,0x6a,0x6e,0x60,0x3c,0x00}, // 64 @
    {0x18,0x3c,0x66,0x7e,0x66,0x66,0x66,0x00}, // 65 A
    {0x7c,0x66,0x66,0x7c,0x66,0x66,0x7c,0x00}, // 66 B
    {0x3c,0x66,0x60,0x60,0x60,0x66,0x3c,0x00}, // 67 C
    {0x78,0x6c,0x66,0x66,0x66,0x6c,0x78,0x00}, // 68 D
    {0x7e,0x60,0x60,0x7c,0x60,0x60,0x7e,0x00}, // 69 E
    {0x7e,0x60,0x60,0x7c,0x60,0x60,0x60,0x00}, // 70 F
    {0x3c,0x66,0x60,0x6e,0x66,0x66,0x3e,0x00}, // 71 G
    {0x66,0x66,0x66,0x7e,0x66,0x66,0x66,0x00}, // 72 H
    {0x7e,0x18,0x18,0x18,0x18,0x18,0x7e,0x00}, // 73 I
    {0x06,0x06,0x06,0x06,0x06,0x66,0x3c,0x00}, // 74 J
    {0x66,0x6c,0x78,0x70,0x78,0x6c,0x66,0x00}, // 75 K
    {0x60,0x60,0x60,0x60,0x60,0x60,0x7e,0x00}, // 76 L
    {0x63,0x77,0x7f,0x6b,0x63,0x63,0x63,0x00}, // 77 M
    {0x66,0x6e,0x76,0x66,0x66,0x66,0x66,0x00}, // 78 N
    {0x3c,0x66,0x66,0x66,0x66,0x66,0x3c,0x00}, // 79 O
    {0x7c,0x66,0x66,0x7c,0x60,0x60,0x60,0x00}, // 80 P
    {0x3c,0x66,0x66,0x66,0x66,0x3c,0x0e,0x07}, // 81 Q
    {0x7c,0x66,0x66,0x7c,0x6c,0x66,0x66,0x00}, // 82 R
    {0x3c,0x66,0x30,0x18,0x0c,0x66,0x3c,0x00}, // 83 S
    {0x7e,0x5a,0x18,0x18,0x18,0x18,0x18,0x00}, // 84 T
    {0x66,0x66,0x66,0x66,0x66,0x66,0x3c,0x00}, // 85 U
    {0x66,0x66,0x66,0x66,0x66,0x24,0x18,0x00}, // 86 V
    {0x63,0x63,0x63,0x6b,0x7f,0x77,0x63,0x00}, // 87 W
    {0x66,0x66,0x24,0x18,0x24,0x66,0x66,0x00}, // 88 X
    {0x66,0x66,0x66,0x3c,0x18,0x18,0x18,0x00}, // 89 Y
    {0x7e,0x06,0x0c,0x18,0x30,0x60,0x7e,0x00}, // 90 Z
    {0x3c,0x30,0x30,0x30,0x30,0x30,0x3c,0x00}, // 91 [
    {0x00,0x40,0x30,0x18,0x0c,0x06,0x02,0x00}, // 92 backslash
    {0x3c,0x0c,0x0c,0x0c,0x0c,0x0c,0x3c,0x00}, // 93 ]
    {0x10,0x38,0x6c,0x00,0x00,0x00,0x00,0x00}, // 94 ^
    {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0xff}, // 95 _
    {0x30,0x30,0x18,0x00,0x00,0x00,0x00,0x00}, // 96 `
    {0x00,0x00,0x3c,0x06,0x3e,0x66,0x3e,0x00}, // 97 a
    {0x60,0x60,0x7c,0x66,0x66,0x66,0x7c,0x00}, // 98 b
    {0x00,0x00,0x3c,0x60,0x60,0x66,0x3c,0x00}, // 99 c
    {0x06,0x06,0x3e,0x66,0x66,0x66,0x3e,0x00}, // 100 d
    {0x00,0x00,0x3c,0x66,0x7e,0x60,0x3c,0x00}, // 101 e
    {0x1c,0x30,0x7c,0x30,0x30,0x30,0x30,0x00}, // 102 f
    {0x00,0x00,0x3e,0x66,0x66,0x3e,0x06,0x3c}, // 103 g
    {0x60,0x60,0x7c,0x66,0x66,0x66,0x66,0x00}, // 104 h
    {0x18,0x00,0x38,0x18,0x18,0x18,0x3c,0x00}, // 105 i
    {0x0c,0x00,0x1c,0x0c,0x0c,0x0c,0xcc,0x78}, // 106 j
    {0x60,0x60,0x66,0x6c,0x78,0x6c,0x66,0x00}, // 107 k
    {0x38,0x18,0x18,0x18,0x18,0x18,0x3c,0x00}, // 108 l
    {0x00,0x00,0x66,0xff,0xdb,0xdb,0xdb,0x00}, // 109 m
    {0x00,0x00,0x7c,0x66,0x66,0x66,0x66,0x00}, // 110 n
    {0x00,0x00,0x3c,0x66,0x66,0x66,0x3c,0x00}, // 111 o
    {0x00,0x00,0x7c,0x66,0x66,0x7c,0x60,0x60}, // 112 p
    {0x00,0x00,0x3e,0x66,0x66,0x3e,0x06,0x06}, // 113 q
    {0x00,0x00,0x7c,0x66,0x60,0x60,0x60,0x00}, // 114 r
    {0x00,0x00,0x3e,0x60,0x3c,0x06,0x7c,0x00}, // 115 s
    {0x30,0x30,0x7c,0x30,0x30,0x30,0x1c,0x00}, // 116 t
    {0x00,0x00,0x66,0x66,0x66,0x66,0x3e,0x00}, // 117 u
    {0x00,0x00,0x66,0x66,0x66,0x24,0x18,0x00}, // 118 v
    {0x00,0x00,0x63,0x6b,0x6b,0x7f,0x36,0x00}, // 119 w
    {0x00,0x00,0x66,0x24,0x18,0x24,0x66,0x00}, // 120 x
    {0x00,0x00,0x66,0x66,0x66,0x3e,0x06,0x3c}, // 121 y
    {0x00,0x00,0x7e,0x0c,0x18,0x30,0x7e,0x00}, // 122 z
    {0x0c,0x18,0x18,0x30,0x18,0x18,0x0c,0x00}, // 123 {
    {0x18,0x18,0x18,0x00,0x18,0x18,0x18,0x00}, // 124 |
    {0x30,0x18,0x18,0x0c,0x18,0x18,0x30,0x00}, // 125 }
    {0x00,0x00,0x00,0x3c,0x5e,0x00,0x00,0x00}  // 126 ~
};

SimulationRenderer::SimulationRenderer(int width, int height)
    : window_width(width), window_height(height) {
    camera.yaw = 0.0;
    camera.pitch = M_PI_2; // top-down

    // Initialize Surface Points of Interest (POIs)
    pois = {
        {"Munich, Germany", "Earth", 48.1351 * M_PI / 180.0, 11.5820 * M_PI / 180.0, 519.0, "Sky above Munich"},
        {"Apollo 17 Landing Spot", "Moon", 20.1908 * M_PI / 180.0, 30.7717 * M_PI / 180.0, 0.0, "Taurus-Littrow Valley"},
        {"Mare Orientale Limb", "Moon", -19.4 * M_PI / 180.0, -88.5 * M_PI / 180.0, 0.0, "Witness Earthrise due to libration"},
        {"Gale Crater (Mars)", "Mars", -4.5895 * M_PI / 180.0, 137.4417 * M_PI / 180.0, 0.0, "Curiosity Rover landing site"},
        {"Venera 13 Spot (Venus)", "Venus", -7.5 * M_PI / 180.0, 303.0 * M_PI / 180.0, 0.0, "Venusian Orange Horizon"},
        {"Huygens Landing (Titan)", "Titan", -10.2 * M_PI / 180.0, -192.4 * M_PI / 180.0, 0.0, "Saturn observer spot"}
    };
    current_poi_index = -1;
}

SimulationRenderer::~SimulationRenderer() {
    // Free planet textures
    for (auto& pair : body_textures) {
        if (pair.second.data) {
            stbi_image_free(pair.second.data);
        }
    }
    body_textures.clear();

    if (renderer) SDL_DestroyRenderer(renderer);
    if (window) SDL_DestroyWindow(window);
    SDL_Quit();
}

bool SimulationRenderer::init() {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::cerr << "SDL_Init Error: " << SDL_GetError() << std::endl;
        return false;
    }

    window = SDL_CreateWindow("Newtonian Solar System Simulation (N-Body Phase 3)", 
                              window_width, window_height, 
                              SDL_WINDOW_RESIZABLE);
    if (!window) {
        std::cerr << "SDL_CreateWindow Error: " << SDL_GetError() << std::endl;
        return false;
    }

    renderer = SDL_CreateRenderer(window, nullptr);
    if (!renderer) {
        std::cerr << "SDL_CreateRenderer Error: " << SDL_GetError() << std::endl;
        return false;
    }

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

    // Load textures
    std::vector<std::string> tex_names = {
        "sun", "mercury", "venus", "earth", "moon", "mars", "jupiter", "saturn", "uranus", "neptune", "pluto",
        "io", "europa", "ganymede", "callisto", "titan", "triton", "charon", "enceladus", "miranda", "oberon", "titania", "ceres",
        "earth_clouds"
    };
    for (const auto& name : tex_names) {
        std::string path = "textures/" + name + ".jpg";
        FILE* test_file = std::fopen(path.c_str(), "rb");
        if (test_file) {
            std::fclose(test_file);
        } else {
            path = "textures/" + name + ".png";
        }

        int w, h, channels;
        unsigned char* data = stbi_load(path.c_str(), &w, &h, &channels, 4); // force RGBA
        if (data) {
            Texture tex;
            tex.data = data;
            tex.width = w;
            tex.height = h;
            tex.channels = 4;
            body_textures[name] = tex;
            std::cout << "Loaded texture: " << path << " (" << w << "x" << h << ")" << std::endl;
        } else {
            std::cerr << "Warning: Failed to load texture: " << path << std::endl;
        }
    }

    return true;
}

void SimulationRenderer::update_dimensions() {
    int w, h;
    if (SDL_GetWindowSize(window, &w, &h)) {
        window_width = w;
        window_height = h;
    }
}

int SimulationRenderer::get_total_focus_targets(const std::vector<Body>& massive_bodies, const std::vector<Body>& minor_bodies) const {
    int count = (int)massive_bodies.size();
    for (const auto& b : minor_bodies) {
        if (b.is_comet) count++;
    }
    return count;
}

std::string SimulationRenderer::get_focused_name(const std::vector<Body>& massive_bodies, const std::vector<Body>& minor_bodies) const {
    if (camera.focused_index < 0) return "Solar System Barycenter";
    if (camera.focused_index < (int)massive_bodies.size()) {
        return massive_bodies[camera.focused_index].name;
    }
    int comet_idx = camera.focused_index - (int)massive_bodies.size();
    int count = 0;
    for (const auto& b : minor_bodies) {
        if (b.is_comet) {
            if (count == comet_idx) return b.name;
            count++;
        }
    }
    return "Unknown Target";
}

void SimulationRenderer::reset_camera(const std::vector<Body>& massive_bodies, const std::vector<Body>& minor_bodies) {
    camera.offset[0] = 0.0;
    camera.offset[1] = 0.0;
    camera.offset[2] = 0.0;
    camera.pitch = M_PI_2;
    camera.yaw = 0.0;
    
    if (camera.focused_index >= 0) {
        if (camera.focused_index < (int)massive_bodies.size()) {
            const auto& target = massive_bodies[camera.focused_index];
            if (target.name == "Sun") {
                camera.distance = 6.0e12; // ~40 AU
            } else if (target.parent == "10" || target.parent == "") {
                double max_moon_dist = 0.0;
                for (const auto& b : massive_bodies) {
                    if (b.parent == target.id) {
                        double dx = b.pos[0] - target.pos[0];
                        double dy = b.pos[1] - target.pos[1];
                        double dz = b.pos[2] - target.pos[2];
                        double dist = std::sqrt(dx*dx + dy*dy + dz*dz);
                        if (dist > max_moon_dist) max_moon_dist = dist;
                    }
                }
                if (max_moon_dist > 0.0) {
                    camera.distance = max_moon_dist * 2.5;
                } else {
                    camera.distance = target.radius * 250.0;
                }
            } else {
                camera.distance = target.radius * 30.0;
            }
        } else {
            // Target is a comet
            camera.distance = 1.5e12; // ~10 AU
        }
    } else {
        camera.distance = 6.0e12; // ~40 AU
    }
}

void SimulationRenderer::handle_event(const SDL_Event& event, std::vector<Body>& massive_bodies, std::vector<Body>& minor_bodies, const std::vector<Star>& stars, double& sim_speed_factor, bool& is_paused, double& current_time_offset, double epoch_jd) {
    if (event.type == SDL_EVENT_QUIT) {
        close_requested = true;
    } 
    else if (event.type == SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED) {
        update_dimensions();
    }
    else if (event.type == SDL_EVENT_KEY_DOWN) {
        switch (event.key.key) {
            case SDLK_ESCAPE:
                close_requested = true;
                break;
            case SDLK_SPACE:
                is_paused = !is_paused;
                break;
            case SDLK_TAB: {
                int total_targets = get_total_focus_targets(massive_bodies, minor_bodies);
                if (SDL_GetModState() & SDL_KMOD_SHIFT) {
                    camera.focused_index--;
                    if (camera.focused_index < -1) {
                        camera.focused_index = total_targets - 1;
                    }
                } else {
                    camera.focused_index++;
                    if (camera.focused_index >= total_targets) {
                        camera.focused_index = -1;
                    }
                }
                reset_camera(massive_bodies, minor_bodies);
                reset_trails(massive_bodies);
                reset_trails(minor_bodies);
                break;
            }
            case SDLK_P: {
                current_poi_index++;
                if (current_poi_index >= (int)pois.size()) {
                    current_poi_index = -1; // back to space overview
                }
                
                if (current_poi_index != -1) {
                    camera.yaw = 0.0;
                    camera.pitch = 0.1;
                    camera.distance = 6.0e12; // default zoom scale
                    camera.focused_index = -1;
                    camera.offset[0] = 0.0;
                    camera.offset[1] = 0.0;
                    camera.offset[2] = 0.0;
                } else {
                    reset_camera(massive_bodies, minor_bodies);
                }
                reset_trails(massive_bodies);
                reset_trails(minor_bodies);
                break;
            }
            case SDLK_R:
                reset_camera(massive_bodies, minor_bodies);
                break;
            case SDLK_T:
                show_trails = !show_trails;
                break;
            case SDLK_L:
                logarithmic_size = !logarithmic_size;
                break;
            case SDLK_H:
                show_ui = !show_ui;
                break;
            case SDLK_S:
                show_stars = !show_stars;
                break;
            case SDLK_A:
                show_asteroids = !show_asteroids;
                break;
            case SDLK_C:
                show_star_labels = !show_star_labels;
                break;
            case SDLK_D:
                show_asteroid_labels = !show_asteroid_labels;
                break;
            case SDLK_LEFTBRACKET: {
                double sign = (sim_speed_factor >= 0.0) ? 1.0 : -1.0;
                double abs_speed = std::abs(sim_speed_factor);
                abs_speed /= 1.5;
                if (abs_speed < 0.1) abs_speed = 0.1;
                sim_speed_factor = sign * abs_speed;
                break;
            }
            case SDLK_RIGHTBRACKET: {
                double sign = (sim_speed_factor >= 0.0) ? 1.0 : -1.0;
                double abs_speed = std::abs(sim_speed_factor);
                abs_speed *= 1.5;
                if (abs_speed > 3.15e7) abs_speed = 3.15e7;
                sim_speed_factor = sign * abs_speed;
                break;
            }
            case SDLK_I:
                sim_speed_factor = -sim_speed_factor;
                break;
            case SDLK_N: {
                auto time_now = std::chrono::system_clock::now();
                auto duration = time_now.time_since_epoch();
                double seconds_since_epoch = std::chrono::duration<double>(duration).count();
                double now_jd = 2440587.5 + seconds_since_epoch / 86400.0;

                double target_offset = (now_jd - epoch_jd) * 86400.0;
                double dt_jump = target_offset - current_time_offset;
                double abs_dt = std::abs(dt_jump);

                // Integrate in steps of max 1800 seconds
                double step_size = (dt_jump > 0.0) ? 1800.0 : -1800.0;
                double integrated = 0.0;

                while (integrated < abs_dt) {
                    double remaining = abs_dt - integrated;
                    double this_dt = (remaining < 1800.0) ? remaining * (dt_jump > 0.0 ? 1.0 : -1.0) : step_size;
                    step_physics(massive_bodies, this_dt);
                    step_physics_massless(massive_bodies, minor_bodies, this_dt);
                    integrated += std::abs(this_dt);
                }

                current_time_offset = target_offset;
                reset_trails(massive_bodies);
                reset_trails(minor_bodies);
                std::cout << "Reset simulation time to system time 'now': JD " << now_jd << std::endl;
                break;
            }
            case SDLK_LEFT: {
                double step = (SDL_GetModState() & SDL_KMOD_SHIFT) ? 0.01 : 0.05;
                camera.yaw -= step;
                break;
            }
            case SDLK_RIGHT: {
                double step = (SDL_GetModState() & SDL_KMOD_SHIFT) ? 0.01 : 0.05;
                camera.yaw += step;
                break;
            }
            case SDLK_UP: {
                double step = (SDL_GetModState() & SDL_KMOD_SHIFT) ? 0.005 : 0.03;
                camera.pitch += step;
                if (camera.pitch > M_PI_2 - 0.01) camera.pitch = M_PI_2 - 0.01;
                break;
            }
            case SDLK_DOWN: {
                double step = (SDL_GetModState() & SDL_KMOD_SHIFT) ? 0.005 : 0.03;
                camera.pitch -= step;
                if (camera.pitch < -M_PI_2 + 0.01) camera.pitch = -M_PI_2 + 0.01;
                break;
            }
            default:
                break;
        }
    }
    else if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
        if (event.button.button == SDL_BUTTON_LEFT) {
            mouse_left_pressed = true;
            mouse_last_x = event.button.x;
            mouse_last_y = event.button.y;
            mouse_click_start_x = event.button.x;
            mouse_click_start_y = event.button.y;
        } else if (event.button.button == SDL_BUTTON_RIGHT) {
            mouse_right_pressed = true;
            mouse_last_x = event.button.x;
            mouse_last_y = event.button.y;
        }
    }
    else if (event.type == SDL_EVENT_MOUSE_BUTTON_UP) {
        if (event.button.button == SDL_BUTTON_LEFT) {
            mouse_left_pressed = false;
            
            float dx = event.button.x - mouse_click_start_x;
            float dy = event.button.y - mouse_click_start_y;
            float dist = std::sqrt(dx*dx + dy*dy);
            if (dist < 4.0f) {
                std::string best_name = "";
                std::string best_type = "";
                float best_sx = -1000.0f;
                float best_sy = -1000.0f;
                double min_dist = 12.0; // click detection radius
                
                // A. Check Massive Bodies
                for (const auto& b : massive_bodies) {
                    float sx, sy, sz;
                    project(b.pos[0], b.pos[1], b.pos[2], sx, sy, sz, massive_bodies, minor_bodies);
                    double d = std::sqrt(std::pow(event.button.x - sx, 2) + std::pow(event.button.y - sy, 2));
                    if (d < min_dist) {
                        min_dist = d;
                        best_name = b.name;
                        best_type = (b.parent == "" || b.parent == "10") ? "Planet" : "Moon";
                        if (b.id == "10") best_type = "Star";
                        best_sx = sx;
                        best_sy = sy;
                    }
                }
                
                // B. Check Minor Bodies
                if (show_asteroids) {
                    for (const auto& b : minor_bodies) {
                        float sx, sy, sz;
                        project(b.pos[0], b.pos[1], b.pos[2], sx, sy, sz, massive_bodies, minor_bodies);
                        double d = std::sqrt(std::pow(event.button.x - sx, 2) + std::pow(event.button.y - sy, 2));
                        if (d < min_dist) {
                            min_dist = d;
                            best_name = b.name;
                            best_type = b.is_comet ? "Comet" : "Asteroid";
                            best_sx = sx;
                            best_sy = sy;
                        }
                    }
                }
                
                // C. Check Stars
                if (show_stars) {
                    for (const auto& star : stars) {
                        float sx, sy;
                        project_star(star.ra, star.dec, sx, sy, massive_bodies);
                        double d = std::sqrt(std::pow(event.button.x - sx, 2) + std::pow(event.button.y - sy, 2));
                        if (d < min_dist) {
                            min_dist = d;
                            best_name = star.name;
                            best_type = "Star";
                            best_sx = sx;
                            best_sy = sy;
                        }
                    }
                }
                
                if (!best_name.empty()) {
                    if (selected_object_name == best_name) {
                        selected_object_name = "";
                        selected_object_type = "";
                    } else {
                        selected_object_name = best_name;
                        selected_object_type = best_type;
                        selected_object_screen_x = best_sx;
                        selected_object_screen_y = best_sy;
                    }
                } else {
                    selected_object_name = "";
                    selected_object_type = "";
                }
            }
        } else if (event.button.button == SDL_BUTTON_RIGHT) {
            mouse_right_pressed = false;
        }
    }
    else if (event.type == SDL_EVENT_MOUSE_MOTION) {
        float dx = event.motion.x - mouse_last_x;
        float dy = event.motion.y - mouse_last_y;
        mouse_last_x = event.motion.x;
        mouse_last_y = event.motion.y;

        if (mouse_left_pressed) {
            camera.yaw -= dx * 0.005;
            camera.pitch += dy * 0.005;

            const double margin = 0.01;
            if (camera.pitch > M_PI_2 - margin) camera.pitch = M_PI_2 - margin;
            if (camera.pitch < -M_PI_2 + margin) camera.pitch = -M_PI_2 + margin;
        }
        else if (mouse_right_pressed) {
            double scale = (std::min(window_width, window_height) * 0.45) / camera.distance;
            double cx = dx / scale;
            double cy = -dy / scale;

            double cos_p = std::cos(camera.pitch);
            double sin_p = std::sin(camera.pitch);
            double rx = cx;
            double ry = cy * sin_p;
            double rz = cy * cos_p;

            double cos_y = std::cos(camera.yaw);
            double sin_y = std::sin(camera.yaw);

            double pan_dx = rx * cos_y + ry * sin_y;
            double pan_dy = -rx * sin_y + ry * cos_y;
            double pan_dz = rz;

            camera.offset[0] += pan_dx;
            camera.offset[1] += pan_dy;
            camera.offset[2] += pan_dz;
        }
    }
    else if (event.type == SDL_EVENT_MOUSE_WHEEL) {
        if (event.wheel.y > 0.0f) {
            camera.distance /= 1.25;
        } else if (event.wheel.y < 0.0f) {
            camera.distance *= 1.25;
        }
        if (camera.distance < 1.0e4) camera.distance = 1.0e4;
        if (camera.distance > 1.0e14) camera.distance = 1.0e14;
    }
}

static void j2000_to_body_fixed(double vx, double vy, double vz,
                                double alpha0, double delta0, double W,
                                double& bx, double& by, double& bz) {
    // 1. Rotate around Z by (alpha0 + 90 deg)
    double angle1 = alpha0 + M_PI_2;
    double cos1 = std::cos(angle1);
    double sin1 = std::sin(angle1);
    double rx1 = vx * cos1 + vy * sin1;
    double ry1 = -vx * sin1 + vy * cos1;
    double rz1 = vz;

    // 2. Rotate around X by (90 deg - delta0)
    double angle2 = M_PI_2 - delta0;
    double cos2 = std::cos(angle2);
    double sin2 = std::sin(angle2);
    double rx2 = rx1;
    double ry2 = ry1 * cos2 + rz1 * sin2;
    double rz2 = -ry1 * sin2 + rz1 * cos2;

    // 3. Rotate around Z by W
    double cos3 = std::cos(W);
    double sin3 = std::sin(W);
    bx = rx2 * cos3 + ry2 * sin3;
    by = -rx2 * sin3 + ry2 * cos3;
    bz = rz2;
}

static void body_fixed_to_j2000(double bx, double by, double bz,
                                double alpha0, double delta0, double W,
                                double& vx, double& vy, double& vz) {
    // 1. Rotate around Z by -W (inverse)
    double cos3 = std::cos(W);
    double sin3 = std::sin(W);
    double rx2 = bx * cos3 - by * sin3;
    double ry2 = bx * sin3 + by * cos3;
    double rz2 = bz;

    // 2. Rotate around X by -(90 deg - delta0) (inverse)
    double angle2 = M_PI_2 - delta0;
    double cos2 = std::cos(angle2);
    double sin2 = std::sin(angle2);
    double rx1 = rx2;
    double ry1 = ry2 * cos2 - rz2 * sin2;
    double rz1 = ry2 * sin2 + rz2 * cos2;

    // 3. Rotate around Z by -(alpha0 + 90 deg) (inverse)
    double angle1 = alpha0 + M_PI_2;
    double cos1 = std::cos(angle1);
    double sin1 = std::sin(angle1);
    vx = rx1 * cos1 - ry1 * sin1;
    vy = rx1 * sin1 + ry1 * cos1;
    vz = rz1;
}

void SimulationRenderer::project_surface(double x, double y, double z, float& sx, float& sy, float& sz, const std::vector<Body>& massive_bodies) const {
    if (current_poi_index < 0 || current_poi_index >= (int)pois.size()) {
        sx = 0; sy = 0; sz = -1;
        return;
    }
    const auto& poi = pois[current_poi_index];

    // Find home body
    const Body* home = nullptr;
    for (const auto& b : massive_bodies) {
        if (b.name == poi.body_name) {
            home = &b;
            break;
        }
    }
    if (!home) {
        sx = 0; sy = 0; sz = -1;
        return;
    }

    // Compute Prime Meridian Angle W
    double W = home->W0;
    if (home->rotation_period != 0.0) {
        W += (2.0 * M_PI / home->rotation_period) * current_t_j2000;
    }
    W = std::fmod(W, 2.0 * M_PI);
    if (W < 0.0) W += 2.0 * M_PI;

    // Observer position in body-fixed frame
    double cos_lat = std::cos(poi.latitude);
    double sin_lat = std::sin(poi.latitude);
    double cos_lon = std::cos(poi.longitude);
    double sin_lon = std::sin(poi.longitude);

    double bx_obs = home->radius * cos_lat * cos_lon;
    double by_obs = home->radius * cos_lat * sin_lon;
    double bz_obs = home->radius * sin_lat;

    // Convert observer offset to J2000
    double jx_obs, jy_obs, jz_obs;
    body_fixed_to_j2000(bx_obs, by_obs, bz_obs, home->alpha0, home->delta0, W, jx_obs, jy_obs, jz_obs);

    double x_obs = home->pos[0] + jx_obs;
    double y_obs = home->pos[1] + jy_obs;
    double z_obs = home->pos[2] + jz_obs;

    // Relative line of sight
    double dx = x - x_obs;
    double dy = y - y_obs;
    double dz = z - z_obs;
    double dist = std::sqrt(dx*dx + dy*dy + dz*dz);

    // Local Zenith unit vector in J2000
    double jx_Z, jy_Z, jz_Z;
    body_fixed_to_j2000(cos_lat * cos_lon, cos_lat * sin_lon, sin_lat, home->alpha0, home->delta0, W, jx_Z, jy_Z, jz_Z);

    // Check if below horizon relative to center of body
    // Angle between line of sight vector (dx, dy, dz) and zenith normal (jx_Z, jy_Z, jz_Z)
    double dot_z = dx * jx_Z + dy * jy_Z + dz * jz_Z;
    
    // Convert basis vectors to J2000
    double jx_E, jy_E, jz_E;
    double jx_N, jy_N, jz_N;
    body_fixed_to_j2000(-sin_lon, cos_lon, 0.0, home->alpha0, home->delta0, W, jx_E, jy_E, jz_E);
    body_fixed_to_j2000(-sin_lat * cos_lon, -sin_lat * sin_lon, cos_lat, home->alpha0, home->delta0, W, jx_N, jy_N, jz_N);

    // Project line of sight onto local ENZ basis
    double vE = dx * jx_E + dy * jy_E + dz * jz_E;
    double vN = dx * jx_N + dy * jy_N + dz * jz_N;
    double vZ = dot_z; // Zenith component

    // Check if below horizon (Alt < 0)
    double altitude = std::asin(vZ / dist);
    if (altitude < 0.0) {
        sx = -10000; sy = -10000; sz = -1;
        return;
    }

    // Camera axes relative to local ENZ:
    // Yaw is Azimuth (East from North), Pitch is Altitude (Up from Horizon)
    double cos_y = std::cos(camera.yaw);
    double sin_y = std::sin(camera.yaw);
    double cos_p = std::cos(camera.pitch);
    double sin_p = std::sin(camera.pitch);

    double x_cam = vE * cos_y - vN * sin_y;
    double y_cam = -vE * sin_p * sin_y - vN * sin_p * cos_y + vZ * cos_p;
    double z_cam = vE * cos_p * sin_y + vN * cos_p * cos_y + vZ * sin_p;

    if (z_cam <= 1.0) { // Behind screen
        sx = -10000; sy = -10000; sz = -1;
        return;
    }

    double zoom = 6.0e12 / camera.distance;
    double f = std::min(window_width, window_height) * zoom;
    
    sx = (float)(window_width / 2.0 + (x_cam / z_cam) * f);
    sy = (float)(window_height / 2.0 - (y_cam / z_cam) * f);
    sz = (float)dist;
}

void SimulationRenderer::project_star_surface(double ra, double dec, float& sx, float& sy, const std::vector<Body>& massive_bodies) const {
    if (current_poi_index < 0 || current_poi_index >= (int)pois.size()) {
        sx = 0; sy = 0;
        return;
    }
    const auto& poi = pois[current_poi_index];

    const Body* home = nullptr;
    for (const auto& b : massive_bodies) {
        if (b.name == poi.body_name) {
            home = &b;
            break;
        }
    }
    if (!home) {
        sx = 0; sy = 0;
        return;
    }

    double W = home->W0;
    if (home->rotation_period != 0.0) {
        W += (2.0 * M_PI / home->rotation_period) * current_t_j2000;
    }
    W = std::fmod(W, 2.0 * M_PI);
    if (W < 0.0) W += 2.0 * M_PI;

    double cos_lat = std::cos(poi.latitude);
    double sin_lat = std::sin(poi.latitude);
    double cos_lon = std::cos(poi.longitude);
    double sin_lon = std::sin(poi.longitude);

    // Star direction unit vector in J2000
    double dx = std::cos(dec) * std::cos(ra);
    double dy = std::cos(dec) * std::sin(ra);
    double dz = std::sin(dec);

    // Local Zenith unit vector in J2000
    double jx_Z, jy_Z, jz_Z;
    body_fixed_to_j2000(cos_lat * cos_lon, cos_lat * sin_lon, sin_lat, home->alpha0, home->delta0, W, jx_Z, jy_Z, jz_Z);

    double dot_z = dx * jx_Z + dy * jy_Z + dz * jz_Z;
    if (dot_z < 0.0) { // Below horizon
        sx = -10000; sy = -10000;
        return;
    }

    double jx_E, jy_E, jz_E;
    double jx_N, jy_N, jz_N;
    body_fixed_to_j2000(-sin_lon, cos_lon, 0.0, home->alpha0, home->delta0, W, jx_E, jy_E, jz_E);
    body_fixed_to_j2000(-sin_lat * cos_lon, -sin_lat * sin_lon, cos_lat, home->alpha0, home->delta0, W, jx_N, jy_N, jz_N);

    double vE = dx * jx_E + dy * jy_E + dz * jz_E;
    double vN = dx * jx_N + dy * jy_N + dz * jz_N;
    double vZ = dot_z;

    double cos_y = std::cos(camera.yaw);
    double sin_y = std::sin(camera.yaw);
    double cos_p = std::cos(camera.pitch);
    double sin_p = std::sin(camera.pitch);

    double x_cam = vE * cos_y - vN * sin_y;
    double y_cam = -vE * sin_p * sin_y - vN * sin_p * cos_y + vZ * cos_p;
    double z_cam = vE * cos_p * sin_y + vN * cos_p * cos_y + vZ * sin_p;

    if (z_cam <= 0.01) {
        sx = -10000; sy = -10000;
        return;
    }

    double zoom = 6.0e12 / camera.distance;
    double f = std::min(window_width, window_height) * zoom;
    
    sx = (float)(window_width / 2.0 + (x_cam / z_cam) * f);
    sy = (float)(window_height / 2.0 - (y_cam / z_cam) * f);
}

void SimulationRenderer::project(double x, double y, double z, float& sx, float& sy, float& sz, const std::vector<Body>& massive_bodies, const std::vector<Body>& minor_bodies) const {
    if (current_poi_index != -1) {
        project_surface(x, y, z, sx, sy, sz, massive_bodies);
        return;
    }

    double tx = 0.0, ty = 0.0, tz = 0.0;
    if (camera.focused_index >= 0) {
        if (camera.focused_index < (int)massive_bodies.size()) {
            tx = massive_bodies[camera.focused_index].pos[0];
            ty = massive_bodies[camera.focused_index].pos[1];
            tz = massive_bodies[camera.focused_index].pos[2];
        } else {
            int comet_idx = camera.focused_index - (int)massive_bodies.size();
            int count = 0;
            for (const auto& b : minor_bodies) {
                if (b.is_comet) {
                    if (count == comet_idx) {
                        tx = b.pos[0];
                        ty = b.pos[1];
                        tz = b.pos[2];
                        break;
                    }
                    count++;
                }
            }
        }
    }

    double dx = x - (tx + camera.offset[0]);
    double dy = y - (ty + camera.offset[1]);
    double dz = z - (tz + camera.offset[2]);

    double cos_y = std::cos(camera.yaw);
    double sin_y = std::sin(camera.yaw);
    double rx = dx * cos_y - dy * sin_y;
    double ry = dx * sin_y + dy * cos_y;
    double rz = dz;

    double cos_p = std::cos(camera.pitch);
    double sin_p = std::sin(camera.pitch);
    double cx = rx;
    double cy = ry * sin_p + rz * cos_p;
    double cz = -ry * cos_p + rz * sin_p;

    double scale = (std::min(window_width, window_height) * 0.45) / camera.distance;
    
    sx = (float)(window_width / 2.0 + cx * scale);
    sy = (float)(window_height / 2.0 - cy * scale);
    sz = (float)(cz * scale);
}

void SimulationRenderer::project_star(double ra, double dec, float& sx, float& sy, const std::vector<Body>& massive_bodies) const {
    if (current_poi_index != -1) {
        project_star_surface(ra, dec, sx, sy, massive_bodies);
        return;
    }

    // 3D unit vector for star position
    double dx = std::cos(dec) * std::cos(ra);
    double dy = std::cos(dec) * std::sin(ra);
    double dz = std::sin(dec);

    // Apply yaw rotation
    double cos_y = std::cos(camera.yaw);
    double sin_y = std::sin(camera.yaw);
    double rx = dx * cos_y - dy * sin_y;
    double ry = dx * sin_y + dy * cos_y;
    double rz = dz;

    // Apply pitch rotation
    double cos_p = std::cos(camera.pitch);
    double sin_p = std::sin(camera.pitch);
    double cx = rx;
    double cy = ry * sin_p + rz * cos_p;
    double cz = -ry * cos_p + rz * sin_p;

    // Clip stars behind the camera
    if (cz <= 0.01) {
        sx = -10000;
        sy = -10000;
        return;
    }

    // Project using perspective projection so the star field covers the entire screen naturally.
    // We adjust the virtual focal length to match the current camera zoom (distance) relative to the default 40 AU scale.
    double zoom = 6.0e12 / camera.distance;
    
    // To keep background stars visually pleasing even at extreme zooms (preventing them from completely disappearing),
    // we apply a gentle logarithmic dampening to the star zoom factor.
    double star_zoom = 1.0;
    if (zoom > 1.0) {
        star_zoom = 1.0 + std::log(zoom);
    } else if (zoom < 1.0) {
        star_zoom = std::max(0.1, zoom);
    }
    
    double screen_scale = std::min(window_width, window_height) * 0.5 * star_zoom;
    
    sx = (float)(window_width / 2.0 + (cx / cz) * screen_scale);
    sy = (float)(window_height / 2.0 - (cy / cz) * screen_scale);
}

void SimulationRenderer::draw_filled_circle(float cx, float cy, float radius) {
    if (radius < 1.0f) radius = 1.0f;
    int r = (int)std::round(radius);
    for (int dy = -r; dy <= r; ++dy) {
        int dx = (int)std::sqrt(r * r - dy * dy);
        SDL_RenderLine(renderer, cx - dx, cy + dy, cx + dx, cy + dy);
    }
}

void SimulationRenderer::draw_filled_ellipse(float cx, float cy, float rx, float ry) {
    if (rx < 1.0f) rx = 1.0f;
    if (ry < 1.0f) ry = 1.0f;
    int ry_int = (int)std::round(ry);
    for (int dy = -ry_int; dy <= ry_int; ++dy) {
        double factor = std::sqrt(std::max(0.0, 1.0 - (double)(dy * dy) / (ry * ry)));
        int dx = (int)std::round(rx * factor);
        SDL_RenderLine(renderer, cx - dx, cy + dy, cx + dx, cy + dy);
    }
}

void SimulationRenderer::draw_textured_sphere(float cx, float cy, float radius, const Body& body, const std::vector<Body>& massive_bodies) {
    std::string name = body.name;
    for (auto& c : name) c = std::tolower(static_cast<unsigned char>(c));

    // Lookup cloud texture for Earth
    const Texture* cloud_tex = nullptr;
    if (body.id == "399" || body.name == "Earth" || name == "earth") {
        auto c_it = body_textures.find("earth_clouds");
        if (c_it != body_textures.end() && c_it->second.data) {
            cloud_tex = &c_it->second;
        }
    }

    // Lookup texture
    auto it = body_textures.find(name);
    if (it == body_textures.end() || !it->second.data) {
        // Fallback to solid color
        SDL_SetRenderDrawColor(renderer, body.color[0], body.color[1], body.color[2], 255);
        draw_filled_circle(cx, cy, radius);
        return;
    }

    const Texture& tex = it->second;
    int r = (int)std::round(radius);
    if (r < 2) {
        SDL_SetRenderDrawColor(renderer, body.color[0], body.color[1], body.color[2], 255);
        draw_filled_circle(cx, cy, radius);
        return;
    }

    // Optimization step size for large circles to keep CPU load low
    int step = 1;
    if (r > 150) {
        step = r / 150;
        if (step < 1) step = 1;
    }

    // Find Sun position relative to body
    double sun_pos[3] = {0.0, 0.0, 0.0};
    for (const auto& b : massive_bodies) {
        if (b.id == "10" || b.name == "Sun") {
            sun_pos[0] = b.pos[0];
            sun_pos[1] = b.pos[1];
            sun_pos[2] = b.pos[2];
            break;
        }
    }

    // Unit vector to the Sun
    double Lx = sun_pos[0] - body.pos[0];
    double Ly = sun_pos[1] - body.pos[1];
    double Lz = sun_pos[2] - body.pos[2];
    double L_len = std::sqrt(Lx*Lx + Ly*Ly + Lz*Lz);
    if (L_len > 0.0) {
        Lx /= L_len; Ly /= L_len; Lz /= L_len;
    } else {
        Lx = 0.0; Ly = 0.0; Lz = 1.0;
    }

    // Compute Prime Meridian angle W
    double W = body.W0;
    if (body.rotation_period != 0.0) {
        W += (2.0 * M_PI / body.rotation_period) * current_t_j2000;
    }
    W = std::fmod(W, 2.0 * M_PI);
    if (W < 0.0) W += 2.0 * M_PI;

    double cos_y = std::cos(camera.yaw);
    double sin_y = std::sin(camera.yaw);
    double cos_p = std::cos(camera.pitch);
    double sin_p = std::sin(camera.pitch);

    // Loop through bounding box pixels
    for (int dy = -r; dy <= r; dy += step) {
        int x_bound = (int)std::sqrt(r * r - dy * dy);
        for (int dx = -x_bound; dx <= x_bound; dx += step) {
            double bar_x = (double)dx / r;
            double bar_y = -(double)dy / r;
            double bar_z = std::sqrt(1.0 - bar_x*bar_x - bar_y*bar_y);

            // Rotate camera space to J2000
            double rx = bar_x;
            double ry = bar_y * sin_p - bar_z * cos_p;
            double rz = bar_y * cos_p + bar_z * sin_p;

            double nx = rx * cos_y - ry * sin_y;
            double ny = rx * sin_y + ry * cos_y;
            double nz = rz;

            // Convert J2000 unit vector to body-fixed
            double bx, by, bz;
            j2000_to_body_fixed(nx, ny, nz, body.alpha0, body.delta0, W, bx, by, bz);

            // Compute spherical coordinates
            double u = (std::atan2(by, bx) + M_PI) / (2.0 * M_PI);
            double v = std::acos(bz) / M_PI;

            // Clamp texture bounds
            int tx = (int)(u * (tex.width - 1));
            int ty = (int)(v * (tex.height - 1));
            if (tx < 0) tx = 0; if (tx >= tex.width) tx = tex.width - 1;
            if (ty < 0) ty = 0; if (ty >= tex.height) ty = tex.height - 1;

            // Sample RGBA
            int idx = (ty * tex.width + tx) * 4;
            unsigned char R = tex.data[idx];
            unsigned char G = tex.data[idx+1];
            unsigned char B = tex.data[idx+2];
            unsigned char A = tex.data[idx+3];

            if (cloud_tex) {
                double u_clouds = u + current_t_j2000 * 2.0e-6;
                u_clouds = std::fmod(u_clouds, 1.0);
                if (u_clouds < 0.0) u_clouds += 1.0;

                int ctx = (int)(u_clouds * (cloud_tex->width - 1));
                int cty = (int)(v * (cloud_tex->height - 1));
                if (ctx < 0) ctx = 0; if (ctx >= cloud_tex->width) ctx = cloud_tex->width - 1;
                if (cty < 0) cty = 0; if (cty >= cloud_tex->height) cty = cloud_tex->height - 1;

                int c_idx = (cty * cloud_tex->width + ctx) * 4;
                unsigned char c_R = cloud_tex->data[c_idx];
                unsigned char c_G = cloud_tex->data[c_idx+1];
                unsigned char c_B = cloud_tex->data[c_idx+2];
                unsigned char c_A = cloud_tex->data[c_idx+3];

                double alpha_c = (c_A / 255.0) * 0.85;
                R = (unsigned char)(R * (1.0 - alpha_c) + c_R * alpha_c);
                G = (unsigned char)(G * (1.0 - alpha_c) + c_G * alpha_c);
                B = (unsigned char)(B * (1.0 - alpha_c) + c_B * alpha_c);
            }

            // Lambertian light shading
            double dot_l = nx * Lx + ny * Ly + nz * Lz;
            double intensity = 0.03; // Ambient light
            if (dot_l > 0.0) {
                intensity += 0.97 * dot_l;
            }
            
            SDL_SetRenderDrawColor(renderer, 
                                   (unsigned char)(R * intensity), 
                                   (unsigned char)(G * intensity), 
                                   (unsigned char)(B * intensity), 
                                   A);
            if (step == 1) {
                SDL_RenderPoint(renderer, cx + dx, cy + dy);
            } else {
                SDL_FRect rect = { cx + dx, cy + dy, (float)step, (float)step };
                SDL_RenderFillRect(renderer, &rect);
            }
        }
    }
}

void SimulationRenderer::draw_sky_background(const std::vector<Body>& massive_bodies) {
    if (current_poi_index < 0 || current_poi_index >= (int)pois.size()) return;
    const auto& poi = pois[current_poi_index];

    // Find home body
    const Body* home = nullptr;
    for (const auto& b : massive_bodies) {
        if (b.name == poi.body_name) {
            home = &b;
            break;
        }
    }
    if (!home) return;

    // Find the Sun to compute daytime / twilight state
    const Body* sun = nullptr;
    for (const auto& b : massive_bodies) {
        if (b.id == "10" || b.name == "Sun") {
            sun = &b;
            break;
        }
    }

    double W = home->W0;
    if (home->rotation_period != 0.0) {
        W += (2.0 * M_PI / home->rotation_period) * current_t_j2000;
    }
    W = std::fmod(W, 2.0 * M_PI);
    if (W < 0.0) W += 2.0 * M_PI;

    // Local Zenith unit vector in J2000
    double cos_lat = std::cos(poi.latitude);
    double sin_lat = std::sin(poi.latitude);
    double cos_lon = std::cos(poi.longitude);
    double sin_lon = std::sin(poi.longitude);
    double jx_Z, jy_Z, jz_Z;
    body_fixed_to_j2000(cos_lat * cos_lon, cos_lat * sin_lon, sin_lat, home->alpha0, home->delta0, W, jx_Z, jy_Z, jz_Z);

    // Compute Sun Altitude
    double sun_alt = -0.5; // default below horizon
    double sun_vE = 0.0, sun_vN = 0.0, sun_vZ = 0.0;
    if (sun) {
        double dx = sun->pos[0] - home->pos[0];
        double dy = sun->pos[1] - home->pos[1];
        double dz = sun->pos[2] - home->pos[2];
        double dist = std::sqrt(dx*dx + dy*dy + dz*dz);
        double dot_z = dx * jx_Z + dy * jy_Z + dz * jz_Z;
        sun_alt = std::asin(dot_z / dist);

        // Sun relative direction vectors for atmospheric lighting orientation
        double jx_E, jy_E, jz_E;
        double jx_N, jy_N, jz_N;
        body_fixed_to_j2000(-sin_lon, cos_lon, 0.0, home->alpha0, home->delta0, W, jx_E, jy_E, jz_E);
        body_fixed_to_j2000(-sin_lat * cos_lon, -sin_lat * sin_lon, cos_lat, home->alpha0, home->delta0, W, jx_N, jy_N, jz_N);
        sun_vE = dx * jx_E + dy * jy_E + dz * jz_E;
        sun_vN = dx * jx_N + dy * jy_N + dz * jz_N;
        sun_vZ = dot_z;
    }

    // Determine Day Sky Color based on Home Body
    unsigned char day_sky_top[3] = {0, 0, 0};
    unsigned char day_sky_bot[3] = {0, 0, 0};
    bool has_atmosphere = false;
    if (poi.body_name == "Earth") {
        day_sky_top[0] = 30;  day_sky_top[1] = 80;  day_sky_top[2] = 200; // Deep blue
        day_sky_bot[0] = 130; day_sky_bot[1] = 180; day_sky_bot[2] = 255; // Light blue
        has_atmosphere = true;
    } else if (poi.body_name == "Mars") {
        day_sky_top[0] = 140; day_sky_top[1] = 90;  day_sky_top[2] = 60;  // Butterscotch top
        day_sky_bot[0] = 220; day_sky_bot[1] = 160; day_sky_bot[2] = 120; // Rusty pink horizon
        has_atmosphere = true;
    } else if (poi.body_name == "Venus") {
        day_sky_top[0] = 160; day_sky_top[1] = 110; day_sky_top[2] = 30;  // Deep orange-brown
        day_sky_bot[0] = 240; day_sky_bot[1] = 200; day_sky_bot[2] = 100; // Thick yellow
        has_atmosphere = true;
    } else if (poi.body_name == "Titan") {
        day_sky_top[0] = 120; day_sky_top[1] = 70;  day_sky_top[2] = 30;  // Orange haze
        day_sky_bot[0] = 200; day_sky_bot[1] = 130; day_sky_bot[2] = 60;  // Golden-yellow sky
        has_atmosphere = true;
    }

    // Interpolate Sky Intensity based on Sun Altitude (Sunset/Sunrise transitions)
    double intensity = 0.0;
    if (has_atmosphere) {
        if (sun_alt > 0.0) {
            intensity = 1.0;
        } else if (sun_alt > -12.0 * M_PI / 180.0) {
            intensity = 1.0 + (sun_alt / (12.0 * M_PI / 180.0));
        }
    }

    unsigned char sky_top[3] = {
        (unsigned char)(day_sky_top[0] * intensity),
        (unsigned char)(day_sky_top[1] * intensity),
        (unsigned char)(day_sky_top[2] * intensity)
    };
    unsigned char sky_bot[3] = {
        (unsigned char)(day_sky_bot[0] * intensity),
        (unsigned char)(day_sky_bot[1] * intensity),
        (unsigned char)(day_sky_bot[2] * intensity)
    };

    double zoom = 6.0e12 / camera.distance;
    double f = std::min(window_width, window_height) * zoom;
    double y_horizon_d = window_height / 2.0 + std::tan(camera.pitch) * f;
    int y_horizon = (int)std::round(y_horizon_d);

    // 1. Draw Sky (Gradient from top to horizon)
    if (y_horizon > 0) {
        int fill_limit = std::min(y_horizon, window_height);
        for (int y = 0; y < fill_limit; ++y) {
            double t = (double)y / y_horizon;
            unsigned char r = (unsigned char)(sky_top[0] * (1.0 - t) + sky_bot[0] * t);
            unsigned char g = (unsigned char)(sky_top[1] * (1.0 - t) + sky_bot[1] * t);
            unsigned char b = (unsigned char)(sky_top[2] * (1.0 - t) + sky_bot[2] * t);
            SDL_SetRenderDrawColor(renderer, r, g, b, 255);
            SDL_RenderLine(renderer, 0, y, window_width, y);
        }
    }

    // Fill area below horizon with deep black space first (will be covered by mountains/ground later)
    if (y_horizon < window_height) {
        int start_y = std::max(0, y_horizon);
        SDL_SetRenderDrawColor(renderer, 4, 4, 10, 255);
        SDL_FRect space_rect = { 0.0f, (float)start_y, (float)window_width, (float)(window_height - start_y) };
        SDL_RenderFillRect(renderer, &space_rect);
    }

    // 3. Draw Sunset Glow centered on the Sun
    if (has_atmosphere && intensity > 0.0) {
        float sx_sun, sy_sun;
        project_star_surface(std::atan2(sun_vE, sun_vN), sun_alt, sx_sun, sy_sun, massive_bodies);
        
        if (sx_sun > -200 && sx_sun < window_width + 200 && sy_sun > -200 && sy_sun < window_height + 200) {
            for (int r = 150; r >= 10; r -= 10) {
                unsigned char alpha = (unsigned char)(30 * (1.0 - (double)r / 150) * intensity);
                SDL_SetRenderDrawColor(renderer, 255, 180, 80, alpha);
                
                for (int cy = -r; cy <= r; cy += 2) {
                    int cx = (int)std::sqrt(r * r - cy * cy);
                    float sy_coord = sy_sun + cy;
                    if (sy_coord < y_horizon) {
                        SDL_RenderLine(renderer, sx_sun - cx, sy_coord, sx_sun + cx, sy_coord);
                    }
                }
            }
        }
    }
}

void SimulationRenderer::draw_ground_and_mountains(const std::vector<Body>& massive_bodies) {
    if (current_poi_index < 0 || current_poi_index >= (int)pois.size()) return;
    const auto& poi = pois[current_poi_index];

    // Find home body
    const Body* home = nullptr;
    for (const auto& b : massive_bodies) {
        if (b.name == poi.body_name) {
            home = &b;
            break;
        }
    }
    if (!home) return;

    // Find the Sun
    const Body* sun = nullptr;
    for (const auto& b : massive_bodies) {
        if (b.id == "10" || b.name == "Sun") {
            sun = &b;
            break;
        }
    }

    double W = home->W0;
    if (home->rotation_period != 0.0) {
        W += (2.0 * M_PI / home->rotation_period) * current_t_j2000;
    }
    W = std::fmod(W, 2.0 * M_PI);
    if (W < 0.0) W += 2.0 * M_PI;

    double cos_lat = std::cos(poi.latitude);
    double sin_lat = std::sin(poi.latitude);
    double cos_lon = std::cos(poi.longitude);
    double sin_lon = std::sin(poi.longitude);
    double jx_Z, jy_Z, jz_Z;
    body_fixed_to_j2000(cos_lat * cos_lon, cos_lat * sin_lon, sin_lat, home->alpha0, home->delta0, W, jx_Z, jy_Z, jz_Z);

    double sun_vE = 0.0, sun_vN = 0.0;
    if (sun) {
        double dx = sun->pos[0] - home->pos[0];
        double dy = sun->pos[1] - home->pos[1];
        double dz = sun->pos[2] - home->pos[2];
        double jx_E, jy_E, jz_E;
        double jx_N, jy_N, jz_N;
        body_fixed_to_j2000(-sin_lon, cos_lon, 0.0, home->alpha0, home->delta0, W, jx_E, jy_E, jz_E);
        body_fixed_to_j2000(-sin_lat * cos_lon, -sin_lat * sin_lon, cos_lat, home->alpha0, home->delta0, W, jx_N, jy_N, jz_N);
        sun_vE = dx * jx_E + dy * jy_E + dz * jz_E;
        sun_vN = dx * jx_N + dy * jy_N + dz * jz_N;
    }

    unsigned char ground_color[3] = {10, 10, 12};
    if (poi.body_name == "Earth") {
        ground_color[0] = 35; ground_color[1] = 55; ground_color[2] = 40;
    } else if (poi.body_name == "Mars") {
        ground_color[0] = 95; ground_color[1] = 55; ground_color[2] = 35;
    } else if (poi.body_name == "Venus") {
        ground_color[0] = 85; ground_color[1] = 60; ground_color[2] = 35;
    } else if (poi.body_name == "Titan") {
        ground_color[0] = 70; ground_color[1] = 45; ground_color[2] = 25;
    } else if (poi.body_name == "Moon") {
        ground_color[0] = 50; ground_color[1] = 50; ground_color[2] = 52;
    }

    double zoom = 6.0e12 / camera.distance;
    double f = std::min(window_width, window_height) * zoom;
    double y_horizon_d = window_height / 2.0 + std::tan(camera.pitch) * f;
    int y_horizon = (int)std::round(y_horizon_d);

    // 1. Draw opaque mountain silhouettes (drawn behind the foreground rocks/craters but on top of stars/planets)
    int mountain_base = std::max(0, y_horizon);
    if (mountain_base < window_height) {
        // A. Distant background mountains (smooth 1-pixel columns)
        unsigned char bg_r = (unsigned char)(ground_color[0] * 0.85);
        unsigned char bg_g = (unsigned char)(ground_color[1] * 0.85);
        unsigned char bg_b = (unsigned char)(ground_color[2] * 0.85);
        SDL_SetRenderDrawColor(renderer, bg_r, bg_g, bg_b, 255);

        for (int x = 0; x < window_width; ++x) {
            double az = camera.yaw + std::atan2(x - window_width / 2.0, f);
            float h = 20.0f + 18.0f * std::sin(az * 5.0) + 8.0f * std::cos(az * 11.0);
            if (poi.body_name == "Venus") h *= 0.2f;
            if (poi.body_name == "Titan") h *= 0.4f;

            if (h > 0.0f) {
                SDL_RenderLine(renderer, x, y_horizon - (int)h, x, window_height);
            }
        }

        // B. Foreground mountain range (smooth 1-pixel columns)
        unsigned char sil_r = (unsigned char)(ground_color[0] * 0.7);
        unsigned char sil_g = (unsigned char)(ground_color[1] * 0.7);
        unsigned char sil_b = (unsigned char)(ground_color[2] * 0.7);
        SDL_SetRenderDrawColor(renderer, sil_r, sil_g, sil_b, 255);

        for (int x = 0; x < window_width; ++x) {
            double az = camera.yaw + std::atan2(x - window_width / 2.0, f);
            float h = 30.0f + 15.0f * std::sin(az * 12.0) + 6.0f * std::cos(az * 35.0) + 3.0f * std::sin(az * 90.0);
            if (poi.body_name == "Venus") h *= 0.2f;
            if (poi.body_name == "Titan") h *= 0.4f;

            if (h > 0.0f) {
                SDL_RenderLine(renderer, x, y_horizon - (int)h, x, window_height);
            }
        }
    }

    // 2. Draw Ground (Solid color rectangle)
    if (y_horizon < window_height) {
        int start_y = std::max(0, y_horizon);
        SDL_SetRenderDrawColor(renderer, ground_color[0], ground_color[1], ground_color[2], 255);
        SDL_FRect ground_rect = { 0.0f, (float)start_y, (float)window_width, (float)(window_height - start_y) };
        SDL_RenderFillRect(renderer, &ground_rect);

        // If it's the Moon, draw procedural craters and rocks (as perspective-foreshortened ellipses!)
        if (poi.body_name == "Moon") {
            double cos_y = std::cos(camera.yaw);
            double sin_y = std::sin(camera.yaw);
            double cos_p = std::cos(camera.pitch);
            double sin_p = std::sin(camera.pitch);

            // Local projection lambda
            auto project_local = [&](double vE, double vN, double vZ, float& sx, float& sy, double& z_cam) -> bool {
                double x_cam = vE * cos_y - vN * sin_y;
                double y_cam = -vE * sin_p * sin_y - vN * sin_p * cos_y + vZ * cos_p;
                z_cam = vE * cos_p * sin_y + vN * cos_p * cos_y + vZ * sin_p;
                if (z_cam <= 0.1) return false;
                sx = (float)(window_width / 2.0 + (x_cam / z_cam) * f);
                sy = (float)(window_height / 2.0 - (y_cam / z_cam) * f);
                return true;
            };

            // Seed deterministic random generator
            uint32_t seed = (uint32_t)(std::abs(poi.latitude) * 1e5 + std::abs(poi.longitude) * 1e3 + 12345);
            auto rand_float = [&]() -> float {
                seed = seed * 1664525 + 1013904223;
                return (float)(seed & 0xFFFF) / 65535.0f;
            };

            // 1. Draw faint ejecta blankets / soil patches (to break up solid color)
            for (int i = 0; i < 25; ++i) {
                double vN = 10.0 + 180.0 * rand_float();
                double vE = -100.0 + 200.0 * rand_float();
                float sx, sy;
                double z_cam;
                if (project_local(vE, vN, -1.5, sx, sy, z_cam)) {
                    float size = (float)((10.0 + 35.0 * rand_float()) / z_cam * f);
                    if (size > 2.0f && sy >= start_y) {
                        double aspect = (double)(sy - y_horizon) / f;
                        if (aspect < 0.05) aspect = 0.05;
                        if (aspect > 1.0) aspect = 1.0;
                        float size_y = size * (float)aspect;

                        // Mix of 70% bright ejecta blankets and 30% dark basalt patches
                        if (rand_float() < 0.7f) {
                            // Bright ejecta
                            SDL_SetRenderDrawColor(renderer, 
                                                   (Uint8)std::min(255, ground_color[0] + 30), 
                                                   (Uint8)std::min(255, ground_color[1] + 30), 
                                                   (Uint8)std::min(255, ground_color[2] + 30), 
                                                   75);
                        } else {
                            // Dark basalt patches
                            SDL_SetRenderDrawColor(renderer, 
                                                   (Uint8)std::max(0, ground_color[0] - 18), 
                                                   (Uint8)std::max(0, ground_color[1] - 18), 
                                                   (Uint8)std::max(0, ground_color[2] - 18), 
                                                   110);
                        }
                        draw_filled_ellipse(sx, sy, size, size_y);
                    }
                }
            }

            // 2. Draw grainy regolith sand/dust points
            for (int i = 0; i < 15000; ++i) {
                float gx = rand_float() * window_width;
                float gy = start_y + rand_float() * (window_height - start_y);
                int color_offset = (int)(-22 + 44 * rand_float());
                SDL_SetRenderDrawColor(renderer, 
                                       (Uint8)std::clamp(ground_color[0] + color_offset, 0, 255),
                                       (Uint8)std::clamp(ground_color[1] + color_offset, 0, 255),
                                       (Uint8)std::clamp(ground_color[2] + color_offset, 0, 255), 
                                       255);
                
                // Draw as a 2-pixel horizontal grain in the near foreground for more texture depth
                if (gy > window_height - 180.0f && rand_float() < 0.25f) {
                    SDL_RenderPoint(renderer, gx, gy);
                    SDL_RenderPoint(renderer, gx + 1.0f, gy);
                } else {
                    SDL_RenderPoint(renderer, gx, gy);
                }
            }

            // A. Draw craters (drawn first, furthest to closest)
            struct ProceduralItem {
                double vE, vN, vZ, size;
            };
            std::vector<ProceduralItem> craters;
            for (int i = 0; i < 25; ++i) {
                double vN = 5.0 + 200.0 * rand_float();
                double vE = -120.0 + 240.0 * rand_float();
                double size = 1.0 + 4.0 * rand_float(); // radius in meters
                craters.push_back({vE, vN, -1.5, size});
            }
            std::sort(craters.begin(), craters.end(), [](const ProceduralItem& a, const ProceduralItem& b) {
                return a.vN > b.vN;
            });

            for (const auto& c : craters) {
                float sx, sy;
                double z_cam;
                if (project_local(c.vE, c.vN, c.vZ, sx, sy, z_cam)) {
                    float c_radius = (float)(c.size / z_cam * f);
                    if (c_radius >= 2.0f && sy >= start_y) {
                        // Foreshortening aspect ratio based on distance below horizon
                        double aspect = (double)(sy - y_horizon) / f;
                        if (aspect < 0.05) aspect = 0.05;
                        if (aspect > 1.0) aspect = 1.0;
                        float c_radius_y = c_radius * (float)aspect;

                        // Crater bowl shadow (dark)
                        SDL_SetRenderDrawColor(renderer, (Uint8)std::max(0, ground_color[0] - 15), (Uint8)std::max(0, ground_color[1] - 15), (Uint8)std::max(0, ground_color[2] - 15), 255);
                        draw_filled_ellipse(sx, sy, c_radius, c_radius_y);
                        
                        // Sunlit rim crescent
                        double sun_len = std::sqrt(sun_vE*sun_vE + sun_vN*sun_vN);
                        if (sun_len > 0.0) {
                            float ox = (float)((sun_vE / sun_len) * c_radius * 0.2f);
                            float oy = (float)((sun_vN / sun_len) * c_radius_y * 0.2f);
                            
                            SDL_SetRenderDrawColor(renderer, (Uint8)std::min(255, ground_color[0] + 15), (Uint8)std::min(255, ground_color[1] + 15), (Uint8)std::min(255, ground_color[2] + 15), 255);
                            draw_filled_ellipse(sx + ox, sy + oy, c_radius * 0.95f, c_radius_y * 0.95f);
                            
                            SDL_SetRenderDrawColor(renderer, (Uint8)std::max(0, ground_color[0] - 15), (Uint8)std::max(0, ground_color[1] - 15), (Uint8)std::max(0, ground_color[2] - 15), 255);
                            draw_filled_ellipse(sx, sy, c_radius * 0.88f, c_radius_y * 0.88f);
                        }
                    }
                }
            }

            // B. Draw rocks (drawn on top of craters)
            std::vector<ProceduralItem> rocks;
            for (int i = 0; i < 150; ++i) {
                double vN = 2.0 + 150.0 * rand_float();
                double vE = -80.0 + 160.0 * rand_float();
                double size = 0.1 + 0.8 * rand_float(); // radius in meters
                rocks.push_back({vE, vN, -1.5, size});
            }
            std::sort(rocks.begin(), rocks.end(), [](const ProceduralItem& a, const ProceduralItem& b) {
                return a.vN > b.vN;
            });

            for (const auto& r : rocks) {
                float sx, sy;
                double z_cam;
                if (project_local(r.vE, r.vN, r.vZ, sx, sy, z_cam)) {
                    float r_size = (float)(r.size / z_cam * f);
                    if (r_size >= 1.0f && sy >= start_y) {
                        double aspect = (double)(sy - y_horizon) / f;
                        if (aspect < 0.05) aspect = 0.05;
                        if (aspect > 1.0) aspect = 1.0;
                        float r_size_y = r_size * (float)aspect;

                        // Rock shadow
                        double sun_len = std::sqrt(sun_vE*sun_vE + sun_vN*sun_vN);
                        if (sun_len > 0.0) {
                            float shx = sx - (float)((sun_vE / sun_len) * r_size * 0.6f);
                            float shy = sy - (float)((sun_vN / sun_len) * r_size_y * 0.6f);
                            SDL_SetRenderDrawColor(renderer, (Uint8)std::max(0, ground_color[0] - 25), (Uint8)std::max(0, ground_color[1] - 25), (Uint8)std::max(0, ground_color[2] - 25), 255);
                            draw_filled_ellipse(shx, shy, r_size * 1.1f, r_size_y * 1.1f);
                        }

                        // Sunlit rock body
                        SDL_SetRenderDrawColor(renderer, (Uint8)std::min(255, ground_color[0] + 25), (Uint8)std::min(255, ground_color[1] + 25), (Uint8)std::min(255, ground_color[2] + 25), 255);
                        draw_filled_ellipse(sx, sy, r_size, r_size_y);
                    }
                }
            }
        }
    }
}


void SimulationRenderer::draw_char(char c, float x, float y, float scale) {
    if (c < 32 || c > 126) return;
    int idx = c - 32;
    
    int ix = (int)std::round(x);
    int iy = (int)std::round(y);
    int iscale = (int)std::round(scale);
    if (iscale < 1) iscale = 1;
    
    for (int row = 0; row < 8; ++row) {
        unsigned char bits = font8x8[idx][row];
        for (int col = 0; col < 8; ++col) {
            if (bits & (0x80 >> col)) {
                SDL_FRect r;
                r.x = (float)(ix + col * iscale);
                r.y = (float)(iy + row * iscale);
                r.w = (float)iscale;
                r.h = (float)iscale;
                SDL_RenderFillRect(renderer, &r);
            }
        }
    }
}

void SimulationRenderer::draw_string(const std::string& str, float x, float y, float scale) {
    float cur_x = std::round(x);
    float cur_y = std::round(y);
    float step = std::round(8.0f * scale);
    float newline_step = std::round(9.0f * scale);
    
    for (char c : str) {
        if (c == '\n') {
            cur_y += newline_step;
            cur_x = std::round(x);
        } else {
            draw_char(c, cur_x, cur_y, scale);
            cur_x += step;
        }
    }
}

static std::string jd_to_gregorian_str(double jd) {
    double jd_adj = jd + 0.5;
    long long I = (long long)std::floor(jd_adj);
    double F = jd_adj - I;

    long long l = I + 68569;
    long long n = (4 * l) / 146097;
    l = l - (146097 * n + 3) / 4;
    long long i = (4000 * (l + 1)) / 1461001;
    l = l - (1461 * i) / 4 + 31;
    long long j = (80 * l) / 2447;
    
    int day = (int)(l - (2447 * j) / 80);
    l = j / 11;
    int month = (int)(j + 2 - (12 * l));
    int year = (int)(100 * (n - 49) + i + l);

    double day_frac = F * 24.0;
    int hour = (int)std::floor(day_frac);
    double min_frac = (day_frac - hour) * 60.0;
    int minute = (int)std::floor(min_frac);
    double sec_frac = (min_frac - minute) * 60.0;
    int second = (int)std::round(sec_frac);

    if (second >= 60) {
        second = 0;
        minute++;
        if (minute >= 60) {
            minute = 0;
            hour++;
            if (hour >= 24) {
                hour = 0;
                day++;
            }
        }
    }

    std::stringstream ss;
    ss << year << "-" 
       << std::setfill('0') << std::setw(2) << month << "-" 
       << std::setfill('0') << std::setw(2) << day << " " 
       << std::setfill('0') << std::setw(2) << hour << ":" 
       << std::setfill('0') << std::setw(2) << minute << ":" 
       << std::setfill('0') << std::setw(2) << second;
    return ss.str();
}

void SimulationRenderer::draw_ui(const std::vector<Body>& massive_bodies, const std::vector<Body>& minor_bodies, const std::string& epoch_date, double sim_speed_factor, bool is_paused, double current_time_offset, double epoch_jd) {
    // 1. Draw dashboard container (Glassmorphic dark panel at top-left)
    SDL_SetRenderDrawColor(renderer, 15, 15, 25, 200);
    SDL_FRect panel_rect = { 15.0f, 15.0f, 390.0f, 170.0f };
    SDL_RenderFillRect(renderer, &panel_rect);
    SDL_SetRenderDrawColor(renderer, 60, 80, 120, 255);
    SDL_RenderRect(renderer, &panel_rect);

    SDL_SetRenderDrawColor(renderer, 0, 180, 255, 255);
    draw_string("SOLAR SYSTEM SIMULATOR", 25.0f, 25.0f, 2.0f);
    
    SDL_SetRenderDrawColor(renderer, 220, 220, 255, 255);
    std::stringstream ss;
    ss << "Epoch Date: " << epoch_date << "\n";
    ss << "Current JD: " << std::fixed << std::setprecision(4) << current_jd 
       << " (" << jd_to_gregorian_str(current_jd) << ")\n";
    
    double elapsed_days = current_time_offset / 86400.0;
    if (std::abs(elapsed_days) > 365.25) {
        ss << "Elapsed:    " << std::fixed << std::setprecision(2) << (elapsed_days / 365.25) << " years\n";
    } else {
        ss << "Elapsed:    " << std::fixed << std::setprecision(1) << elapsed_days << " days\n";
    }

    double warp_days_sec = std::abs(sim_speed_factor) / 86400.0;
    ss << "Time Warp:  ";
    if (sim_speed_factor < 0.0) ss << "-";
    if (warp_days_sec < 0.1) {
        ss << std::fixed << std::setprecision(3) << warp_days_sec << " d/s (dt=" << std::abs(sim_speed_factor)/3600.0 << " hrs)\n";
    } else if (warp_days_sec > 30.0) {
        ss << std::fixed << std::setprecision(1) << (warp_days_sec / 365.25) << " yrs/s\n";
    } else {
        ss << std::fixed << std::setprecision(1) << warp_days_sec << " days/s\n";
    }
    
    ss << "Status:     " << (is_paused ? "[PAUSED]" : "[RUNNING]") << "\n";
    
    // Viewpoint Info (Surface POI vs Space Orbit Camera)
    if (current_poi_index != -1) {
        const auto& poi = pois[current_poi_index];
        ss << "Camera Mode: Surface Viewport\n";
        ss << "Location:    " << poi.name << " (" << poi.body_name << ")\n";
        
        // Display Yaw/Pitch transformed to Azimuth/Altitude degrees
        double az_deg = std::fmod(camera.yaw * 180.0 / M_PI, 360.0);
        if (az_deg < 0.0) az_deg += 360.0;
        double alt_deg = camera.pitch * 180.0 / M_PI;
        
        ss << "Look Dir:   Az " << std::fixed << std::setprecision(1) << az_deg << " deg | Alt " << alt_deg << " deg\n";
    } else {
        ss << "Camera Mode: Space Overview\n";
        ss << "Focus:       " << get_focused_name(massive_bodies, minor_bodies) << "\n";
    }
    
    // Objects counter
    int massive_count = (int)massive_bodies.size();
    int minor_count = (int)minor_bodies.size();
    ss << "Objects:    " << massive_count << " massive | " << minor_count << " minor\n";
    
    // Toggles state info
    ss << "Toggles:    Stars:" << (show_stars ? "ON" : "OFF") 
       << " | Ast:" << (show_asteroids ? "ON" : "OFF") 
       << " | Trl:" << (show_trails ? "ON" : "OFF") << "\n";
    
    // Earth analytical drift calibration
    double drift = get_earth_drift(massive_bodies, current_jd);
    ss << "Earth drift: " << std::fixed << std::setprecision(3) << (drift / 1000.0) << " km\n";
    
    // Keyboard instructions shortcut guide
    ss << "Hotkeys:    [N] Now | [I] Reverse\n"
       << "            [P] POI | [Tab] Focus\n"
       << "            [Arrows] Look Dir | [Space] Pause";
    
    draw_string(ss.str(), 25.0f, 55.0f, 1.0f);

    // 2. Draw selected body details panel at bottom-left
    if (camera.focused_index >= 0) {
        const Body* fb = nullptr;
        bool is_comet = false;
        
        if (camera.focused_index < (int)massive_bodies.size()) {
            fb = &massive_bodies[camera.focused_index];
        } else {
            int comet_idx = camera.focused_index - (int)massive_bodies.size();
            int count = 0;
            for (const auto& b : minor_bodies) {
                if (b.is_comet) {
                    if (count == comet_idx) {
                        fb = &b;
                        is_comet = true;
                        break;
                    }
                    count++;
                }
            }
        }

        if (fb) {
            SDL_SetRenderDrawColor(renderer, 15, 15, 25, 200);
            SDL_FRect det_rect = { 15.0f, window_height - 155.0f, 360.0f, 140.0f };
            SDL_RenderFillRect(renderer, &det_rect);
            SDL_SetRenderDrawColor(renderer, fb->color[0], fb->color[1], fb->color[2], 255);
            SDL_RenderRect(renderer, &det_rect);

            SDL_SetRenderDrawColor(renderer, fb->color[0], fb->color[1], fb->color[2], 255);
            draw_string(fb->name, 25.0f, window_height - 145.0f, 2.0f);

            std::stringstream ss_det;
            double v_x = fb->vel[0], v_y = fb->vel[1], v_z = fb->vel[2];
            double p_dist = 0.0;
            bool has_parent = false;
            
            if (!fb->parent.empty()) {
                for (const auto& p : massive_bodies) {
                    if (p.id == fb->parent) {
                        v_x -= p.vel[0];
                        v_y -= p.vel[1];
                        v_z -= p.vel[2];
                        double dx = fb->pos[0] - p.pos[0];
                        double dy = fb->pos[1] - p.pos[1];
                        double dz = fb->pos[2] - p.pos[2];
                        p_dist = std::sqrt(dx*dx + dy*dy + dz*dz);
                        has_parent = true;
                        break;
                    }
                }
            }
            
            double speed = std::sqrt(v_x*v_x + v_y*v_y + v_z*v_z);
            
            if (!is_comet) {
                ss_det << "Mass (GM):  " << std::scientific << std::setprecision(4) << fb->gm << " m^3/s^2\n";
                ss_det << "Radius:     " << std::fixed << std::setprecision(0) << (fb->radius / 1000.0) << " km\n";
            } else {
                ss_det << "Mass (GM):  Massless particle\n";
                ss_det << "Type:       Comet\n";
            }
            
            if (has_parent) {
                ss_det << "Orbiting:   " << (fb->parent == "10" ? "Sun" : "Planet (ID " + fb->parent + ")") << "\n";
                ss_det << "Orb. Speed: " << std::fixed << std::setprecision(3) << (speed / 1000.0) << " km/s\n";
                if (p_dist > 1.496e11) {
                    ss_det << "Distance:   " << std::fixed << std::setprecision(4) << (p_dist / 1.495978707e11) << " AU\n";
                } else {
                    ss_det << "Distance:   " << std::fixed << std::setprecision(0) << (p_dist / 1000.0) << " km\n";
                }
            } else {
                ss_det << "Speed (SSB):" << std::fixed << std::setprecision(3) << (speed / 1000.0) << " km/s\n";
                ss_det << "Type:       Central Body / Star\n";
            }
            
            SDL_SetRenderDrawColor(renderer, 220, 220, 255, 255);
            draw_string(ss_det.str(), 25.0f, window_height - 115.0f, 1.0f);
        }
    }

    // 3. Draw Legend / Quick Shortcuts at top-right
    SDL_SetRenderDrawColor(renderer, 15, 15, 25, 200);
    SDL_FRect help_rect = { window_width - 295.0f, 15.0f, 280.0f, 180.0f };
    SDL_RenderFillRect(renderer, &help_rect);
    SDL_SetRenderDrawColor(renderer, 60, 80, 120, 255);
    SDL_RenderRect(renderer, &help_rect);

    SDL_SetRenderDrawColor(renderer, 0, 180, 255, 255);
    draw_string("KEYBOARD & MOUSE", window_width - 285.0f, 25.0f, 1.0f);

    SDL_SetRenderDrawColor(renderer, 180, 190, 220, 255);
    std::string help_text = 
        "[Tab]     Cycle Focus Target\n"
        "[Space]   Pause / Resume\n"
        "[ [ / ] ] Time speed - / +\n"
        "[Mouse L] Rotate (pitch/yaw)\n"
        "[Mouse R] Pan Viewport\n"
        "[Scroll]  Zoom In / Out\n"
        "[R]       Reset Camera View\n"
        "[T]       Toggle Trails\n"
        "[L]       Size Scale (Log/Phys)\n"
        "[S]       Toggle Stars BG\n"
        "[A]       Toggle Asteroids\n"
        "[C]       Toggle Star Names\n"
        "[D]       Toggle Asteroid Names\n"
        "[L-Click] Select body / star\n"
        "[H]       Toggle HUD overlay";
    draw_string(help_text, window_width - 285.0f, 47.0f, 1.0f);

    // 4. Draw list of major bodies at the right (sidebar)
    SDL_SetRenderDrawColor(renderer, 15, 15, 25, 200);
    SDL_FRect list_rect = { window_width - 295.0f, 205.0f, 280.0f, 420.0f };
    SDL_RenderFillRect(renderer, &list_rect);
    SDL_SetRenderDrawColor(renderer, 60, 80, 120, 255);
    SDL_RenderRect(renderer, &list_rect);

    SDL_SetRenderDrawColor(renderer, 0, 180, 255, 255);
    draw_string("CELESTIAL BODIES", window_width - 285.0f, 215.0f, 1.0f);

    float item_y = 240.0f;
    for (size_t i = 0; i < massive_bodies.size(); ++i) {
        const auto& b = massive_bodies[i];
        bool is_major = (b.parent == "" || b.parent == "10" || b.id == "301" || b.id == "606" || b.id == "503");
        if (!is_major) continue;

        if (item_y > 305.0f + 320.0f - 20.0f) break;

        if ((int)i == camera.focused_index) {
            SDL_SetRenderDrawColor(renderer, 40, 60, 100, 255);
            SDL_FRect high_rect = { window_width - 290.0f, item_y - 2.0f, 270.0f, 14.0f };
            SDL_RenderFillRect(renderer, &high_rect);
            SDL_SetRenderDrawColor(renderer, 0, 200, 255, 255);
        } else {
            SDL_SetRenderDrawColor(renderer, b.color[0], b.color[1], b.color[2], 255);
        }

        std::string name_str = b.name;
        if (b.parent != "" && b.parent != "10") {
            name_str = " -> " + name_str;
        }
        draw_string(name_str, window_width - 280.0f, item_y, 1.0f);
        item_y += 15.0f;
    }

    // Draw comets in the list too!
    int comet_idx_base = (int)massive_bodies.size();
    int current_comet_num = 0;
    for (const auto& b : minor_bodies) {
        if (b.is_comet) {
            if (item_y > 305.0f + 320.0f - 20.0f) break;
            
            int this_focused_idx = comet_idx_base + current_comet_num;
            if (this_focused_idx == camera.focused_index) {
                SDL_SetRenderDrawColor(renderer, 40, 60, 100, 255);
                SDL_FRect high_rect = { window_width - 290.0f, item_y - 2.0f, 270.0f, 14.0f };
                SDL_RenderFillRect(renderer, &high_rect);
                SDL_SetRenderDrawColor(renderer, 0, 200, 255, 255);
            } else {
                SDL_SetRenderDrawColor(renderer, b.color[0], b.color[1], b.color[2], 255);
            }

            draw_string(" * " + b.name, window_width - 280.0f, item_y, 1.0f);
            item_y += 15.0f;
            current_comet_num++;
        }
    }
}

void SimulationRenderer::render(const std::vector<Body>& massive_bodies, const std::vector<Body>& minor_bodies, const std::vector<Star>& stars, const std::string& epoch_date, double sim_speed_factor, bool is_paused, double current_time_offset, double epoch_jd) {
    // Update time references
    starting_epoch_jd = epoch_jd;
    current_jd = epoch_jd + current_time_offset / 86400.0;
    current_t_j2000 = (current_jd - 2451545.0) * 86400.0;

    // 1. Draw Sky Dome in POI camera mode
    if (current_poi_index != -1) {
        draw_sky_background(massive_bodies);
    } else {
        // Clear Screen to Deep Space Navy Black
        SDL_SetRenderDrawColor(renderer, 4, 4, 10, 255);
        SDL_RenderClear(renderer);
    }

    double scale = (std::min(window_width, window_height) * 0.45) / camera.distance;

    // 2. Draw Fixed Background Stars
    if (show_stars) {
        for (const auto& star : stars) {
            float sx, sy;
            project_star(star.ra, star.dec, sx, sy, massive_bodies);
            
            if (sx < 0 || sx > window_width || sy < 0 || sy > window_height) {
                continue;
            }
            
            // Map magnitude (range -1.5 to 5.0) to brightness
            double norm = (5.0 - star.mag) / 6.5;
            if (norm < 0.1) norm = 0.1;
            if (norm > 1.0) norm = 1.0;
            
            Uint8 brightness = (Uint8)(30 + 225 * norm);
            SDL_SetRenderDrawColor(renderer, brightness, brightness, (Uint8)(brightness * 1.05), 255);
            
            // Draw brighter stars slightly larger
            if (star.mag < 1.8) {
                SDL_RenderPoint(renderer, sx, sy);
                SDL_RenderPoint(renderer, sx - 1, sy);
                SDL_RenderPoint(renderer, sx + 1, sy);
                SDL_RenderPoint(renderer, sx, sy - 1);
                SDL_RenderPoint(renderer, sx, sy + 1);
            } else {
                SDL_RenderPoint(renderer, sx, sy);
            }
            if (show_star_labels && show_ui) {
                SDL_SetRenderDrawColor(renderer, 100, 160, 220, 150);
                draw_string(star.name, sx + 5.0f, sy - 4.0f, 0.8f);
            }
        }
    }

    // 3. Draw Orbital Trails
    if (show_trails && show_ui) {
        // A. Massive bodies trails
        for (const auto& b : massive_bodies) {
            if (b.trail.size() < 2) continue;
            for (size_t i = 1; i < b.trail.size(); ++i) {
                float x1, y1, z1;
                float x2, y2, z2;
                project(b.trail[i-1].pos[0], b.trail[i-1].pos[1], b.trail[i-1].pos[2], x1, y1, z1, massive_bodies, minor_bodies);
                project(b.trail[i].pos[0], b.trail[i].pos[1], b.trail[i].pos[2], x2, y2, z2, massive_bodies, minor_bodies);

                if ((x1 < 0 && x2 < 0) || (x1 > window_width && x2 > window_width) ||
                    (y1 < 0 && y2 < 0) || (y1 > window_height && y2 > window_height)) {
                    continue;
                }

                float age_ratio = (float)i / (float)b.trail.size();
                Uint8 alpha = (Uint8)(130.0f * age_ratio);

                SDL_SetRenderDrawColor(renderer, b.color[0], b.color[1], b.color[2], alpha);
                SDL_RenderLine(renderer, x1, y1, x2, y2);
            }
        }
        
        // B. Comets trails
        if (show_asteroids) {
            for (const auto& b : minor_bodies) {
                if (b.is_comet && b.trail.size() >= 2) {
                    for (size_t i = 1; i < b.trail.size(); ++i) {
                        float x1, y1, z1;
                        float x2, y2, z2;
                        project(b.trail[i-1].pos[0], b.trail[i-1].pos[1], b.trail[i-1].pos[2], x1, y1, z1, massive_bodies, minor_bodies);
                        project(b.trail[i].pos[0], b.trail[i].pos[1], b.trail[i].pos[2], x2, y2, z2, massive_bodies, minor_bodies);

                        if ((x1 < 0 && x2 < 0) || (x1 > window_width && x2 > window_width) ||
                            (y1 < 0 && y2 < 0) || (y1 > window_height && y2 > window_height)) {
                            continue;
                        }

                        float age_ratio = (float)i / (float)b.trail.size();
                        Uint8 alpha = (Uint8)(100.0f * age_ratio);

                        SDL_SetRenderDrawColor(renderer, b.color[0], b.color[1], b.color[2], alpha);
                        SDL_RenderLine(renderer, x1, y1, x2, y2);
                    }
                }
            }
        }
    }

    // 4. Draw Massless Minor Bodies (Asteroids and Comets)
    if (show_asteroids) {
        for (const auto& b : minor_bodies) {
            float sx, sy, sz;
            project(b.pos[0], b.pos[1], b.pos[2], sx, sy, sz, massive_bodies, minor_bodies);
            
            if (sx < -20 || sx > window_width + 20 || sy < -20 || sy > window_height + 20) {
                continue;
            }
            
            if (b.is_comet) {
                // Draw comet glow
                SDL_SetRenderDrawColor(renderer, b.color[0], b.color[1], b.color[2], 70);
                draw_filled_circle(sx, sy, 5.0f);
                SDL_SetRenderDrawColor(renderer, b.color[0], b.color[1], b.color[2], 255);
                draw_filled_circle(sx, sy, 2.0f);
                
                if (show_ui) {
                    SDL_SetRenderDrawColor(renderer, 150, 255, 230, 200);
                    draw_string(b.name, sx + 6.0f, sy - 4.0f, 1.0f);
                }
            } else {
                // Draw asteroid as a single point
                SDL_SetRenderDrawColor(renderer, b.color[0], b.color[1], b.color[2], 180);
                SDL_RenderPoint(renderer, sx, sy);
                
                if (show_asteroid_labels && show_ui) {
                    SDL_SetRenderDrawColor(renderer, 150, 150, 150, 120);
                    draw_string(b.name, sx + 5.0f, sy - 4.0f, 0.7f);
                }
            }
        }
    }

    // 5. Draw Massive major bodies (Depth Sorted)
    struct RenderItem {
        size_t index;
        float sx, sy, sz;
    };
    std::vector<RenderItem> items;
    items.reserve(massive_bodies.size());

    for (size_t i = 0; i < massive_bodies.size(); ++i) {
        float sx, sy, sz;
        project(massive_bodies[i].pos[0], massive_bodies[i].pos[1], massive_bodies[i].pos[2], sx, sy, sz, massive_bodies, minor_bodies);
        items.push_back({ i, sx, sy, sz });
    }

    std::sort(items.begin(), items.end(), [](const RenderItem& a, const RenderItem& b) {
        return a.sz < b.sz;
    });

    for (const auto& item : items) {
        const auto& b = massive_bodies[item.index];
        float sx = item.sx;
        float sy = item.sy;

        if (sx < -200 || sx > window_width + 200 || sy < -200 || sy > window_height + 200) {
            continue;
        }

        double physical_radius = b.radius * scale;
        if (current_poi_index != -1) {
            double zoom = 6.0e12 / camera.distance;
            double f = std::min(window_width, window_height) * zoom;
            if (item.sz > 0.0) {
                physical_radius = (b.radius / item.sz) * f;
            }
        }
        double log_radius = 2.0;
        if (logarithmic_size) {
            double log_val = std::log10(b.radius);
            log_radius = std::max(2.0, (log_val - 3.5) * 2.5);
            // Scale down moons in logarithmic mode to keep them from covering the parent planet
            if (b.parent != "" && b.parent != "10") {
                log_radius = std::max(1.5, log_radius * 0.35);
            }
        }
        float render_radius = (float)(logarithmic_size ? std::max(physical_radius, log_radius) : physical_radius);
        if (render_radius < 1.5f) render_radius = 1.5f;

        // Atmosphere glow
        if (b.id == "10") {
            SDL_SetRenderDrawColor(renderer, b.color[0], b.color[1], b.color[2], 40);
            draw_filled_circle(sx, sy, render_radius * 2.2f);
            SDL_SetRenderDrawColor(renderer, b.color[0], b.color[1], b.color[2], 90);
            draw_filled_circle(sx, sy, render_radius * 1.5f);
        } else if (b.parent == "10" && b.radius > 5e6 && current_poi_index == -1) {
            SDL_SetRenderDrawColor(renderer, b.color[0], b.color[1], b.color[2], 50);
            draw_filled_circle(sx, sy, render_radius * 1.5f);
        } else if ((b.id == "399" || b.id == "299") && current_poi_index != -1) {
            SDL_SetRenderDrawColor(renderer, b.color[0], b.color[1], b.color[2], 30);
            draw_filled_circle(sx, sy, render_radius * 1.15f);
            SDL_SetRenderDrawColor(renderer, b.color[0], b.color[1], b.color[2], 65);
            draw_filled_circle(sx, sy, render_radius * 1.05f);
        }

        // Draw Planet Body (textured sphere or solid fallback)
        draw_textured_sphere(sx, sy, render_radius, b, massive_bodies);

        // Saturn's Rings (only drawn in space overview camera)
        if (b.id == "699" && current_poi_index == -1) {
            SDL_SetRenderDrawColor(renderer, 190, 180, 160, 120);
            float rx1, ry1, rz1;
            float rx2, ry2, rz2;
            double ring_radius = b.radius * 2.3;
            double cos_y = std::cos(camera.yaw);
            double sin_y = std::sin(camera.yaw);
            
            double rx_left = b.pos[0] - ring_radius * sin_y;
            double ry_left = b.pos[1] - ring_radius * cos_y;
            double rz_left = b.pos[2];
            double rx_right = b.pos[0] + ring_radius * sin_y;
            double ry_right = b.pos[1] + ring_radius * cos_y;
            double rz_right = b.pos[2];

            project(rx_left, ry_left, rz_left, rx1, ry1, rz1, massive_bodies, minor_bodies);
            project(rx_right, ry_right, rz_right, rx2, ry2, rz2, massive_bodies, minor_bodies);

            SDL_RenderLine(renderer, rx1, ry1, rx2, ry2);
        }

        // Label name
        bool is_major = (b.parent == "" || b.parent == "10" || b.id == "301" || camera.distance < 1.0e10);
        if (is_major && show_ui) {
            bool draw_label = true;
            // If it's a moon (has a parent planet), hide its label if it's too close on-screen to its parent
            if (b.parent != "" && b.parent != "10") {
                const Body* parent_body = nullptr;
                for (const auto& pb : massive_bodies) {
                    if (pb.id == b.parent) {
                        parent_body = &pb;
                        break;
                    }
                }
                if (parent_body) {
                    float psx, psy, psz;
                    project(parent_body->pos[0], parent_body->pos[1], parent_body->pos[2], psx, psy, psz, massive_bodies, minor_bodies);
                    double screen_dist = std::sqrt(std::pow(sx - psx, 2) + std::pow(sy - psy, 2));
                    if (screen_dist < 22.0) { // If closer than 22 pixels, hide moon label to prevent overlap
                        draw_label = false;
                    }
                }
            }

            if (draw_label) {
                SDL_SetRenderDrawColor(renderer, 200, 200, 230, 200);
                draw_string(b.name, sx + render_radius + 5.0f, sy - 4.0f, 1.0f);
            }
        }
    }

    // 5.5 Draw Selected Object Reticle and details card
    if (!selected_object_name.empty()) {
        float sel_sx = -1000.0f;
        float sel_sy = -1000.0f;
        std::string sel_info = "";
        
        // A. Check Massive Bodies
        for (const auto& b : massive_bodies) {
            if (b.name == selected_object_name) {
                float sz;
                project(b.pos[0], b.pos[1], b.pos[2], sel_sx, sel_sy, sz, massive_bodies, minor_bodies);
                sel_info = (b.parent == "" || b.parent == "10") ? "Planet" : "Moon";
                if (b.id == "10") sel_info = "Star (Sun)";
                
                double dx = b.pos[0] - massive_bodies[0].pos[0];
                double dy = b.pos[1] - massive_bodies[0].pos[1];
                double dz = b.pos[2] - massive_bodies[0].pos[2];
                double dist_au = std::sqrt(dx*dx + dy*dy + dz*dz) / 1.496e11;
                char dist_str[64];
                std::snprintf(dist_str, sizeof(dist_str), "Dist: %.2f AU", dist_au);
                sel_info += " | " + std::string(dist_str);
                break;
            }
        }
        
        // B. Check Minor Bodies
        if (sel_info.empty()) {
            for (const auto& b : minor_bodies) {
                if (b.name == selected_object_name) {
                    float sz;
                    project(b.pos[0], b.pos[1], b.pos[2], sel_sx, sel_sy, sz, massive_bodies, minor_bodies);
                    sel_info = b.is_comet ? "Comet" : "Asteroid";
                    
                    double dx = b.pos[0] - massive_bodies[0].pos[0];
                    double dy = b.pos[1] - massive_bodies[0].pos[1];
                    double dz = b.pos[2] - massive_bodies[0].pos[2];
                    double dist_au = std::sqrt(dx*dx + dy*dy + dz*dz) / 1.496e11;
                    char dist_str[64];
                    std::snprintf(dist_str, sizeof(dist_str), "Dist: %.2f AU", dist_au);
                    sel_info += " | " + std::string(dist_str);
                    break;
                }
            }
        }
        
        // C. Check Stars
        if (sel_info.empty()) {
            for (const auto& star : stars) {
                if (star.name == selected_object_name) {
                    project_star(star.ra, star.dec, sel_sx, sel_sy, massive_bodies);
                    char mag_str[64];
                    std::snprintf(mag_str, sizeof(mag_str), "Mag: %.2f", star.mag);
                    sel_info = "Star | " + std::string(mag_str);
                    break;
                }
            }
        }
        
        if (!sel_info.empty() && sel_sx >= 0 && sel_sx <= window_width && sel_sy >= 0 && sel_sy <= window_height) {
            SDL_SetRenderDrawColor(renderer, 0, 255, 120, 255); // Neon green
            float r_box = 8.0f;
            SDL_RenderLine(renderer, sel_sx - r_box, sel_sy - r_box, sel_sx - r_box + 4, sel_sy - r_box);
            SDL_RenderLine(renderer, sel_sx - r_box, sel_sy - r_box, sel_sx - r_box, sel_sy - r_box + 4);
            
            SDL_RenderLine(renderer, sel_sx + r_box, sel_sy - r_box, sel_sx + r_box - 4, sel_sy - r_box);
            SDL_RenderLine(renderer, sel_sx + r_box, sel_sy - r_box, sel_sx + r_box, sel_sy - r_box + 4);
            
            SDL_RenderLine(renderer, sel_sx - r_box, sel_sy + r_box, sel_sx - r_box + 4, sel_sy + r_box);
            SDL_RenderLine(renderer, sel_sx - r_box, sel_sy + r_box, sel_sx - r_box, sel_sy + r_box - 4);
            
            SDL_RenderLine(renderer, sel_sx + r_box, sel_sy + r_box, sel_sx + r_box - 4, sel_sy + r_box);
            SDL_RenderLine(renderer, sel_sx + r_box, sel_sy + r_box, sel_sx + r_box, sel_sy + r_box - 4);
            
            if (show_ui) {
                SDL_SetRenderDrawColor(renderer, 0, 255, 120, 220);
                draw_string(selected_object_name, sel_sx + 12.0f, sel_sy - 10.0f, 1.0f);
                SDL_SetRenderDrawColor(renderer, 0, 200, 100, 160);
                draw_string(sel_info, sel_sx + 12.0f, sel_sy + 4.0f, 0.8f);
            }
        }
    }

    // 5.8 Draw Ground and Mountains in POI camera mode (on top of stars/planets/trails)
    if (current_poi_index != -1) {
        draw_ground_and_mountains(massive_bodies);
    }

    // 6. Draw HUD Dashboard Overlay
    if (show_ui) {
        draw_ui(massive_bodies, minor_bodies, epoch_date, sim_speed_factor, is_paused, current_time_offset, epoch_jd);
    }

    // 7. Present frame
    SDL_RenderPresent(renderer);
}
