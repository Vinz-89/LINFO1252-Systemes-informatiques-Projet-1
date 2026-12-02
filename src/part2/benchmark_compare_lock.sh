#!/usr/bin/env bash
# Taches 2.2	-	Mesurez la performance du verrou test-and-set :
#	- Écrire un programme de test qui lance un nombre de threads N fourni en ligne de
#		commande. Chaque thread effectue 32768/N sections critiques.
#	- Chaque section critique a une durée qui est émulée avec une boucle « for » comme dans la
#		Tâche 1.2. Il n’y a pas d’attente entre deux tentatives d’accéder à une section critique3.
#	- Vous mesurez et représentez graphiquement le temps total pour les nombres de threads
#		suivants: [1, 2, 4, 8, 16, 32], en respectant les mêmes consignes que pour la tâche 1.4.
#
#
#

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT_DIR="$(cd "$SCRIPT_DIR/../.." && pwd)"
cd "$ROOT_DIR"

BUILD_DIR="$ROOT_DIR/build"
RESULTS_DIR="$ROOT_DIR/results"

BIN_TAS="$BUILD_DIR/compare_lock"

if [ ! -x "$BIN_TAS" ]; then
    echo "Erreur : binaire introuvable ou non exécutable : $BIN_TAS"
    echo "Lance d'abord 'make' depuis $ROOT_DIR."
    exit 1
fi
if [ ! -x /usr/bin/time ]; then
    echo "Erreur : /usr/bin/time est introuvable." >&2
    exit 1
fi

mkdir -p "$RESULTS_DIR"

THREADS=(1 2 4 8 16 32)
RUNS=5

run_bench(){
    local prog="$1"   # $1 = chemin de l'exécutable
    local csv="$2"    # $2 = nom du fichier CSV de sortie
    local mode="$3"   # $3 = tas/tatas

	echo "threads,run,time" > "$RESULTS_DIR/$csv"

	for n in "${THREADS[@]}"; do
		for ((r = 1; r <= RUNS; r++)); do
			printf "%d,%d," "$n" "$r" >> "$RESULTS_DIR/$csv"
			/usr/bin/time -f "%e" -a -o "$RESULTS_DIR/$csv" "$prog" "$n" "$mode" > /dev/null
		done
	done
	echo "> Terminé : $csv"
}

run_bench "$BIN_TAS" "lock_tas.csv" "tas"
run_bench "$BIN_TAS" "lock_tatas.csv" "tatas"

