import json
import os
import pandas as pd

# Reshape dengue_log.csv into a QGIS compatible spatiotemporal GeoJSON.

HERE = os.path.dirname(__file__)
OUT_DIR = os.path.join(HERE, os.pardir, "simulation results")
CSV_IN = os.path.join(HERE, os.pardir, "log", "dengue_log.csv")
GEOJSON_IN = os.path.join(HERE, "sg_zones.geojson")
GEOJSON_OUT = os.path.join(OUT_DIR, "dengue_spatiotemporal.geojson")
os.makedirs(OUT_DIR, exist_ok=True)

# sim zone name -> PLN_AREA_N in sg_zones.geojson (uppercase, spaced)
SIM_TO_PLN = {
    "MarinaBay":  "DOWNTOWN CORE",
    "Orchard":    "ORCHARD",
    "BukitMerah": "BUKIT MERAH",
    "Geylang":    "GEYLANG",
    "Tampines":   "TAMPINES",
    "JurongEast": "JURONG EAST",
    "Woodlands":  "WOODLANDS",
    "Yishun":     "YISHUN",
    "PasirRis":   "PASIR RIS",
    "AngMoKio":   "ANG MO KIO",
}

ZONE_POP = {
    "DOWNTOWN CORE": 60000,
    "ORCHARD":       30000,
    "BUKIT MERAH":   170000,
    "GEYLANG":       100000,
    "TAMPINES":      240000,
    "JURONG EAST":   180000,
    "WOODLANDS":     260000,
    "YISHUN":        230000,
    "PASIR RIS":     150000,
    "ANG MO KIO":    160000,
}


def load_long_df():
    df = pd.read_csv(CSV_IN, sep=";", skiprows=1)
    df = df[df["port_name"].fillna("") == ""]

    comps = df["data"].str.strip("<>").str.split(",", expand=True)
    comps.columns = ["S", "E", "I", "R", "S_m", "E_m", "I_m", "day"]
    comps = comps.astype(float)
    df = pd.concat([df[["time", "model_name"]], comps], axis=1)

    df["PLN_AREA_N"] = df["model_name"].map(SIM_TO_PLN)
    df = df.dropna(subset=["PLN_AREA_N"])

    df = df.groupby(["time", "PLN_AREA_N"], as_index=False).agg(
        {"S": "last", "E": "last", "I": "last", "R": "last"}
    )

    df["day"] = df["time"].astype(int)
    df["date"] = pd.to_datetime("2026-01-01") + pd.to_timedelta(df["day"], unit="D")
    df["date"] = df["date"].dt.strftime("%Y-%m-%d")
    df["I_per100k"] = df.apply(
        lambda r: r["I"] / ZONE_POP[r["PLN_AREA_N"]] * 100_000, axis=1
    )

    df = df[["day", "date", "PLN_AREA_N", "S", "E", "I", "R", "I_per100k"]]
    return df.sort_values(["day", "PLN_AREA_N"]).reset_index(drop=True)


def extract_pln_area(desc):
    """Pull PLN_AREA_N out of the KML-style HTML description blob."""
    if not desc:
        return None
    import re
    m = re.search(
        r"PLN_AREA_N\s*</th>\s*<td>\s*([^<]+?)\s*</td>", desc, re.IGNORECASE
    )
    return m.group(1).strip() if m else None


def load_geometries():
    with open(GEOJSON_IN) as f:
        gj = json.load(f)

    geoms = {}
    for feat in gj["features"]:
        props = feat.get("properties", {})
        name = props.get("PLN_AREA_N") or extract_pln_area(props.get("Description", ""))
        if name and name in ZONE_POP:
            geoms[name] = feat["geometry"]
    return geoms


def write_spatiotemporal(df, geoms):
    features = []
    for _, row in df.iterrows():
        name = row["PLN_AREA_N"]
        if name not in geoms:
            continue
        features.append({
            "type": "Feature",
            "geometry": geoms[name],
            "properties": {
                "day": int(row["day"]),
                "date": row["date"],
                "PLN_AREA_N": name,
                "S": float(row["S"]),
                "E": float(row["E"]),
                "I": float(row["I"]),
                "R": float(row["R"]),
                "I_per100k": float(row["I_per100k"]),
            },
        })

    fc = {"type": "FeatureCollection", "features": features}
    with open(GEOJSON_OUT, "w") as f:
        json.dump(fc, f)
    print(f"Wrote {GEOJSON_OUT}: {len(features)} features")


def main():
    df = load_long_df()
    print(f"Loaded {len(df)} rows, "
          f"{df['day'].nunique()} days, {df['PLN_AREA_N'].nunique()} zones")

    geoms = load_geometries()
    if not geoms:
        print(f"ERROR: could not resolve any zone geometries from {GEOJSON_IN}")
        return
    print(f"Loaded {len(geoms)} zone geometries: {sorted(geoms)}")
    write_spatiotemporal(df, geoms)


if __name__ == "__main__":
    main()
