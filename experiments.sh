#!/usr/bin/env bash
set -euo pipefail


SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)" #permet d'obtenir le chemin absolu (pas juste le pwd)
cd "$SCRIPT_DIR"


BUILD_DIR="$SCRIPT_DIR/build"
RESULTS_DIR="$SCRIPT_DIR/results"
PLOTS_DIR="$RESULTS_DIR/plots"

mkdir -p "$BUILD_DIR" "$RESULTS_DIR" "$PLOTS_DIR"

echo "Compilation des programmes..."
make all


echo "Lancement des benchmarks - Part 1"
echo "==> Benchmark : Partie 1 (benchmark_part1.sh)"
if [ -f "src/part1/benchmark_part1.sh" ]; then
    ./"src/part1/benchmark_part1.sh"
fi

echo "Lancement des benchmark : Comparaison des verrous (2.2 / 2.3)"
if [ -f "src/part2/benchmark_compare_lock.sh" ]; then
    ./"src/part2/benchmark_compare_lock.sh"
fi

echo "Lancement des benchmark : Partie 2 (TAS))"
if [ -f "src/part2/tas/benchmark_tas.sh" ]; then
    ./"src/part2/tas/benchmark_tas.sh"
fi

echo "Lancement des benchmark : Partie 2 (TATAS)"
if [ -f "src/part2/tatas/benchmark_tatas.sh" ]; then
    ./"src/part2/tatas/benchmark_tatas.sh"
fi


echo "Génération des graphiques..."
if [ -f "graphes/generate_plot.py" ]; then
    python3 "graphes/generate_plot.py" --results-dir "$RESULTS_DIR" --out-dir "$PLOTS_DIR"
fi

echo "============================================="
echo "> Terminé. Résultats disponibles dans :"
echo "$RESULTS_DIR/"

# pour récupérer les résultats lors de l'éxécution sur le server dédié studsrv
echo "-============================================ lock_tas.csv"
if [ -f "$RESULTS_DIR/lock_tas.csv" ]; then
    cat "$RESULTS_DIR/lock_tas.csv"
fi
echo "-============================================ lock_tatas.csv"
if [ -f "$RESULTS_DIR/lock_tatas.csv" ]; then
    cat "$RESULTS_DIR/lock_tatas.csv"
fi

echo "-============================================ philosophe.csv"
if [ -f "$RESULTS_DIR/philosophes.csv" ]; then
    cat "$RESULTS_DIR/philosophes.csv"
fi
echo "-============================================ philosophe_tas.csv"
if [ -f "$RESULTS_DIR/philosophes_tas.csv" ]; then
    cat "$RESULTS_DIR/philosophes_tas.csv"
fi
echo "-============================================ philosophe_tatas.csv"
if [ -f "$RESULTS_DIR/philosophes_tatas.csv" ]; then
    cat "$RESULTS_DIR/philosophes_tatas.csv"
fi

echo "-============================================ producer_consumer.csv"
if [ -f "$RESULTS_DIR/producer_consumer.csv" ]; then
    cat "$RESULTS_DIR/producer_consumer.csv"
fi
echo "-============================================ producer_consumer_tas.csv"
if [ -f "$RESULTS_DIR/producer_consumer_tas.csv" ]; then
    cat "$RESULTS_DIR/producer_consumer_tas.csv"
fi
echo "-============================================ producer_consumer_tatas.csv"
if [ -f "$RESULTS_DIR/producer_consumer_tatas.csv" ]; then
    cat "$RESULTS_DIR/producer_consumer_tatas.csv"
fi

echo "-============================================ reader_writer.csv"
if [ -f "$RESULTS_DIR/reader_writer.csv" ]; then
    cat "$RESULTS_DIR/reader_writer.csv"
fi
echo "-============================================ reader_writer_tas.csv"
if [ -f "$RESULTS_DIR/reader_writer_tas.csv" ]; then
    cat "$RESULTS_DIR/reader_writer_tas.csv"
fi
echo "-============================================ reader_writer_tatas.csv"
if [ -f "$RESULTS_DIR/reader_writer_tatas.csv" ]; then
    cat "$RESULTS_DIR/reader_writer_tatas.csv"
fi
