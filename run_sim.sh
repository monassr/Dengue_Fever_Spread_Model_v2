set -euo pipefail
cd "$(dirname "$0")"

SCENARIO="${1:-}"
SIM_TIME="${2:-365}"

if [ -z "$SCENARIO" ]; then
    CONFIG="config/dengue_config.json"
    LABEL="default"
else
    CONFIG="config/dengue_config_${SCENARIO}.json"
    LABEL="$SCENARIO"
fi

LOG_FILE="log/dengue_log.csv"
mkdir -p log

if [ ! -f "$CONFIG" ]; then
    echo "Error: config not found: $CONFIG"
    exit 1
fi

echo "Building..."
bash build_sim.sh

echo "Running [${LABEL}] for ${SIM_TIME} days..."
./bin/Dengue_Fever_Spread_Model "$CONFIG" "$SIM_TIME" "$LOG_FILE"

echo "Scenario: $LABEL"
echo "Config:   $CONFIG"
echo "Log:      $LOG_FILE"
echo "Next:     ./run_viz.sh"
