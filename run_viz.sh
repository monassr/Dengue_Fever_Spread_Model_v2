set -euo pipefail
cd "$(dirname "$0")"

OUT_DIR="simulation results"
LOG_FILE="log/dengue_log.csv"
GIF_FILE="$OUT_DIR/dengue_spread.gif"
QGIS_GEOJSON="$OUT_DIR/dengue_spatiotemporal.geojson"

if [ ! -f "$LOG_FILE" ]; then
    echo "Error: $LOG_FILE not found. Run ./run_sim.sh first."
    exit 1
fi

mkdir -p "$OUT_DIR"

PYTHON="${PYTHON:-python3}"

echo "[1/2] Generating heatmap GIF..."
"$PYTHON" Geofiles_and_PythonScripts/heatmap.py

echo "[2/2] Generating QGIS-compatible outputs..."
"$PYTHON" Geofiles_and_PythonScripts/reshape_for_qgis.py

missing=0
for f in "$GIF_FILE" "$QGIS_GEOJSON"; do
    if [ ! -f "$f" ]; then
        echo "  [WARN] missing: $f"
        missing=1
    fi
done

if [ $missing -eq 0 ]; then
    echo "All outputs written to: $OUT_DIR/"
fi

ls -lh "$OUT_DIR"
