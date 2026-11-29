#!/usr/bin/env bash
set -euo pipefail


SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)" #permet d'obtenir le chemin absolu (pas juste le pwd)
cd "$SCRIPT_DIR"


BUILD_DIR="$SCRIPT_DIR/build"
RESULTS_DIR="$SCRIPT_DIR/results"
PLOTS_DIR="$RESULTS_DIR/plots"

mkdir -p "$BUILD_DIR" "$RESULTS_DIR" "$PLOTS_DIR"

echo "==== Compilation des programmes (/build) ===="
make all


echo "========== Lancement des benchmarks ========="
if [ -f "src/part2/benchmark_compare_lock.sh" ]; then
    ./"src/part2/benchmark_compare_lock.sh"
fi


echo "========= Génération des graphiques ========="
if [ -f "graphes/generate_plot.py" ]; then
    python3 "graphes/generate_plot.py" --results-dir "$RESULTS_DIR" --out-dir "$PLOTS_DIR"
fi

echo "============================================="
echo "> Résultats disponibles dans :"
echo "$RESULTS_DIR/"
