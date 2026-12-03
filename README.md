# LINFO1252 | Systemes informatiques | Projet 1 : Programmation multi-threadée et évaluation de performances


## Structure du projet

```text
P1/
├── graphes/
│ └── generate_plot.py
├── src/
│   ├── part1/
│   │   ├── benchmark_part1.sh
│   │   ├── philosophes.c
│   │   ├── producer_consumer.c
│   │   └── reader_writer.c
│   └── part2/
│       ├── tatas/
│       │   ├── benchmark_tatas.sh
│       │   ├── philosophes_tatas.c
│       │   ├── producer_consumer_tatas.c
│       │   ├── reader_writer_tatas.c
│       │   ├── sem_tatas.h
│       │   └── tatas.h
│       ├── tas/
│       │   ├── benchmark_tas.sh
│       │   ├── philosophes_tas.c
│       │   ├── producer_consumer_tas.c
│       │   ├── reader_writer_tas.c
│       │   ├── sem_tas.h
│       │   └── tas.h
│       ├── benchmark_compare_lock.sh
│       └── compare_lock.c
├── experiments.sh
├── Makefile
├── Rapport.pdf
└── README.md
```


## Compilation
```bash
make
# ou
make all
```
## Exécution des benchmarks & graphiques
```bash
make test
# ou
bash ./experiments.sh

# Regénération des graphiques à partir des fichiers .csv déjà existants
make plots
```


## Utilisation manuelle des exécutables

```bash
./build/philosophes <N>
./build/producer_consumer <P> <C>
./build/reader_writer <L> <E>
```
```bash
./build/compare_lock <N> <tas|tatas>
```
```bash
./build/philosophes_tas <N>
./build/producer_consumer_tas <P> <C>
./build/reader_writer_tas <L> <E>
```
```bash
./build/philosophes_tatas <N>
./build/reader_writer_tatas <L> <E>
./build/producer_consumer_tatas <P> <C>
```
