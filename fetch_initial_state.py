#!/usr/bin/env python3
import json
import argparse
import sys
from astropy.time import Time
from astroquery.jplhorizons import Horizons

# Constant factors
AU_TO_M = 149597870700.0
DAY_TO_S = 86400.0
AU_DAY_TO_M_S = AU_TO_M / DAY_TO_S

# Reference data for major solar system bodies (GM in m^3/s^2, Radius in meters, Parent ID, and RGB Color)
BODIES_METADATA = {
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
    
    # Dwarf Planet
    "999": {"name": "Pluto",    "gm": 8.696e11,         "radius": 1.1883e6,  "parent": "10",  "color": [210, 180, 160]},
    
    # Earth Moon
    "301": {"name": "Moon",     "gm": 4.902801e12,      "radius": 1.7374e6,  "parent": "399", "color": [200, 200, 200]},
    
    # Mars Moons
    "401": {"name": "Phobos",   "gm": 7.09e5,           "radius": 1.1266e4,  "parent": "499", "color": [130, 120, 110]},
    "402": {"name": "Deimos",   "gm": 9.6e4,            "radius": 6.2e3,     "parent": "499", "color": [140, 130, 120]},
    
    # Jupiter Moons
    "501": {"name": "Io",       "gm": 5.959916e12,      "radius": 1.8216e6,  "parent": "599", "color": [240, 230, 140]},
    "502": {"name": "Europa",   "gm": 3.202739e12,      "radius": 1.5608e6,  "parent": "599", "color": [220, 220, 200]},
    "503": {"name": "Ganymede", "gm": 9.887834e12,      "radius": 2.6341e6,  "parent": "599", "color": [180, 180, 180]},
    "504": {"name": "Callisto", "gm": 7.179289e12,      "radius": 2.4103e6,  "parent": "599", "color": [150, 140, 130]},
    
    # Saturn Moons
    "601": {"name": "Mimas",    "gm": 2.5026e9,         "radius": 1.982e5,   "parent": "699", "color": [170, 170, 170]},
    "602": {"name": "Enceladus","gm": 7.2113e10,        "radius": 2.521e5,   "parent": "699", "color": [240, 248, 255]},
    "603": {"name": "Tethys",   "gm": 4.1107e11,        "radius": 5.311e5,   "parent": "699", "color": [210, 210, 210]},
    "604": {"name": "Dione",    "gm": 7.3116e11,        "radius": 5.614e5,   "parent": "699", "color": [200, 200, 200]},
    "605": {"name": "Rhea",     "gm": 1.5394e12,        "radius": 7.635e5,   "parent": "699", "color": [220, 220, 220]},
    "606": {"name": "Titan",    "gm": 8.9781382e12,     "radius": 2.5747e6,  "parent": "699", "color": [255, 200, 100]},
    "608": {"name": "Iapetus",  "gm": 1.205e11,         "radius": 7.345e5,   "parent": "699", "color": [120, 110, 100]},
    
    # Uranus Moons
    "701": {"name": "Ariel",    "gm": 8.35e10,          "radius": 5.789e5,   "parent": "799", "color": [190, 190, 190]},
    "702": {"name": "Umbriel",  "gm": 7.82e10,          "radius": 5.847e5,   "parent": "799", "color": [160, 160, 160]},
    "703": {"name": "Titania",  "gm": 2.269e11,         "radius": 7.884e5,   "parent": "799", "color": [210, 210, 210]},
    "704": {"name": "Oberon",   "gm": 2.053e11,         "radius": 7.614e5,   "parent": "799", "color": [200, 200, 200]},
    "705": {"name": "Miranda",  "gm": 4.4e9,            "radius": 2.358e5,   "parent": "799", "color": [180, 180, 180]},
    
    # Neptune Moon
    "801": {"name": "Triton",   "gm": 1.4276e12,        "radius": 1.3534e6,  "parent": "899", "color": [220, 230, 220]},
    
    # Pluto Moon
    "901": {"name": "Charon",   "gm": 1.0588e11,        "radius": 6.06e5,    "parent": "999", "color": [170, 160, 150]}
}

def main() -> None:
    parser = argparse.ArgumentParser(description="Fetch initial conditions of the solar system from JPL Horizons.")
    parser.add_argument("--date", type=str, default="2026-06-28", help="Date of initial state (YYYY-MM-DD), default is 2026-06-28.")
    parser.add_argument("--output", type=str, default="initial_state.json", help="Path to output JSON file.")
    args = parser.parse_args()

    try:
        epoch = Time(args.date)
    except Exception as e:
        print(f"Error parsing date '{args.date}': {e}", file=sys.stderr)
        sys.exit(1)

    print(f"Epoch: {args.date} (Julian Date: {epoch.jd:.4f})")
    print(f"Fetching vectors relative to Solar System Barycenter (@0) in SI units...")

    output_data = {
        "epoch_date": args.date,
        "epoch_jd": epoch.jd,
        "bodies": []
    }

    success_count = 0
    for jpl_id, meta in BODIES_METADATA.items():
        print(f"  Fetching {meta['name']} (ID: {jpl_id})...", end="", flush=True)
        try:
            # Query Horizons relative to center "@0" (SSB)
            obj = Horizons(id=jpl_id, location="@0", epochs=epoch.jd)
            vec = obj.vectors()
            
            # Position (x, y, z in AU)
            x_m = float(vec["x"][0]) * AU_TO_M
            y_m = float(vec["y"][0]) * AU_TO_M
            z_m = float(vec["z"][0]) * AU_TO_M
            
            # Velocity (vx, vy, vz in AU/d)
            vx_m_s = float(vec["vx"][0]) * AU_DAY_TO_M_S
            vy_m_s = float(vec["vy"][0]) * AU_DAY_TO_M_S
            vz_m_s = float(vec["vz"][0]) * AU_DAY_TO_M_S
            
            body_data = {
                "id": jpl_id,
                "name": meta["name"],
                "gm": meta["gm"],
                "radius": meta["radius"],
                "parent": meta["parent"],
                "color": meta["color"],
                "pos": [x_m, y_m, z_m],
                "vel": [vx_m_s, vy_m_s, vz_m_s]
            }
            output_data["bodies"].append(body_data)
            print(" Done.")
            success_count += 1
        except Exception as e:
            print(f" FAILED: {e}")
            
    print(f"Successfully fetched {success_count}/{len(BODIES_METADATA)} bodies.")
    
    with open(args.output, "w") as f:
        json.dump(output_data, f, indent=4)
    print(f"Saved initial state to: {args.output}")

if __name__ == "__main__":
    main()
