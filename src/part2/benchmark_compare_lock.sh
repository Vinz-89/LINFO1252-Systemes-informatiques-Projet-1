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

BUILD_DIR="$ROOT_DIR/build"
RESULTS_DIR="$ROOT_DIR/results"

BIN_TAS="$BUILD_DIR/compare_lock"
OUT_CSV="$RESULTS_DIR/tas_lock.csv"


THREADS_LIST=(1 2 4 8 16 32)
RUNS=5

if [ ! -x "$BIN_TAS" ]; then
    echo "Erreur : binaire introuvable ou non exécutable : $BIN_TAS"
    echo "Lance d'abord 'make' depuis $ROOT_DIR."
    exit 1
fi

# Setup du CSV
mkdir -p "$(dirname "$OUT_CSV")"
echo "lock,threads,run,time_sec" > "$OUT_CSV"

for n in "${THREADS_LIST[@]}"; do
    for r in $(seq 1 "$RUNS"); do
        time_sec="$("$BIN_TAS" "$n")" # on récupère le temps d'exec
        echo "tas,$n,$r,$time_sec" >> "$OUT_CSV"
    done
done



echo "> Benchmark : TAS (2.2) terminé"
echo "$OUT_CSV"
