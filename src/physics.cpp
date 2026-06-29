#include "physics.hpp"
#include <fstream>
#include <iostream>
#include <cmath>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// Gravitational constant parameter for Sun relative elements
static const double GM_SUN = 1.32712440018e20;

void calculate_accelerations(std::vector<Body>& bodies) {
    for (auto& b : bodies) {
        b.acc[0] = 0.0;
        b.acc[1] = 0.0;
        b.acc[2] = 0.0;
    }

    size_t n = bodies.size();
    for (size_t i = 0; i < n; ++i) {
        for (size_t j = i + 1; j < n; ++j) {
            double dx = bodies[j].pos[0] - bodies[i].pos[0];
            double dy = bodies[j].pos[1] - bodies[i].pos[1];
            double dz = bodies[j].pos[2] - bodies[i].pos[2];

            double dist_sq = dx * dx + dy * dy + dz * dz;
            double dist = std::sqrt(dist_sq);
            if (dist < 1.0e-5) continue; // Prevent singularity

            double inv_dist3 = 1.0 / (dist_sq * dist);
            
            bodies[i].acc[0] += bodies[j].gm * dx * inv_dist3;
            bodies[i].acc[1] += bodies[j].gm * dy * inv_dist3;
            bodies[i].acc[2] += bodies[j].gm * dz * inv_dist3;

            bodies[j].acc[0] -= bodies[i].gm * dx * inv_dist3;
            bodies[j].acc[1] -= bodies[i].gm * dy * inv_dist3;
            bodies[j].acc[2] -= bodies[i].gm * dz * inv_dist3;
        }
    }
}

void calculate_massless_accelerations(const std::vector<Body>& massive, std::vector<Body>& massless) {
    for (auto& b : massless) {
        b.acc[0] = 0.0;
        b.acc[1] = 0.0;
        b.acc[2] = 0.0;

        for (const auto& m : massive) {
            double dx = m.pos[0] - b.pos[0];
            double dy = m.pos[1] - b.pos[1];
            double dz = m.pos[2] - b.pos[2];

            double dist_sq = dx * dx + dy * dy + dz * dz;
            double dist = std::sqrt(dist_sq);
            if (dist < 1.0e-5) continue; // Prevent singularity

            double inv_dist3 = 1.0 / (dist_sq * dist);
            
            b.acc[0] += m.gm * dx * inv_dist3;
            b.acc[1] += m.gm * dy * inv_dist3;
            b.acc[2] += m.gm * dz * inv_dist3;
        }
    }
}

void step_physics(std::vector<Body>& bodies, double dt) {
    for (auto& b : bodies) {
        b.pos[0] += b.vel[0] * dt + 0.5 * b.acc[0] * dt * dt;
        b.pos[1] += b.vel[1] * dt + 0.5 * b.acc[1] * dt * dt;
        b.pos[2] += b.vel[2] * dt + 0.5 * b.acc[2] * dt * dt;

        b.vel[0] += 0.5 * b.acc[0] * dt;
        b.vel[1] += 0.5 * b.acc[1] * dt;
        b.vel[2] += 0.5 * b.acc[2] * dt;
    }

    calculate_accelerations(bodies);

    for (auto& b : bodies) {
        b.vel[0] += 0.5 * b.acc[0] * dt;
        b.vel[1] += 0.5 * b.acc[1] * dt;
        b.vel[2] += 0.5 * b.acc[2] * dt;
    }
}

void step_physics_massless(const std::vector<Body>& massive, std::vector<Body>& massless, double dt) {
    for (auto& b : massless) {
        b.pos[0] += b.vel[0] * dt + 0.5 * b.acc[0] * dt * dt;
        b.pos[1] += b.vel[1] * dt + 0.5 * b.acc[1] * dt * dt;
        b.pos[2] += b.vel[2] * dt + 0.5 * b.acc[2] * dt * dt;

        b.vel[0] += 0.5 * b.acc[0] * dt;
        b.vel[1] += 0.5 * b.acc[1] * dt;
        b.vel[2] += 0.5 * b.acc[2] * dt;
    }

    calculate_massless_accelerations(massive, massless);

    for (auto& b : massless) {
        b.vel[0] += 0.5 * b.acc[0] * dt;
        b.vel[1] += 0.5 * b.acc[1] * dt;
        b.vel[2] += 0.5 * b.acc[2] * dt;
    }
}

void initialize_rotational_properties(Body& b) {
    b.alpha0 = 0.0;
    b.delta0 = 90.0 * M_PI / 180.0;
    b.W0 = 0.0;
    b.rotation_period = 0.0;

    std::string name = b.name;
    for (auto& c : name) c = std::tolower(static_cast<unsigned char>(c));

    if (name == "sun") {
        b.alpha0 = 286.13 * M_PI / 180.0;
        b.delta0 = 63.87 * M_PI / 180.0;
        b.W0 = 84.17 * M_PI / 180.0;
        b.rotation_period = 25.38 * 86400.0;
    } else if (name == "mercury") {
        b.alpha0 = 281.01 * M_PI / 180.0;
        b.delta0 = 61.45 * M_PI / 180.0;
        b.W0 = 329.548 * M_PI / 180.0;
        b.rotation_period = 58.646 * 86400.0;
    } else if (name == "venus") {
        b.alpha0 = 272.76 * M_PI / 180.0;
        b.delta0 = 67.16 * M_PI / 180.0;
        b.W0 = 160.20 * M_PI / 180.0;
        b.rotation_period = -243.025 * 86400.0;
    } else if (name == "earth") {
        b.alpha0 = 0.0;
        b.delta0 = 90.0 * M_PI / 180.0;
        b.W0 = 190.1479 * M_PI / 180.0;
        b.rotation_period = 23.9344696 * 3600.0;
    } else if (name == "moon") {
        b.alpha0 = 269.99 * M_PI / 180.0;
        b.delta0 = 66.53 * M_PI / 180.0;
        b.W0 = 38.314 * M_PI / 180.0;
        b.rotation_period = 27.32166 * 86400.0;
    } else if (name == "mars") {
        b.alpha0 = 317.68 * M_PI / 180.0;
        b.delta0 = 52.88 * M_PI / 180.0;
        b.W0 = 176.63 * M_PI / 180.0;
        b.rotation_period = 24.622962 * 3600.0;
    } else if (name == "jupiter") {
        b.alpha0 = 268.05 * M_PI / 180.0;
        b.delta0 = 64.49 * M_PI / 180.0;
        b.W0 = 284.95 * M_PI / 180.0;
        b.rotation_period = 9.925 * 3600.0;
    } else if (name == "saturn") {
        b.alpha0 = 40.58 * M_PI / 180.0;
        b.delta0 = 83.54 * M_PI / 180.0;
        b.W0 = 38.90 * M_PI / 180.0;
        b.rotation_period = 10.656 * 3600.0;
    } else if (name == "uranus") {
        b.alpha0 = 257.31 * M_PI / 180.0;
        b.delta0 = -15.18 * M_PI / 180.0;
        b.W0 = 203.81 * M_PI / 180.0;
        b.rotation_period = -17.24 * 3600.0;
    } else if (name == "neptune") {
        b.alpha0 = 299.36 * M_PI / 180.0;
        b.delta0 = 42.95 * M_PI / 180.0;
        b.W0 = 44.90 * M_PI / 180.0;
        b.rotation_period = 16.11 * 3600.0;
    } else if (name == "pluto") {
        b.alpha0 = 132.99 * M_PI / 180.0;
        b.delta0 = -6.16 * M_PI / 180.0;
        b.W0 = 302.69 * M_PI / 180.0;
        b.rotation_period = -6.387 * 86400.0;
    } else if (b.parent == "599") { // Jupiter Moons
        if (name == "io") b.rotation_period = 1.769 * 86400.0;
        else if (name == "europa") b.rotation_period = 3.551 * 86400.0;
        else if (name == "ganymede") b.rotation_period = 7.154 * 86400.0;
        else if (name == "callisto") b.rotation_period = 16.689 * 86400.0;
        b.alpha0 = 268.05 * M_PI / 180.0;
        b.delta0 = 64.49 * M_PI / 180.0;
    } else if (b.parent == "699") { // Saturn Moons
        if (name == "mimas") b.rotation_period = 0.942 * 86400.0;
        else if (name == "enceladus") b.rotation_period = 1.370 * 86400.0;
        else if (name == "tethys") b.rotation_period = 1.888 * 86400.0;
        else if (name == "dione") b.rotation_period = 2.737 * 86400.0;
        else if (name == "rhea") b.rotation_period = 4.518 * 86400.0;
        else if (name == "titan") b.rotation_period = 15.945 * 86400.0;
        else if (name == "iapetus") b.rotation_period = 79.330 * 86400.0;
        b.alpha0 = 40.58 * M_PI / 180.0;
        b.delta0 = 83.54 * M_PI / 180.0;
    } else if (b.parent == "799") { // Uranus Moons
        if (name == "miranda") b.rotation_period = -1.413 * 86400.0;
        else if (name == "ariel") b.rotation_period = -2.520 * 86400.0;
        else if (name == "umbriel") b.rotation_period = -4.144 * 86400.0;
        else if (name == "titania") b.rotation_period = -8.706 * 86400.0;
        else if (name == "oberon") b.rotation_period = -13.463 * 86400.0;
        b.alpha0 = 257.31 * M_PI / 180.0;
        b.delta0 = -15.18 * M_PI / 180.0;
    } else if (b.parent == "899") { // Neptune Moons
        if (name == "triton") b.rotation_period = -5.877 * 86400.0;
        b.alpha0 = 299.36 * M_PI / 180.0;
        b.delta0 = 42.95 * M_PI / 180.0;
    } else if (b.parent == "999") { // Pluto Moons
        if (name == "charon") b.rotation_period = -6.387 * 86400.0;
        b.alpha0 = 132.99 * M_PI / 180.0;
        b.delta0 = -6.16 * M_PI / 180.0;
    }
}

bool load_initial_state(const std::string& filepath, std::vector<Body>& bodies, std::string& epoch_date) {
    std::vector<Body> minor_dummy;
    std::vector<Star> stars_dummy;
    double epoch_jd_dummy = 0.0;
    return load_extended_state(filepath, bodies, minor_dummy, stars_dummy, epoch_date, epoch_jd_dummy);
}

bool load_extended_state(const std::string& filepath, 
                         std::vector<Body>& massive_bodies, 
                         std::vector<Body>& minor_bodies, 
                         std::vector<Star>& stars, 
                         std::string& epoch_date,
                         double& epoch_jd) {
    std::ifstream file(filepath);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open JSON system state file: " << filepath << std::endl;
        return false;
    }

    json j;
    try {
        file >> j;
    } catch (const std::exception& e) {
        std::cerr << "JSON parsing error: " << e.what() << std::endl;
        return false;
    }

    if (j.contains("epoch_date")) {
        epoch_date = j["epoch_date"].get<std::string>();
    } else {
        epoch_date = "Unknown";
    }

    if (j.contains("epoch_jd")) {
        epoch_jd = j["epoch_jd"].get<double>();
    } else {
        epoch_jd = 2461219.5; // default
    }

    // 1. Load Massive major bodies
    massive_bodies.clear();
    if (!j.contains("bodies")) {
        std::cerr << "Error: JSON file does not contain a 'bodies' array." << std::endl;
        return false;
    }

    for (const auto& item : j["bodies"]) {
        Body b;
        b.id = item["id"].get<std::string>();
        b.name = item["name"].get<std::string>();
        b.gm = item["gm"].get<double>();
        b.radius = item["radius"].get<double>();
        b.parent = item["parent"].get<std::string>();

        auto color_list = item["color"].get<std::vector<unsigned char>>();
        if (color_list.size() >= 3) {
            b.color[0] = color_list[0];
            b.color[1] = color_list[1];
            b.color[2] = color_list[2];
        } else {
            b.color[0] = 255; b.color[1] = 255; b.color[2] = 255;
        }

        auto pos_list = item["pos"].get<std::vector<double>>();
        b.pos[0] = pos_list[0];
        b.pos[1] = pos_list[1];
        b.pos[2] = pos_list[2];

        auto vel_list = item["vel"].get<std::vector<double>>();
        b.vel[0] = vel_list[0];
        b.vel[1] = vel_list[1];
        b.vel[2] = vel_list[2];

        b.acc[0] = 0.0;
        b.acc[1] = 0.0;
        b.acc[2] = 0.0;

        b.last_trail_pos[0] = b.pos[0];
        b.last_trail_pos[1] = b.pos[1];
        b.last_trail_pos[2] = b.pos[2];

        b.is_comet = false;

        initialize_rotational_properties(b);

        massive_bodies.push_back(b);
    }

    // 2. Load massless minor bodies (asteroids and comets)
    minor_bodies.clear();
    if (j.contains("minor_bodies")) {
        for (const auto& item : j["minor_bodies"]) {
            Body b;
            b.id = ""; // no ID needed for minor bodies
            b.name = item["name"].get<std::string>();
            b.gm = 0.0; // massless particle
            b.radius = 2000.0; // 2 km visual radius
            b.parent = "10";   // orbiting the Sun
            
            auto color_list = item["color"].get<std::vector<unsigned char>>();
            if (color_list.size() >= 3) {
                b.color[0] = color_list[0];
                b.color[1] = color_list[1];
                b.color[2] = color_list[2];
            } else {
                b.color[0] = 150; b.color[1] = 150; b.color[2] = 160;
            }

            auto pos_list = item["pos"].get<std::vector<double>>();
            b.pos[0] = pos_list[0];
            b.pos[1] = pos_list[1];
            b.pos[2] = pos_list[2];

            auto vel_list = item["vel"].get<std::vector<double>>();
            b.vel[0] = vel_list[0];
            b.vel[1] = vel_list[1];
            b.vel[2] = vel_list[2];

            b.acc[0] = 0.0;
            b.acc[1] = 0.0;
            b.acc[2] = 0.0;

            b.last_trail_pos[0] = b.pos[0];
            b.last_trail_pos[1] = b.pos[1];
            b.last_trail_pos[2] = b.pos[2];

            b.is_comet = item.contains("is_comet") ? item["is_comet"].get<bool>() : false;

            minor_bodies.push_back(b);
        }
    }

    // 3. Load fixed background stars
    stars.clear();
    if (j.contains("stars")) {
        for (const auto& item : j["stars"]) {
            Star s;
            s.name = item["name"].get<std::string>();
            s.ra = item["ra"].get<double>();
            s.dec = item["dec"].get<double>();
            s.mag = item["mag"].get<double>();
            stars.push_back(s);
        }
    }

    // Initialize accelerations for loaded state
    calculate_accelerations(massive_bodies);
    calculate_massless_accelerations(massive_bodies, minor_bodies);

    return true;
}

void update_trails(std::vector<Body>& bodies, size_t max_points) {
    for (auto& b : bodies) {
        // Only keep trails for comets or major bodies (do not trail standard asteroids!)
        bool needs_trail = (!b.parent.empty() || b.id == "10" || b.is_comet);
        if (!needs_trail) continue;

        // Find parent position
        double px = 0.0, py = 0.0, pz = 0.0;
        bool has_parent = false;
        if (!b.parent.empty()) {
            for (const auto& p : bodies) {
                if (p.id == b.parent) {
                    px = p.pos[0];
                    py = p.pos[1];
                    pz = p.pos[2];
                    has_parent = true;
                    break;
                }
            }
        }

        double threshold = 1.5e8; // Default: ~150,000 km (for Sun overview traces)
        if (has_parent) {
            double dx = b.pos[0] - px;
            double dy = b.pos[1] - py;
            double dz = b.pos[2] - pz;
            double R = std::sqrt(dx * dx + dy * dy + dz * dz);
            
            // Adjust threshold based on distance from parent
            threshold = R * 0.003; // Approximately 0.17 degrees of orbital arc
            if (threshold < 1e5) threshold = 1e5; // Minimum 100 km for very tight orbits
        }

        double mx = b.pos[0] - b.last_trail_pos[0];
        double my = b.pos[1] - b.last_trail_pos[1];
        double mz = b.pos[2] - b.last_trail_pos[2];
        double dist_moved = std::sqrt(mx * mx + my * my + mz * mz);

        if (dist_moved >= threshold || b.trail.empty()) {
            b.trail.push_back({ {b.pos[0], b.pos[1], b.pos[2]} });
            b.last_trail_pos[0] = b.pos[0];
            b.last_trail_pos[1] = b.pos[1];
            b.last_trail_pos[2] = b.pos[2];

            if (b.trail.size() > max_points) {
                b.trail.erase(b.trail.begin());
            }
        }
    }
}

void reset_trails(std::vector<Body>& bodies) {
    for (auto& b : bodies) {
        b.trail.clear();
        b.last_trail_pos[0] = b.pos[0];
        b.last_trail_pos[1] = b.pos[1];
        b.last_trail_pos[2] = b.pos[2];
    }
}

double get_earth_drift(const std::vector<Body>& massive_bodies, double target_jd) {
    // Find Earth and Sun
    const Body* earth = nullptr;
    const Body* sun = nullptr;
    for (const auto& b : massive_bodies) {
        if (b.name == "Earth" || b.id == "399") earth = &b;
        if (b.name == "Sun" || b.id == "10") sun = &b;
    }
    if (!earth || !sun) return 0.0;

    // Keplerian orbital elements of Earth at J2000 (epoch JD 2451545.0)
    // Reference: JPL Keplerian Orbital Elements
    double a = 1.00000261 * 149597870700.0; // meters
    double e = 0.01671123;
    double i = 0.0; // ecliptic plane reference
    double om = 0.0;
    double w = 102.93768193 * (M_PI / 180.0);
    double ma = (100.46457166 - 102.93768193) * (M_PI / 180.0); // Mean anomaly at J2000

    double n = std::sqrt(GM_SUN / (a * a * a)); // Mean motion (rad/sec)
    
    // Time since J2000 (seconds)
    double delta_t = (target_jd - 2451545.0) * 86400.0;
    double M_target = std::fmod(ma + n * delta_t, 2.0 * M_PI);
    if (M_target < 0.0) M_target += 2.0 * M_PI;

    // Solve Kepler's equation M = E - e sin E
    double E = M_target;
    for (int step = 0; step < 10; ++step) {
        double delta = (E - e * std::sin(E) - M_target) / (1.0 - e * std::cos(E));
        E -= delta;
        if (std::abs(delta) < 1.0e-12) break;
    }

    // Coordinates in orbital plane
    double x_orb = a * (std::cos(E) - e);
    double y_orb = a * std::sqrt(1.0 - e * e) * std::sin(E);

    // Rotate to ecliptic plane
    double cos_w = std::cos(w);
    double sin_w = std::sin(w);
    double x_an = x_orb * cos_w - y_orb * sin_w;
    double y_an = x_orb * sin_w + y_orb * cos_w;
    double z_an = 0.0;

    // Position of Earth relative to Sun in simulation
    double x_sim = earth->pos[0] - sun->pos[0];
    double y_sim = earth->pos[1] - sun->pos[1];
    double z_sim = earth->pos[2] - sun->pos[2];

    double dx = x_sim - x_an;
    double dy = y_sim - y_an;
    double dz = z_sim - z_an;

    return std::sqrt(dx*dx + dy*dy + dz*dz);
}
