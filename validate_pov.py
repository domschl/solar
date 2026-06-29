import math
from astroquery.jplhorizons import Horizons
from astropy.time import Time

# Munich POI details
LAT = 48.1351 * math.pi / 180.0
LON = 11.5820 * math.pi / 180.0
ELEV = 0.519 # km
RADIUS = 6371.0 # km

# J2000 orientation constants for Earth
ALPHA0 = 0.0
DELTA0 = 90.0 * math.pi / 180.0
W0 = 190.1479 * math.pi / 180.0
ROTATION_PERIOD = 23.9344696 * 3600.0 # seconds
AU_TO_M = 149597870700.0 # meters

def body_fixed_to_j2000(bx, by, bz, alpha0, delta0, W):
    cos3 = math.cos(W)
    sin3 = math.sin(W)
    rx2 = bx * cos3 - by * sin3
    ry2 = bx * sin3 + by * cos3
    rz2 = bz

    angle2 = math.pi/2 - delta0
    cos2 = math.cos(angle2)
    sin2 = math.sin(angle2)
    rx1 = rx2
    ry1 = ry2 * cos2 - rz2 * sin2
    rz1 = ry2 * sin2 + rz2 * cos2

    angle1 = alpha0 + math.pi/2
    cos1 = math.cos(angle1)
    sin1 = math.sin(angle1)
    vx = rx1 * cos1 - ry1 * sin1
    vy = rx1 * sin1 + ry1 * cos1
    vz = rz1
    return vx, vy, vz

def run_validation():
    # Test cases: (Time UTC, Target Name, Target ID)
    test_cases = [
        ("2026-06-28 08:00", "Sun", "10"),
        ("2026-06-28 08:00", "Moon", "301"),
        ("2026-06-28 08:00", "Mars", "499"),
        
        ("2026-06-28 20:00", "Sun", "10"),
        ("2026-06-28 20:00", "Moon", "301"),
        ("2026-06-28 20:00", "Mars", "499"),

        ("2026-06-29 10:00", "Sun", "10"),
        ("2026-06-29 10:00", "Moon", "301"),
        ("2026-06-29 10:00", "Mars", "499")
    ]

    print("=" * 80)
    print("CELESTIAL COORDINATE TRANSFORM VALIDATION REPORT (Munich, Germany)")
    print("Comparing local simulation calculations against official JPL Horizons ephemerides")
    print("=" * 80)
    print(f"{'Time (UTC)':<18} | {'Body':<6} | {'Sim Alt/Az':<18} | {'Horizons Alt/Az':<18} | {'Error (deg)':<12}")
    print("-" * 80)

    for time_str, name, target_id in test_cases:
        t = Time(time_str.replace(" ", "T") + ":00")
        jd = t.jd
        current_t_j2000 = (jd - 2451545.0) * 86400.0

        # Query vector relative to Earth Center (500@399)
        obj_vec = Horizons(id=target_id, location='500@399', epochs=jd)
        vec_tbl = obj_vec.vectors(refplane="earth")
        x_m = vec_tbl['x'][0] * AU_TO_M
        y_m = vec_tbl['y'][0] * AU_TO_M
        z_m = vec_tbl['z'][0] * AU_TO_M

        # Query topocentric observer coordinates (Alt/Az) from Munich
        obj_obs = Horizons(id=target_id, location={'lon': 11.5820, 'lat': 48.1351, 'elevation': 0.519}, epochs=jd)
        obs_tbl = obj_obs.ephemerides()
        true_az = obs_tbl['AZ'][0]
        true_alt = obs_tbl['EL'][0]

        # Compute Altitude and Azimuth using simulation formulas
        W = W0 + (2.0 * math.pi / ROTATION_PERIOD) * current_t_j2000
        W = math.fmod(W, 2.0 * math.pi)
        if W < 0: W += 2.0 * math.pi

        cos_lat = math.cos(LAT)
        sin_lat = math.sin(LAT)
        cos_lon = math.cos(LON)
        sin_lon = math.sin(LON)

        bx_obs = RADIUS * 1000.0 * cos_lat * cos_lon
        by_obs = RADIUS * 1000.0 * cos_lat * sin_lon
        bz_obs = RADIUS * 1000.0 * sin_lat

        jx_obs, jy_obs, jz_obs = body_fixed_to_j2000(bx_obs, by_obs, bz_obs, ALPHA0, DELTA0, W)

        dx = x_m - jx_obs
        dy = y_m - jy_obs
        dz = z_m - jz_obs
        dist = math.sqrt(dx*dx + dy*dy + dz*dz)

        jx_Z, jy_Z, jz_Z = body_fixed_to_j2000(cos_lat * cos_lon, cos_lat * sin_lon, sin_lat, ALPHA0, DELTA0, W)
        jx_E, jy_E, jz_E = body_fixed_to_j2000(-sin_lon, cos_lon, 0.0, ALPHA0, DELTA0, W)
        jx_N, jy_N, jz_N = body_fixed_to_j2000(-sin_lat * cos_lon, -sin_lat * sin_lon, cos_lat, ALPHA0, DELTA0, W)

        vE = dx * jx_E + dy * jy_E + dz * jz_E
        vN = dx * jx_N + dy * jy_N + dz * jz_N
        vZ = dx * jx_Z + dy * jy_Z + dz * jz_Z

        sim_alt = math.asin(vZ / dist) * 180.0 / math.pi
        sim_az = math.atan2(vE, vN) * 180.0 / math.pi
        sim_az = math.fmod(sim_az, 360.0)
        if sim_az < 0.0: sim_az += 360.0

        # Calculate error
        def to_cart(alt_deg, az_deg):
            r_alt = alt_deg * math.pi / 180.0
            r_az = az_deg * math.pi / 180.0
            return (
                math.cos(r_alt) * math.sin(r_az),
                math.cos(r_alt) * math.cos(r_az),
                math.sin(r_alt)
            )
        
        v1 = to_cart(sim_alt, sim_az)
        v2 = to_cart(true_alt, true_az)
        dot = max(-1.0, min(1.0, sum(a*b for a, b in zip(v1, v2))))
        err_deg = math.acos(dot) * 180.0 / math.pi

        sim_str = f"{sim_alt:+.2f}° / {sim_az:05.1f}°"
        true_str = f"{true_alt:+.2f}° / {true_az:05.1f}°"
        print(f"{time_str:<18} | {name:<6} | {sim_str:<18} | {true_str:<18} | {err_deg:.4f}°")
    print("=" * 80)

if __name__ == "__main__":
    run_validation()
