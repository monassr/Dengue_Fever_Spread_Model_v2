# Dengue Fever Spread — Cadmium Cell-DEVS Simulation

A Dengue Fever spreading model based on the Cell-DEVS formalism and implemented with the [Cadmium v2](https://github.com/Sasisekhar/cadmium_v2) simulation framework in C++. The model tracks SEIR compartments for both the human population (S, E, I, R) and the mosquito vector population (S_m, E_m, I_m) across the ten most densely populated districts of Singapore.

This project extends [Dengue-Fever-Spread-Model](https://github.com/abdalla-omar/Dengue-Fever-Spread-Model.git) by introducing:

- An **explicit mosquito population** with its own SEIR compartments (S_m, E_m, I_m), rather than folding vector dynamics into the human transmission rate.
- **Mosquito population dynamics** — breeding (recruitment driven by green index and habitat carrying capacity) and natural mortality.
- **Fogging** — a configurable per-zone vector-control intervention that reduces the mosquito population by a given efficacy.
- **Seasonality** — a sinusoidal seasonal forcing term that modulates transmission rates to reflect wet-/dry-season effects on mosquito activity.

## Project Structure

```
main [This folder contains the Cell-DEVS model implementation]
    main.cpp
    include/
        dengue_state.hpp
        dengue_cell.hpp
        dengue_coupled.hpp
config [This folder stores the JSON configuration file for each scenario ran]
    dengue_config.json
    dengue_config_baseline.json
    dengue_config_breeding.json
    dengue_config_fogging.json
    dengue_config_greenindex.json
    dengue_config_season.json
Geofiles_and_PythonScripts [This folder contains the Singapore geofile and
                            Python scripts for post-processing and visualization]
    heatmap.py
    reshape_for_qgis.py
    qgis_load_script.py
    sg_zones.geojson
Scenario Simulation Outputs [This folder contains the pre-generated outputs
                             (CSV log, GIF, MP4) for each scenario]
    Baseline/
    Breeding/
    Fogging/
    Greenindex/
    Season/
log [This folder stores the generated output log for each scenario ran]
bin [This folder will be created automatically the first time you compile the project.
     It will contain the executable]
build [This folder will be created automatically the first time you compile the project.
       It will contain all the build files generated during compilation]
run_sim.sh
run_viz.sh
build_sim.sh
CMakeLists.txt
```

## Prerequisites

- [Cadmium v2](https://github.com/Sasisekhar/cadmium_v2)
- **Python 3** — required to run the post-processing and visualization scripts, with the following libraries: `pandas`, `geopandas`, `matplotlib`, `numpy`, `Pillow`.

Install all Python dependencies in one line:

```bash
pip install pandas geopandas matplotlib numpy Pillow mapclassify
```

## Building

The `run_sim.sh` script handles the full build-and-run cycle automatically.

The simplest way to run any scenario is through the provided shell script. To ensure the scripts are executable, run the following once:

```bash
chmod +x run_*.sh build_sim.sh
```

`run_sim.sh` accepts an **optional** scenario name and an **optional** simulation time argument. If no scenario is given, the default `config/dengue_config.json` is used. If no simulation time is given, the default is **365** days.

### Individual Scenario Scripts

**Baseline** — default parameters calibrated to historical outbreak data:
```bash
./run_sim.sh baseline [sim_time]
```

**Breeding** — elevated mosquito breeding rates:
```bash
./run_sim.sh breeding [sim_time]
```

**Fogging** — Introduces fogging vector-control:
```bash
./run_sim.sh fogging [sim_time]
```

**Greenindex** — increase green index for all regions:
```bash
./run_sim.sh greenindex [sim_time]
```

**Season** — amplified seasonal forcing on the mosquito population:
```bash
./run_sim.sh season [sim_time]
```

For example:

The below runs the fogging scenario for 500 days:

```bash
./run_sim.sh fogging 500
```

The below runs the baseline scenario for 365 days since no additional argument was provided:

```bash
./run_sim.sh baseline
```

## Simulation Output

Each simulation run produces the following output file:

| File | Location | Description |
|---|---|---|
| `dengue_log.csv` | `log/` | Semicolon-delimited CSV log with columns: `time;model_id;model_name;port_name;data` |

## Visualization

After a simulation run, `run_viz.sh` processes `log/dengue_log.csv` into a heatmap GIF and a QGIS-compatible spatiotemporal GeoJSON:

```bash
./run_viz.sh
```

This produces the following files under `simulation results/`:

| File | Location | Description |
|---|---|---|
| `dengue_spread.gif` | `simulation results/` | Animated choropleth of infectious cases per 100,000 across zones |
| `dengue_spatiotemporal.geojson` | `simulation results/` | Spatiotemporal GeoJSON suitable for loading into QGIS with temporal control |

## QGIS Visualization

The `dengue_spatiotemporal.geojson` produced by `run_viz.sh` can be loaded into [QGIS](https://qgis.org/) for an interactive spatiotemporal view of the outbreak. A provided script configures temporal playback and graduated symbology automatically.

### 1. Point the loader script at your local repo

Open `Geofiles_and_PythonScripts/qgis_load_script.py` and update the `absolute_path` variable so it points at your local copy of the repository, for example:

```python
absolute_path = r"\\wsl$\Ubuntu-20.04\home\mnassr\Dengue_Fever_Spread_Model_v2"
```

The script joins this with `\simulation results\dengue_spatiotemporal.geojson`, so `run_viz.sh` must have been run at least once beforehand.

### 2. Run the loader inside QGIS

1. Open QGIS and go to **Plugins → Python Console**.
2. Click **Show Editor → Open Script** and select `Geofiles_and_PythonScripts/qgis_load_script.py`.
3. Click the green **Run** button.

### 3. Play the animation

Open **View → Panels → Temporal Controller**, then press **play** to animate the outbreak day by day across the ten Singapore zones.
