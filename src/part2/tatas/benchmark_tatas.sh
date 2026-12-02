#!/usr/bin/env bash
# même que part1/benchmark_part1.sh


set -euo pipefail


SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT_DIR="$(cd "$SCRIPT_DIR/../../.." && pwd)"
cd "$ROOT_DIR"

BUILD_DIR="$ROOT_DIR/build"
RESULTS_DIR="$ROOT_DIR/results"
BIN_PHILOSOPHES="$BUILD_DIR/philosophes_tatas"
BIN_PRODUCER_CONSUMER="$BUILD_DIR/producer_consumer_tatas"
BIN_READER_WRITER="$BUILD_DIR/reader_writer_tatas"


for BIN in "$BIN_PHILOSOPHES" "$BIN_PRODUCER_CONSUMER" "$BIN_READER_WRITER"; do
    if [ ! -x "$BIN" ]; then
        echo "Erreur : binaire introuvable ou non exécutable : $BIN"
        echo "Lance d'abord 'make' depuis $ROOT_DIR."
        exit 1
    fi
done
if [ ! -x /usr/bin/time ]; then
    echo "Erreur : /usr/bin/time est introuvable." >&2
    exit 1
fi

mkdir -p "$RESULTS_DIR"

RUNS=5                  # nombre d'exécutions à faire pour chaque cas
THREADS=(2 4 8 16 32)   # liste contenant les nombres totaux de threads à tester

run_bench(){
    local prog="$1"   # $1 = chemin de l'exécutable
    local csv="$2"    # $2 = nom du fichier CSV de sortie
    local mode="$3"   # $3 = single (1 argument) ou split (2 arguments égaux)

    echo "threads,run,time" > "$RESULTS_DIR/$csv"    # crée ou écrase le fichier et écrit les titres des colonnes

    for t in "${THREADS[@]}"; do    # boucle sur les valeurs de la liste threads
        for ((r = 1; r <= RUNS; r++)); do
            printf "%d,%d," "$t" "$r" >> "$RESULTS_DIR/$csv"    # écrit nombre de threads et numéro du test. >> ajoute à la fin du fichier csv

            if [ "$mode" = "single" ]; then
                /usr/bin/time -f "%e" -a -o "$RESULTS_DIR/$csv" "$prog" "$t" > /dev/null  # affiche temps réel écoulé en sec, ajoute le résultat à la fin de csv, écrit le temps sur le csv et on ne s'occupe pas du reste du programme
            else
                local half=$((t / 2))   # créer deux groupes de taille égale
                /usr/bin/time -f "%e" -a -o "$RESULTS_DIR/$csv" "$prog" "$half" "$half" > /dev/null
            fi
        done
    done
    echo "> Terminé : $csv"
}

run_bench "$BIN_PHILOSOPHES" "philosophes_tatas.csv" "single"
run_bench "$BIN_PRODUCER_CONSUMER" "producer_consumer_tatas.csv" "split"
run_bench "$BIN_READER_WRITER" "reader_writer_tatas.csv" "split"
