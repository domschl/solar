#include "renderer.hpp"
#include <iostream>
#include <cmath>
#include <sstream>
#include <iomanip>
#include <algorithm>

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
}

SimulationRenderer::~SimulationRenderer() {
    if (renderer) SDL_DestroyRenderer(renderer);
    if (window) SDL_DestroyWindow(window);
    SDL_Quit();
}

bool SimulationRenderer::init() {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::cerr << "SDL_Init Error: " << SDL_GetError() << std::endl;
        return false;
    }

    window = SDL_CreateWindow("Newtonian Solar System Simulation (N-Body Phase 2)", 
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

void SimulationRenderer::handle_event(const SDL_Event& event, std::vector<Body>& massive_bodies, std::vector<Body>& minor_bodies, double& sim_speed_factor, bool& is_paused) {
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
            case SDLK_LEFTBRACKET:
                sim_speed_factor /= 1.5;
                if (sim_speed_factor < 0.1) sim_speed_factor = 0.1;
                break;
            case SDLK_RIGHTBRACKET:
                sim_speed_factor *= 1.5;
                if (sim_speed_factor > 3.15e7) sim_speed_factor = 3.15e7;
                break;
            default:
                break;
        }
    }
    else if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
        if (event.button.button == SDL_BUTTON_LEFT) {
            mouse_left_pressed = true;
            mouse_last_x = event.button.x;
            mouse_last_y = event.button.y;
        } else if (event.button.button == SDL_BUTTON_RIGHT) {
            mouse_right_pressed = true;
            mouse_last_x = event.button.x;
            mouse_last_y = event.button.y;
        }
    }
    else if (event.type == SDL_EVENT_MOUSE_BUTTON_UP) {
        if (event.button.button == SDL_BUTTON_LEFT) {
            mouse_left_pressed = false;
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

void SimulationRenderer::project(double x, double y, double z, float& sx, float& sy, float& sz, const std::vector<Body>& massive_bodies, const std::vector<Body>& minor_bodies) const {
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

void SimulationRenderer::project_star(double ra, double dec, float& sx, float& sy) const {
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

    // Project using virtual constant scale factor to cancel camera distance
    double screen_scale = std::min(window_width, window_height) * 0.45;
    
    sx = (float)(window_width / 2.0 + cx * screen_scale);
    sy = (float)(window_height / 2.0 - cy * screen_scale);
}

void SimulationRenderer::draw_filled_circle(float cx, float cy, float radius) {
    if (radius < 1.0f) radius = 1.0f;
    int r = (int)std::round(radius);
    for (int dy = -r; dy <= r; ++dy) {
        int dx = (int)std::sqrt(r * r - dy * dy);
        SDL_RenderLine(renderer, cx - dx, cy + dy, cx + dx, cy + dy);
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

void SimulationRenderer::draw_ui(const std::vector<Body>& massive_bodies, const std::vector<Body>& minor_bodies, const std::string& epoch_date, double sim_speed_factor, bool is_paused, double current_time_offset) {
    // 1. Draw dashboard container (Glassmorphic dark panel at top-left)
    SDL_SetRenderDrawColor(renderer, 15, 15, 25, 200);
    SDL_FRect panel_rect = { 15.0f, 15.0f, 360.0f, 270.0f };
    SDL_RenderFillRect(renderer, &panel_rect);
    SDL_SetRenderDrawColor(renderer, 60, 80, 120, 255);
    SDL_RenderRect(renderer, &panel_rect);

    SDL_SetRenderDrawColor(renderer, 0, 180, 255, 255);
    draw_string("SOLAR SYSTEM SIMULATOR", 25.0f, 25.0f, 2.0f);
    
    SDL_SetRenderDrawColor(renderer, 220, 220, 255, 255);
    std::stringstream ss;
    ss << "Epoch Date: " << epoch_date << "\n";
    
    double elapsed_days = current_time_offset / 86400.0;
    if (elapsed_days > 365.25) {
        ss << "Elapsed:    " << std::fixed << std::setprecision(2) << (elapsed_days / 365.25) << " years\n";
    } else {
        ss << "Elapsed:    " << std::fixed << std::setprecision(1) << elapsed_days << " days\n";
    }

    double warp_days_sec = sim_speed_factor / 86400.0;
    ss << "Time Warp:  ";
    if (warp_days_sec < 0.1) {
        ss << std::fixed << std::setprecision(3) << warp_days_sec << " d/s (dt=" << sim_speed_factor/3600.0 << " hrs)\n";
    } else if (warp_days_sec > 30.0) {
        ss << std::fixed << std::setprecision(1) << (warp_days_sec / 365.25) << " yrs/s\n";
    } else {
        ss << std::fixed << std::setprecision(1) << warp_days_sec << " days/s\n";
    }
    
    ss << "Status:     " << (is_paused ? "[PAUSED]" : "[RUNNING]") << "\n";
    
    // Focused Object Info
    ss << "Focus:      " << get_focused_name(massive_bodies, minor_bodies) << "\n";
    
    // Objects counter
    int massive_count = (int)massive_bodies.size();
    int minor_count = (int)minor_bodies.size();
    ss << "Objects:    " << massive_count << " massive | " << minor_count << " minor\n";
    
    // Toggles state info
    ss << "View:       Stars:" << (show_stars ? "ON" : "OFF") 
       << " | Ast:" << (show_asteroids ? "ON" : "OFF") 
       << " | Trl:" << (show_trails ? "ON" : "OFF") << "\n";
    
    // Earth analytical drift calibration
    double current_jd = 2461219.5 + current_time_offset / 86400.0;
    double drift = get_earth_drift(massive_bodies, current_jd);
    ss << "Earth drift: " << std::fixed << std::setprecision(3) << (drift / 1000.0) << " km";
    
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
            SDL_FRect det_rect = { 15.0f, window_height - 235.0f, 360.0f, 220.0f };
            SDL_RenderFillRect(renderer, &det_rect);
            SDL_SetRenderDrawColor(renderer, fb->color[0], fb->color[1], fb->color[2], 255);
            SDL_RenderRect(renderer, &det_rect);

            SDL_SetRenderDrawColor(renderer, fb->color[0], fb->color[1], fb->color[2], 255);
            draw_string(fb->name, 25.0f, window_height - 225.0f, 2.0f);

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
            draw_string(ss_det.str(), 25.0f, window_height - 195.0f, 1.0f);
        }
    }

    // 3. Draw Legend / Quick Shortcuts at top-right
    SDL_SetRenderDrawColor(renderer, 15, 15, 25, 200);
    SDL_FRect help_rect = { window_width - 295.0f, 15.0f, 280.0f, 250.0f };
    SDL_RenderFillRect(renderer, &help_rect);
    SDL_SetRenderDrawColor(renderer, 60, 80, 120, 255);
    SDL_RenderRect(renderer, &help_rect);

    SDL_SetRenderDrawColor(renderer, 0, 180, 255, 255);
    draw_string("KEYBOARD COMMANDS", window_width - 285.0f, 25.0f, 1.0f);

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
        "[H]       Toggle HUD overlay";
    draw_string(help_text, window_width - 285.0f, 47.0f, 1.0f);

    // 4. Draw list of major bodies at the right (sidebar)
    SDL_SetRenderDrawColor(renderer, 15, 15, 25, 200);
    SDL_FRect list_rect = { window_width - 225.0f, 280.0f, 210.0f, window_height - 295.0f };
    SDL_RenderFillRect(renderer, &list_rect);
    SDL_SetRenderDrawColor(renderer, 60, 80, 120, 255);
    SDL_RenderRect(renderer, &list_rect);

    SDL_SetRenderDrawColor(renderer, 0, 180, 255, 255);
    draw_string("CELESTIAL BODIES", window_width - 215.0f, 290.0f, 1.0f);

    float item_y = 315.0f;
    for (size_t i = 0; i < massive_bodies.size(); ++i) {
        const auto& b = massive_bodies[i];
        bool is_major = (b.parent == "" || b.parent == "10" || b.id == "301" || b.id == "606" || b.id == "503");
        if (!is_major) continue;

        if (item_y > window_height - 35.0f) break;

        if ((int)i == camera.focused_index) {
            SDL_SetRenderDrawColor(renderer, 40, 60, 100, 255);
            SDL_FRect high_rect = { window_width - 220.0f, item_y - 2.0f, 200.0f, 14.0f };
            SDL_RenderFillRect(renderer, &high_rect);
            SDL_SetRenderDrawColor(renderer, 0, 200, 255, 255);
        } else {
            SDL_SetRenderDrawColor(renderer, b.color[0], b.color[1], b.color[2], 255);
        }

        std::string name_str = b.name;
        if (b.parent != "" && b.parent != "10") {
            name_str = " -> " + name_str;
        }
        draw_string(name_str, window_width - 210.0f, item_y, 1.0f);
        item_y += 15.0f;
    }

    // Draw comets in the list too!
    int comet_idx_base = (int)massive_bodies.size();
    int current_comet_num = 0;
    for (const auto& b : minor_bodies) {
        if (b.is_comet) {
            if (item_y > window_height - 35.0f) break;
            
            int this_focused_idx = comet_idx_base + current_comet_num;
            if (this_focused_idx == camera.focused_index) {
                SDL_SetRenderDrawColor(renderer, 40, 60, 100, 255);
                SDL_FRect high_rect = { window_width - 220.0f, item_y - 2.0f, 200.0f, 14.0f };
                SDL_RenderFillRect(renderer, &high_rect);
                SDL_SetRenderDrawColor(renderer, 0, 200, 255, 255);
            } else {
                SDL_SetRenderDrawColor(renderer, b.color[0], b.color[1], b.color[2], 255);
            }

            draw_string(" * " + b.name, window_width - 210.0f, item_y, 1.0f);
            item_y += 15.0f;
            current_comet_num++;
        }
    }
}

void SimulationRenderer::render(const std::vector<Body>& massive_bodies, const std::vector<Body>& minor_bodies, const std::vector<Star>& stars, const std::string& epoch_date, double sim_speed_factor, bool is_paused, double current_time_offset) {
    // 1. Clear Screen to Deep Space Navy Black
    SDL_SetRenderDrawColor(renderer, 4, 4, 10, 255);
    SDL_RenderClear(renderer);

    double scale = (std::min(window_width, window_height) * 0.45) / camera.distance;

    // 2. Draw Fixed Background Stars
    if (show_stars) {
        for (const auto& star : stars) {
            float sx, sy;
            project_star(star.ra, star.dec, sx, sy);
            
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
        double log_radius = 2.0;
        if (logarithmic_size) {
            double log_val = std::log10(b.radius);
            log_radius = std::max(2.0, (log_val - 3.5) * 2.5);
        }
        float render_radius = (float)(logarithmic_size ? std::max(physical_radius, log_radius) : physical_radius);
        if (render_radius < 1.5f) render_radius = 1.5f;

        // Atmosphere glow
        if (b.id == "10") {
            SDL_SetRenderDrawColor(renderer, b.color[0], b.color[1], b.color[2], 40);
            draw_filled_circle(sx, sy, render_radius * 2.2f);
            SDL_SetRenderDrawColor(renderer, b.color[0], b.color[1], b.color[2], 90);
            draw_filled_circle(sx, sy, render_radius * 1.5f);
        } else if (b.parent == "10" && b.radius > 5e6) {
            SDL_SetRenderDrawColor(renderer, b.color[0], b.color[1], b.color[2], 50);
            draw_filled_circle(sx, sy, render_radius * 1.5f);
        }

        // Planet body
        SDL_SetRenderDrawColor(renderer, b.color[0], b.color[1], b.color[2], 255);
        draw_filled_circle(sx, sy, render_radius);

        // Saturn's Rings
        if (b.id == "699") {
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
            SDL_SetRenderDrawColor(renderer, 200, 200, 230, 200);
            draw_string(b.name, sx + render_radius + 5.0f, sy - 4.0f, 1.0f);
        }
    }

    // 6. Draw HUD Dashboard Overlay
    if (show_ui) {
        draw_ui(massive_bodies, minor_bodies, epoch_date, sim_speed_factor, is_paused, current_time_offset);
    }

    // 7. Present frame
    SDL_RenderPresent(renderer);
}
