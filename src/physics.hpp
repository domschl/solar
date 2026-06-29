#pragma once

#include <string>
#include <vector>

struct Body {
    std::string id;
    std::string name;
    double gm;              // Gravitational parameter G * M (m^3/s^2, 0 for massless bodies)
    double radius;          // Physical radius (m)
    std::string parent;     // Parent body ID (empty for central bodies like the Sun)
    unsigned char color[3]; // RGB color (0-255)
    double pos[3];          // Position vector [x, y, z] relative to Solar System Barycenter (meters)
    double vel[3];          // Velocity vector [vx, vy, vz] (meters/second)
    double acc[3];          // Current acceleration vector [ax, ay, az] (meters/second^2)
    bool is_comet = false;  // Flag to identify comets (massless but drawn with trails)
    
    // Rotational parameters (IAU J2000 model)
    double alpha0 = 0.0;           // Right Ascension of north pole (radians)
    double delta0 = 1.57079632679; // Declination of north pole (radians, default J2000 North)
    double W0 = 0.0;               // Prime meridian angle at J2000 (radians)
    double rotation_period = 0.0;  // Sidereal rotation period (seconds, 0 for locked/non-rotating)

    // Trail history for rendering orbital paths
    struct TrailPoint {
        double pos[3];
    };
    std::vector<TrailPoint> trail;
    
    // Track the last position when a trail point was added to regulate density
    double last_trail_pos[3];
};

struct Star {
    std::string name;
    double ra;   // Right Ascension (radians)
    double dec;  // Declination (radians)
    double mag;  // Visual magnitude (lower is brighter, e.g., Sirius is -1.46)
};

// Physics engine functions
void calculate_accelerations(std::vector<Body>& bodies);
void calculate_massless_accelerations(const std::vector<Body>& massive, std::vector<Body>& massless);
void step_physics(std::vector<Body>& bodies, double dt);
void step_physics_massless(const std::vector<Body>& massive, std::vector<Body>& massless, double dt);

bool load_extended_state(const std::string& filepath, 
                         std::vector<Body>& massive_bodies, 
                         std::vector<Body>& minor_bodies, 
                         std::vector<Star>& stars, 
                         std::string& epoch_date,
                         double& epoch_jd);

void update_trails(std::vector<Body>& bodies, size_t max_points = 1000);
void reset_trails(std::vector<Body>& bodies);

double get_earth_drift(const std::vector<Body>& massive_bodies, double target_jd);
