#!/usr/bin/env python3
import json
import os
import random
import argparse
import sys
import math
import ssl
import urllib.request
import urllib.parse
from astropy.time import Time
from astroquery.jplhorizons import Horizons
from astroquery.vizier import Vizier

# Constants
AU_TO_M = 149597870700.0
DAY_TO_S = 86400.0
AU_DAY_TO_M_S = AU_TO_M / DAY_TO_S
GM_SUN = 1.32712440018e20  # m^3/s^2

# Reference data for major solar system bodies (GM in m^3/s^2, Radius in meters, Parent ID, and RGB Color)
MAJOR_BODIES_METADATA = {
    # Star
    "10":  {"name": "Sun",      "gm": 1.32712440018e20, "radius": 6.9634e8,  "parent": "",    "color": [255, 215, 0]},
    
    # Planets
    "199": {"name": "Mercury",  "gm": 2.2032e13,        "radius": 2.4397e6,  "parent": "10",  "color": [169, 169, 169]},
    "299": {"name": "Venus",    "gm": 3.24859e14,       "radius": 6.0518e6,  "parent": "10",  "color": [224, 184, 120]},
    "399": {"name": "Earth",    "gm": 3.986004418e14,   "radius": 6.371e6,   "parent": "10",  "color": [80, 150, 255]},
    "499": {"name": "Mars",     "gm": 4.282837e13,      "radius": 3.3895e6,  "parent": "10",  "color": [220, 100, 80]},
    "599": {"name": "Jupiter",  "gm": 1.26686534e17,    "radius": 6.9911e7,  "parent": "10",  "color": [210, 180, 140]},
    "699": {"name": "Saturn",   "gm": 3.7931187e16,     "radius": 5.8232e7,  "parent": "10",  "color": [240, 220, 180]},
    "799": {"name": "Uranus",   "gm": 5.793939e15,      "radius": 2.5362e7,  "parent": "10",  "color": [173, 216, 230]},
    "899": {"name": "Neptune",  "gm": 6.836529e15,      "radius": 2.4622e7,  "parent": "10",  "color": [100, 149, 237]},
    "999": {"name": "Pluto",    "gm": 8.696e11,         "radius": 1.1883e6,  "parent": "10",  "color": [210, 180, 160]},
    
    # Earth Moon
    "301": {"name": "Moon",     "gm": 4.902801e12,      "radius": 1.7374e6,  "parent": "399", "color": [200, 200, 200]},
    
    # Mars Moons
    "401": {"name": "Phobos",   "gm": 7.087e5,          "radius": 1.126e4,   "parent": "499", "color": [170, 150, 140]},
    "402": {"name": "Deimos",   "gm": 9.616e4,          "radius": 6.2e3,     "parent": "499", "color": [160, 140, 130]},
    
    # Jupiter Galilean Moons
    "501": {"name": "Io",       "gm": 5.959916e12,      "radius": 1.8216e6,  "parent": "599", "color": [240, 230, 140]},
    "502": {"name": "Europa",   "gm": 3.202739e12,      "radius": 1.5608e6,  "parent": "599", "color": [220, 220, 200]},
    "503": {"name": "Ganymede", "gm": 9.887834e12,      "radius": 2.6341e6,  "parent": "599", "color": [180, 180, 180]},
    "504": {"name": "Callisto", "gm": 7.179289e12,      "radius": 2.4103e6,  "parent": "599", "color": [150, 140, 130]},
    
    # Saturn Moons
    "601": {"name": "Mimas",     "gm": 2.529e9,          "radius": 1.98e5,    "parent": "699", "color": [200, 200, 200]},
    "602": {"name": "Enceladus", "gm": 7.21e10,          "radius": 2.52e5,    "parent": "699", "color": [240, 240, 255]},
    "603": {"name": "Tethys",    "gm": 4.121e11,         "radius": 5.31e5,    "parent": "699", "color": [210, 210, 210]},
    "604": {"name": "Dione",     "gm": 7.311e11,         "radius": 5.61e5,    "parent": "699", "color": [220, 220, 220]},
    "605": {"name": "Rhea",      "gm": 1.5394e12,        "radius": 7.635e5,   "parent": "699", "color": [220, 220, 220]},
    "606": {"name": "Titan",     "gm": 8.9781382e12,     "radius": 2.5747e6,  "parent": "699", "color": [255, 200, 100]},
    "608": {"name": "Iapetus",   "gm": 1.205e12,         "radius": 7.34e5,    "parent": "699", "color": [130, 120, 110]},
    
    # Uranus Moons
    "701": {"name": "Ariel",     "gm": 9.03e10,          "radius": 5.79e5,    "parent": "799", "color": [200, 200, 200]},
    "702": {"name": "Umbriel",   "gm": 7.82e10,          "radius": 5.85e5,    "parent": "799", "color": [170, 170, 170]},
    "703": {"name": "Titania",   "gm": 2.34e11,          "radius": 7.89e5,    "parent": "799", "color": [220, 220, 220]},
    "704": {"name": "Oberon",    "gm": 2.05e11,          "radius": 7.61e5,    "parent": "799", "color": [210, 200, 190]},
    "705": {"name": "Miranda",   "gm": 4.4e9,            "radius": 2.35e5,    "parent": "799", "color": [230, 230, 230]},
    
    # Neptune Moons
    "801": {"name": "Triton",    "gm": 1.4276e12,        "radius": 1.3534e6,  "parent": "899", "color": [220, 230, 220]},
    
    # Pluto Moon
    "901": {"name": "Charon",    "gm": 1.0588e11,        "radius": 6.06e5,    "parent": "999", "color": [190, 180, 170]}
}

# Famous Comets to query
FAMOUS_COMETS = [
    {"sstr": "1P", "name": "1P/Halley"},
    {"sstr": "2P", "name": "2P/Encke"},
    {"sstr": "67P", "name": "67P/Churyumov-Gerasimenko"},
    {"sstr": "109P", "name": "109P/Swift-Tuttle"},
    {"sstr": "C/1995 O1", "name": "Hale-Bopp"}
]

# Kuiper-Belt Objects (large TNOs / dwarf planets)
KUIPER_BELT_OBJECTS = [
    {"sstr": "136199", "name": "Eris"},
    {"sstr": "136108", "name": "Haumea"},
    {"sstr": "136472", "name": "Makemake"},
    {"sstr": "225088", "name": "Gonggong"},
    {"sstr": "50000",  "name": "Quaoar"},
    {"sstr": "90482",  "name": "Orcus"},
    {"sstr": "120347", "name": "Salacia"},
    {"sstr": "20000",  "name": "Varuna"}
]

# Oort Cloud / Detached / Long-period Objects
OORT_CLOUD_OBJECTS = [
    {"sstr": "90377",      "name": "Sedna"},
    {"sstr": "2012 VP113", "name": "2012 VP113"},
    {"sstr": "541132",     "name": "Leleakuhonua"},
    {"sstr": "C/1996 B2",  "name": "Comet Hyakutake"},
    {"sstr": "C/2020 F3",  "name": "Comet NEOWISE"}
]

def solve_kepler(M, e):
    """Solve Kepler's equation M = E - e*sin(E) using Newton's method."""
    E = M
    for _ in range(10):
        delta = (E - e * math.sin(E) - M) / (1.0 - e * math.cos(E))
        E -= delta
        if abs(delta) < 1e-12:
            break
    return E

def kepler_to_cartesian(a_au, e, i_deg, om_deg, w_deg, ma_deg, epoch_jd, target_jd):
    """Convert Keplerian orbital elements to Cartesian coordinates relative to the Sun."""
    i = math.radians(i_deg)
    om = math.radians(om_deg)
    w = math.radians(w_deg)
    ma = math.radians(ma_deg)
    
    a = a_au * AU_TO_M
    
    # Mean motion n (rad/sec)
    n = math.sqrt(GM_SUN / (a * a * a))
    
    # Propagate Mean Anomaly to target date
    delta_t_s = (target_jd - epoch_jd) * DAY_TO_S
    M_target = (ma + n * delta_t_s) % (2.0 * math.pi)
    
    E = solve_kepler(M_target, e)
    
    # Orbital plane coordinates
    x_orb = a * (math.cos(E) - e)
    y_orb = a * math.sqrt(1.0 - e * e) * math.sin(E)
    
    # Velocities
    r = a * (1.0 - e * math.cos(E))
    v_factor = math.sqrt(GM_SUN * a) / r
    vx_orb = -v_factor * math.sin(E)
    vy_orb = v_factor * math.sqrt(1.0 - e * e) * math.cos(E)
    
    # 3D rotation to ecliptic coordinates
    cos_om, sin_om = math.cos(om), math.sin(om)
    cos_i, sin_i = math.cos(i), math.sin(i)
    cos_w, sin_w = math.cos(w), math.sin(w)
    
    r11 = cos_om * cos_w - sin_om * sin_w * cos_i
    r12 = -cos_om * sin_w - sin_om * cos_w * cos_i
    r21 = sin_om * cos_w + cos_om * sin_w * cos_i
    r22 = -sin_om * sin_w + cos_om * cos_w * cos_i
    r31 = sin_w * sin_i
    r32 = cos_w * sin_i
    
    x_ecl = r11 * x_orb + r12 * y_orb
    y_ecl = r21 * x_orb + r22 * y_orb
    z_ecl = r31 * x_orb + r32 * y_orb
    
    vx_ecl = r11 * vx_orb + r12 * vy_orb
    vy_ecl = r21 * vx_orb + r22 * vy_orb
    vz_ecl = r31 * vx_orb + r32 * vy_orb

    # Rotate from J2000 ecliptic to J2000 equatorial frame around the X-axis (Vernal Equinox)
    eps = math.radians(23.4392911)
    cos_eps, sin_eps = math.cos(eps), math.sin(eps)

    x = x_ecl
    y = y_ecl * cos_eps - z_ecl * sin_eps
    z = y_ecl * sin_eps + z_ecl * cos_eps

    vx = vx_ecl
    vy = vy_ecl * cos_eps - vz_ecl * sin_eps
    vz = vy_ecl * sin_eps + vz_ecl * cos_eps

    return [x, y, z], [vx, vy, vz]

CACHE_DIR = ".cache"

def get_cache_path(key: str) -> str:
    os.makedirs(CACHE_DIR, exist_ok=True)
    return os.path.join(CACHE_DIR, f"{key}.json")

def load_cache(key: str):
    path = get_cache_path(key)
    if os.path.exists(path):
        try:
            with open(path, "r") as f:
                return json.load(f)
        except Exception:
            pass
    return None

def save_cache(key: str, data) -> None:
    path = get_cache_path(key)
    try:
        with open(path, "w") as f:
            json.dump(data, f, indent=4)
    except Exception:
        pass

def main() -> None:
    parser = argparse.ArgumentParser(description="Fetch initial conditions (Major bodies, comets, asteroids, stars).")
    parser.add_argument("--date", type=str, default="2026-06-28", help="Date of initial state (YYYY-MM-DD).")
    parser.add_argument("--asteroids-limit", type=int, default=2000, help="Number of asteroids to fetch.")
    parser.add_argument("--output", type=str, default="extended_state.json", help="Path to output JSON file.")
    args = parser.parse_args()

    try:
        epoch = Time(args.date)
    except Exception as e:
        print(f"Error parsing date '{args.date}': {e}", file=sys.stderr)
        sys.exit(1)

    ctx = ssl._create_unverified_context()

    print(f"Target Epoch: {args.date} (Julian Date: {epoch.jd:.4f})")
    
    output_data = {
        "epoch_date": args.date,
        "epoch_jd": epoch.jd,
        "bodies": [],       # Massive bodies
        "minor_bodies": [], # Massless particles (asteroids, comets)
        "stars": []         # Fixed background stars
    }

    # 1. Fetch Major Massive Bodies (JPL Horizons)
    print("--- 1. Fetching Massive Major Bodies ---")
    sun_pos, sun_vel = None, None
    for jpl_id, meta in MAJOR_BODIES_METADATA.items():
        print(f"  Fetching {meta['name']} (ID: {jpl_id})...", end="", flush=True)
        
        # Check local cache first
        cache_key = f"horizons_{jpl_id}_{epoch.jd}"
        cached = load_cache(cache_key)
        if cached:
            x, y, z = cached["pos"]
            vx, vy, vz = cached["vel"]
            if jpl_id == "10":
                sun_pos = [x, y, z]
                sun_vel = [vx, vy, vz]
            body_data = {
                "id": jpl_id,
                "name": meta["name"],
                "gm": meta["gm"],
                "radius": meta["radius"],
                "parent": meta["parent"],
                "color": meta["color"],
                "pos": [x, y, z],
                "vel": [vx, vy, vz]
            }
            output_data["bodies"].append(body_data)
            print(" Done (cached).")
            continue

        try:
            obj = Horizons(id=jpl_id, location="@0", epochs=epoch.jd)
            vec = obj.vectors(refplane="earth")
            
            x = float(vec["x"][0]) * AU_TO_M
            y = float(vec["y"][0]) * AU_TO_M
            z = float(vec["z"][0]) * AU_TO_M
            
            vx = float(vec["vx"][0]) * AU_DAY_TO_M_S
            vy = float(vec["vy"][0]) * AU_DAY_TO_M_S
            vz = float(vec["vz"][0]) * AU_DAY_TO_M_S
            
            if jpl_id == "10": # Save Sun coordinates to reference comets/asteroids later
                sun_pos = [x, y, z]
                sun_vel = [vx, vy, vz]

            body_data = {
                "id": jpl_id,
                "name": meta["name"],
                "gm": meta["gm"],
                "radius": meta["radius"],
                "parent": meta["parent"],
                "color": meta["color"],
                "pos": [x, y, z],
                "vel": [vx, vy, vz]
            }
            output_data["bodies"].append(body_data)
            
            # Save to cache
            save_cache(cache_key, {"pos": [x, y, z], "vel": [vx, vy, vz]})
            print(" Done.")
        except Exception as e:
            print(f" FAILED: {e}")

    if sun_pos is None:
        print("Error: Could not retrieve Sun state from Horizons. Aborting minor bodies.", file=sys.stderr)
        sys.exit(1)

    # 2. Fetch Asteroids (Asterank API - 100% Real Data)
    print(f"--- 2. Fetching {args.asteroids_limit} Real Main Belt Asteroids ---")
    
    # We query Asterank using two ranges to bypass the 1000-object maximum API limit
    ranges = [
        {"min_a": 2.1, "max_a": 2.7, "limit": args.asteroids_limit // 2},
        {"min_a": 2.7, "max_a": 3.3, "limit": args.asteroids_limit - (args.asteroids_limit // 2)}
    ]
    
    success_asteroids = 0
    for r in ranges:
        # Check local cache first
        cache_key = f"asterank_{r['min_a']}_{r['max_a']}_{r['limit']}"
        asteroids_batch = load_cache(cache_key)
        
        if asteroids_batch is not None:
            print(f"  Querying Asterank for elements in [{r['min_a']}, {r['max_a']}] AU... Succeeded (cached).")
        else:
            query_str = json.dumps({"a": {"$gt": r["min_a"], "$lt": r["max_a"]}})
            encoded_query = urllib.parse.quote(query_str)
            url = f"http://www.asterank.com/api/asterank?query={encoded_query}&limit={r['limit']}"
            print(f"  Querying Asterank for elements in [{r['min_a']}, {r['max_a']}] AU...", end="", flush=True)
            try:
                req = urllib.request.Request(url, headers={'User-Agent': 'Mozilla/5.0'})
                with urllib.request.urlopen(req, context=ctx, timeout=20) as response:
                    asteroids_batch = json.loads(response.read().decode())
                print(f" Succeeded. Fetched {len(asteroids_batch)} asteroids.")
                save_cache(cache_key, asteroids_batch)
            except Exception as e:
                print(f" FAILED: {e}")
                continue
            
        if asteroids_batch:
            for ast in asteroids_batch:
                try:
                    # Check that all required elements are present
                    if not all(k in ast for k in ["name", "a", "e", "i", "om", "w", "ma", "epoch"]):
                        continue
                        
                    name = ast["full_name"] if ast.get("full_name") else ast["name"]
                    a = float(ast["a"])
                    e = float(ast["e"])
                    i = float(ast["i"])
                    om = float(ast["om"])
                    w = float(ast["w"])
                    ma = float(ast["ma"])
                    epoch_val = float(ast["epoch"])
                    
                    # Convert Keplerian elements to Cartesian coordinates relative to the Sun
                    pos_rel, vel_rel = kepler_to_cartesian(a, e, i, om, w, ma, epoch_val, epoch.jd)
                    
                    # Shift to Solar System Barycenter (SSB) by adding the Sun's coordinates
                    x = pos_rel[0] + sun_pos[0]
                    y = pos_rel[1] + sun_pos[1]
                    z = pos_rel[2] + sun_pos[2]
                    
                    vx = vel_rel[0] + sun_vel[0]
                    vy = vel_rel[1] + sun_vel[1]
                    vz = vel_rel[2] + sun_vel[2]
                    
                    # Highlight top 10 big numbered asteroids by color (Ceres, Pallas, etc.)
                    is_famous = ast.get("pdes") in ["1", "2", "3", "4", "5", "6", "7", "8", "9", "10"]
                    color = [185, 155, 140] if is_famous else [140, 140, 145]
                    
                    minor_data = {
                        "name": name.strip(),
                        "is_comet": False,
                        "color": color,
                        "pos": [x, y, z],
                        "vel": [vx, vy, vz]
                    }
                    output_data["minor_bodies"].append(minor_data)
                    success_asteroids += 1
                except Exception:
                    continue
            
    print(f"  Processed a total of {success_asteroids} real asteroids.")
 
    # 3. Fetch Famous Comets
    print("--- 3. Fetching Famous Comets ---")
    for comet in FAMOUS_COMETS:
        print(f"  Fetching comet {comet['name']}...", end="", flush=True)
        
        # Check local cache first
        cache_key = f"sbdb_comet_{comet['sstr'].replace('/', '_').replace(' ', '_')}"
        comet_data = load_cache(cache_key)
        
        if comet_data is not None:
            orbit = comet_data["orbit"]
            elements = {el["name"]: float(el["value"]) for el in orbit["elements"]}
            epoch_val = float(orbit["epoch"])
            
            a = elements["a"]
            e = elements["e"]
            i = elements["i"]
            om = elements["om"]
            w = elements["w"]
            ma = elements["ma"]
            
            pos_rel, vel_rel = kepler_to_cartesian(a, e, i, om, w, ma, epoch_val, epoch.jd)
            
            x = pos_rel[0] + sun_pos[0]
            y = pos_rel[1] + sun_pos[1]
            z = pos_rel[2] + sun_pos[2]
            
            vx = vel_rel[0] + sun_vel[0]
            vy = vel_rel[1] + sun_vel[1]
            vz = vel_rel[2] + sun_vel[2]
            
            minor_data = {
                "name": comet["name"],
                "is_comet": True,
                "color": [0, 255, 200],  # Bright cyan
                "pos": [x, y, z],
                "vel": [vx, vy, vz]
            }
            output_data["minor_bodies"].append(minor_data)
            print(" Done (cached).")
            continue
            
        encoded_sstr = urllib.parse.quote(comet['sstr'])
        comet_url = f"https://ssd-api.jpl.nasa.gov/sbdb.api?sstr={encoded_sstr}&phys-par=0"
        try:
            req = urllib.request.Request(comet_url, headers={'User-Agent': 'Mozilla/5.0'})
            with urllib.request.urlopen(req, context=ctx, timeout=15) as response:
                comet_data = json.loads(response.read().decode())
                
            orbit = comet_data["orbit"]
            elements = {el["name"]: float(el["value"]) for el in orbit["elements"]}
            epoch_val = float(orbit["epoch"])
            
            a = elements["a"]
            e = elements["e"]
            i = elements["i"]
            om = elements["om"]
            w = elements["w"]
            ma = elements["ma"]
            
            pos_rel, vel_rel = kepler_to_cartesian(a, e, i, om, w, ma, epoch_val, epoch.jd)
            
            x = pos_rel[0] + sun_pos[0]
            y = pos_rel[1] + sun_pos[1]
            z = pos_rel[2] + sun_pos[2]
            
            vx = vel_rel[0] + sun_vel[0]
            vy = vel_rel[1] + sun_vel[1]
            vz = vel_rel[2] + sun_vel[2]
            
            minor_data = {
                "name": comet["name"],
                "is_comet": True,
                "color": [0, 255, 200],  # Bright cyan
                "pos": [x, y, z],
                "vel": [vx, vy, vz]
            }
            output_data["minor_bodies"].append(minor_data)
            save_cache(cache_key, comet_data)
            print(" Done.")
        except Exception as e:
            print(f" FAILED: {e}")

    # 5. Fetch Kuiper Belt Objects
    print("--- 5. Fetching Kuiper Belt Objects ---")
    for kbo in KUIPER_BELT_OBJECTS:
        print(f"  Fetching KBO {kbo['name']}...", end="", flush=True)
        cache_key = f"sbdb_kbo_{kbo['sstr']}"
        kbo_data = load_cache(cache_key)
        
        if kbo_data is not None:
            orbit = kbo_data["orbit"]
            elements = {el["name"]: float(el["value"]) for el in orbit["elements"]}
            epoch_val = float(orbit["epoch"])
            
            a = elements["a"]
            e = elements["e"]
            i = elements["i"]
            om = elements["om"]
            w = elements["w"]
            ma = elements["ma"]
            
            pos_rel, vel_rel = kepler_to_cartesian(a, e, i, om, w, ma, epoch_val, epoch.jd)
            
            x = pos_rel[0] + sun_pos[0]
            y = pos_rel[1] + sun_pos[1]
            z = pos_rel[2] + sun_pos[2]
            
            vx = vel_rel[0] + sun_vel[0]
            vy = vel_rel[1] + sun_vel[1]
            vz = vel_rel[2] + sun_vel[2]
            
            minor_data = {
                "name": kbo["name"],
                "is_comet": True, # Enables trails and viewport focus
                "color": [240, 150, 60], # Warm orange
                "pos": [x, y, z],
                "vel": [vx, vy, vz]
            }
            output_data["minor_bodies"].append(minor_data)
            print(" Done (cached).")
            continue
            
        encoded_sstr = urllib.parse.quote(kbo['sstr'])
        kbo_url = f"https://ssd-api.jpl.nasa.gov/sbdb.api?sstr={encoded_sstr}&phys-par=0"
        try:
            req = urllib.request.Request(kbo_url, headers={'User-Agent': 'Mozilla/5.0'})
            with urllib.request.urlopen(req, context=ctx, timeout=15) as response:
                kbo_data = json.loads(response.read().decode())
                
            orbit = kbo_data["orbit"]
            elements = {el["name"]: float(el["value"]) for el in orbit["elements"]}
            epoch_val = float(orbit["epoch"])
            
            a = elements["a"]
            e = elements["e"]
            i = elements["i"]
            om = elements["om"]
            w = elements["w"]
            ma = elements["ma"]
            
            pos_rel, vel_rel = kepler_to_cartesian(a, e, i, om, w, ma, epoch_val, epoch.jd)
            
            x = pos_rel[0] + sun_pos[0]
            y = pos_rel[1] + sun_pos[1]
            z = pos_rel[2] + sun_pos[2]
            
            vx = vel_rel[0] + sun_vel[0]
            vy = vel_rel[1] + sun_vel[1]
            vz = vel_rel[2] + sun_vel[2]
            
            minor_data = {
                "name": kbo["name"],
                "is_comet": True,
                "color": [240, 150, 60],
                "pos": [x, y, z],
                "vel": [vx, vy, vz]
            }
            output_data["minor_bodies"].append(minor_data)
            save_cache(cache_key, kbo_data)
            print(" Done.")
        except Exception as e:
            print(f" FAILED: {e}")

    # 6. Fetch Oort Cloud Objects
    print("--- 6. Fetching Oort Cloud Objects ---")
    for oort in OORT_CLOUD_OBJECTS:
        print(f"  Fetching Oort Object {oort['name']}...", end="", flush=True)
        cache_key = f"sbdb_oort_{oort['sstr'].replace('/', '_').replace(' ', '_')}"
        oort_data = load_cache(cache_key)
        
        if oort_data is not None:
            orbit = oort_data["orbit"]
            elements = {el["name"]: float(el["value"]) for el in orbit["elements"]}
            epoch_val = float(orbit["epoch"])
            
            a = elements["a"]
            e = elements["e"]
            i = elements["i"]
            om = elements["om"]
            w = elements["w"]
            ma = elements["ma"]
            
            pos_rel, vel_rel = kepler_to_cartesian(a, e, i, om, w, ma, epoch_val, epoch.jd)
            
            x = pos_rel[0] + sun_pos[0]
            y = pos_rel[1] + sun_pos[1]
            z = pos_rel[2] + sun_pos[2]
            
            vx = vel_rel[0] + sun_vel[0]
            vy = vel_rel[1] + sun_vel[1]
            vz = vel_rel[2] + sun_vel[2]
            
            minor_data = {
                "name": oort["name"],
                "is_comet": True, # Enables trails and viewport focus
                "color": [255, 100, 100], # Light red / Coral
                "pos": [x, y, z],
                "vel": [vx, vy, vz]
            }
            output_data["minor_bodies"].append(minor_data)
            print(" Done (cached).")
            continue
            
        encoded_sstr = urllib.parse.quote(oort['sstr'])
        oort_url = f"https://ssd-api.jpl.nasa.gov/sbdb.api?sstr={encoded_sstr}&phys-par=0"
        try:
            req = urllib.request.Request(oort_url, headers={'User-Agent': 'Mozilla/5.0'})
            with urllib.request.urlopen(req, context=ctx, timeout=15) as response:
                oort_data = json.loads(response.read().decode())
                
            orbit = oort_data["orbit"]
            elements = {el["name"]: float(el["value"]) for el in orbit["elements"]}
            epoch_val = float(orbit["epoch"])
            
            a = elements["a"]
            e = elements["e"]
            i = elements["i"]
            om = elements["om"]
            w = elements["w"]
            ma = elements["ma"]
            
            pos_rel, vel_rel = kepler_to_cartesian(a, e, i, om, w, ma, epoch_val, epoch.jd)
            
            x = pos_rel[0] + sun_pos[0]
            y = pos_rel[1] + sun_pos[1]
            z = pos_rel[2] + sun_pos[2]
            
            vx = vel_rel[0] + sun_vel[0]
            vy = vel_rel[1] + sun_vel[1]
            vz = vel_rel[2] + sun_vel[2]
            
            minor_data = {
                "name": oort["name"],
                "is_comet": True,
                "color": [255, 100, 100],
                "pos": [x, y, z],
                "vel": [vx, vy, vz]
            }
            output_data["minor_bodies"].append(minor_data)
            save_cache(cache_key, oort_data)
            print(" Done.")
        except Exception as e:
            print(f" FAILED: {e}")

    # 4. Fetch Fixed Star Catalog (VizieR Vmag < 5.0)
    print("--- 4. Querying Star Catalog (Yale Bright Stars Vmag < 5.0) ---")
    
    # Check local cache first
    cache_key = "vizier_stars_vmag_5.0"
    stars_cached = load_cache(cache_key)
    if stars_cached is not None:
        output_data["stars"] = stars_cached
        print(f"  Loaded {len(stars_cached)} background stars (cached).")
    else:
        try:
            viz = Vizier(columns=['HR', 'Name', '_RAJ2000', '_DEJ2000', 'Vmag'])
            viz.ROW_LIMIT = 2000
            # V/50 is the Yale Bright Star Catalog
            result = viz.query_constraints(catalog='V/50/catalog', Vmag='<5.0')
            if result:
                table = result[0]
                stars_list = []
                for row in table:
                    name = str(row['Name']).strip()
                    # Parse RA & Dec from decimal degrees to radians
                    ra_rad = math.radians(float(row['_RAJ2000']))
                    dec_rad = math.radians(float(row['_DEJ2000']))
                    vmag = float(row['Vmag'])
                    
                    star_data = {
                        "name": name if name else f"HR {row['HR']}",
                        "ra": ra_rad,
                        "dec": dec_rad,
                        "mag": vmag
                    }
                    stars_list.append(star_data)
                    output_data["stars"].append(star_data)
                save_cache(cache_key, stars_list)
                print(f"  Loaded {len(output_data['stars'])} background stars.")
            else:
                print("  VizieR returned empty table.")
        except Exception as e:
            print(f"  FAILED to query star catalog: {e}")

    # Save to file
    with open(args.output, "w") as f:
        json.dump(output_data, f, indent=4)
    print(f"\nSaved extended state to {args.output}")

    # 7. Download Planet Textures
    print("\n--- 7. Downloading Planet Textures ---")
    texture_urls = {
        "sun.jpg": "https://raw.githubusercontent.com/jeromeetienne/threex.planets/master/images/sunmap.jpg",
        "mercury.jpg": "https://raw.githubusercontent.com/jeromeetienne/threex.planets/master/images/mercurymap.jpg",
        "venus.jpg": "https://raw.githubusercontent.com/jeromeetienne/threex.planets/master/images/venusmap.jpg",
        "earth.jpg": "https://raw.githubusercontent.com/jeromeetienne/threex.planets/master/images/earthmap1k.jpg",
        "moon.jpg": "https://raw.githubusercontent.com/jeromeetienne/threex.planets/master/images/moonmap1k.jpg",
        "mars.jpg": "https://raw.githubusercontent.com/jeromeetienne/threex.planets/master/images/marsmap1k.jpg",
        "jupiter.jpg": "https://raw.githubusercontent.com/jeromeetienne/threex.planets/master/images/jupitermap.jpg",
        "saturn.jpg": "https://raw.githubusercontent.com/jeromeetienne/threex.planets/master/images/saturnmap.jpg",
        "uranus.jpg": "https://raw.githubusercontent.com/jeromeetienne/threex.planets/master/images/uranusmap.jpg",
        "neptune.jpg": "https://raw.githubusercontent.com/jeromeetienne/threex.planets/master/images/neptunemap.jpg",
        "pluto.jpg": "https://raw.githubusercontent.com/jeromeetienne/threex.planets/master/images/plutomap1k.jpg",
        # Major Moons & Dwarf Planets (from CSS-Sol-Star-System open source assets)
        "io.jpg": "https://raw.githubusercontent.com/i-Echelon/CSS-Sol-Star-System/master/graphics/planets/io.jpg",
        "europa.jpg": "https://raw.githubusercontent.com/i-Echelon/CSS-Sol-Star-System/master/graphics/planets/europa.jpg",
        "ganymede.jpg": "https://raw.githubusercontent.com/i-Echelon/CSS-Sol-Star-System/master/graphics/planets/ganymede.jpg",
        "callisto.jpg": "https://raw.githubusercontent.com/i-Echelon/CSS-Sol-Star-System/master/graphics/planets/callisto.jpg",
        "titan.jpg": "https://raw.githubusercontent.com/i-Echelon/CSS-Sol-Star-System/master/graphics/planets/titan.jpg",
        "triton.jpg": "https://raw.githubusercontent.com/i-Echelon/CSS-Sol-Star-System/master/graphics/planets/triton.jpg",
        "charon.jpg": "https://raw.githubusercontent.com/i-Echelon/CSS-Sol-Star-System/master/graphics/planets/charon.jpg",
        "enceladus.jpg": "https://raw.githubusercontent.com/i-Echelon/CSS-Sol-Star-System/master/graphics/planets/enceladus.jpg",
        "miranda.jpg": "https://raw.githubusercontent.com/i-Echelon/CSS-Sol-Star-System/master/graphics/planets/miranda.jpg",
        "oberon.jpg": "https://raw.githubusercontent.com/i-Echelon/CSS-Sol-Star-System/master/graphics/planets/oberon.jpg",
        "titania.jpg": "https://raw.githubusercontent.com/i-Echelon/CSS-Sol-Star-System/master/graphics/planets/titania.jpg",
        "ceres.jpg": "https://raw.githubusercontent.com/i-Echelon/CSS-Sol-Star-System/master/graphics/planets/ceres.jpg",
        "earth_clouds.png": "https://raw.githubusercontent.com/i-Echelon/CSS-Sol-Star-System/master/graphics/planets/earthClouds.png"
    }
    
    os.makedirs("textures", exist_ok=True)
    for filename, url in texture_urls.items():
        dest_path = os.path.join("textures", filename)
        if os.path.exists(dest_path):
            print(f"  Texture {filename} already exists (cached).")
            continue
            
        print(f"  Downloading {filename}...", end="", flush=True)
        try:
            req = urllib.request.Request(url, headers={'User-Agent': 'Mozilla/5.0'})
            with urllib.request.urlopen(req, context=ctx, timeout=15) as response:
                content = response.read()
            with open(dest_path, "wb") as tex_f:
                tex_f.write(content)
            print(f" Succeeded ({len(content)} bytes).")
        except Exception as e:
            print(f" FAILED: {e}")

if __name__ == "__main__":
    main()
