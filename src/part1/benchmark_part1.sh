#!/usr/bin/env bash

set -euo pipefail

THREADS=(2 4 8 16 32)   # liste contenant les nombres totaux de threads à tester
RUNS=5                  # nombre d'exécutions à faire pour chaque cas

BIN_PHILO="./philosophes"
BIN_PRODCONS="./producer_consumer"
BIN_READWRITE="./reader_writer"

run_bench(){
    local prog="$1"   # $1 = chemin de l'exécutable
    local csv="$2"    # $2 = nom du fichier CSV de sortie
    local mode="$3"   # $3 = single (1 argument) ou split (2 arguments égaux)

    
    echo "threads,run,time" > "$csv"    # crée ou écrase le fichier et écrit les titres des colonnes

    for t in "${THREADS[@]}"; do    # boucle sur les valeurs de la liste threads
        for ((r = 1; r <= RUNS; r++)); do
            printf "%d,%d," "$t" "$r" >> "$csv"    # écrit nombre de threads et numéro du test. >> ajoute à la fin du fichier csv

            if [ "$mode" = "single" ]; then
                /usr/bin/time -f "%e" -a -o "$csv" "$prog" "$t" > /dev/null  # affiche temps réel écoulé en sec, ajoute le résultat à la fin de csv, écrit le temps sur le csv et on ne s'occupe pas du reste du programme
            else
                local half=$((t / 2))   # créer deux groupes de taille égale
                /usr/bin/time -f "%e" -a -o "$csv" "$prog" "$half" "$half" > /dev/null
            fi
        done
    done
    echo "Terminé : $csv"
}
run_bench "$BIN_PHILO" "philosophes.csv" "single"
run_bench "$BIN_PRODCONS" "producer_consumer.csv" "split"
run_bench "$BIN_READWRITE" "reader_writer.csv" "split"