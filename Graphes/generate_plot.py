#!/usr/bin/env python3
import argparse
import csv
from collections import defaultdict
from pathlib import Path
import matplotlib.pyplot as plt
import numpy as np


def read_csv(path):
    """Retourne list {nb_threads: (moyenne, ecart_type)} pour un fichier CSV."""
    data = defaultdict(list)

    with open(path, newline="", encoding="utf-8") as f:
        for row in csv.DictReader(f):
            try:
                t = int(row["threads"])
                val = float(row["time"])
            except (KeyError, ValueError):
                continue
            if val < 0:
                print(f"Temps négatif ignoré dans {path.name} ({t} threads) : {val}")
                continue

            data[t].append(val)

    stats = {}
    for t in sorted(data):
        vals = np.array(data[t])
        std = float(np.std(vals, ddof=1)) if len(vals) > 1 else 0.0
        stats[t] = (float(np.mean(vals)), std)
    return stats


def make_plot(series, out_path, title, subtitle, xticks):
    """Genère le graph en format pdf"""
    if not series:
        return

    fig, ax = plt.subplots(figsize=(8, 5))
    markers = ["o", "s", "^", "D"]

    for i, (label, stats) in enumerate(series.items()):
        xs = sorted(stats)
        means = [stats[x][0] for x in xs]
        stds = [stats[x][1] for x in xs]

        ax.errorbar(
            xs, means, yerr=stds,
            marker=markers[i % len(markers)],
            capsize=4, linewidth=1.8,
            label=f"{label} (moyenne ± écart-type, 5 runs)"
        )

    ax.set_title(f"{title}\n{subtitle}", fontsize=11)
    ax.set_xlabel("Nombre de threads (N)", fontsize=10)
    ax.set_ylabel("Temps d'exécution total (secondes)", fontsize=10)
    ax.set_ylim(bottom=0)
    ax.set_xticks(xticks)
    ax.grid(True, linestyle="--", alpha=0.5)
    ax.legend(loc="best", fontsize=9)

    fig.tight_layout()
    out_path.parent.mkdir(parents=True, exist_ok=True)
    fig.savefig(out_path, format="pdf")
    plt.close(fig)
    print(f"> Graphique généré : {out_path}")

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--results-dir", type=Path, default=Path("results"))
    parser.add_argument("--out-dir", type=Path, default=Path("results/plots"))
    args = parser.parse_args()

    # Tâche 1.4 & 2.5 : comparaison POSIX / TAS / TATAS
    programmes = [
        ("philosophes", "philosophes.pdf", "Philosophes (POSIX vs TAS vs TATAS)", "1,000,000 cycles/philosophe | compilation -O0"),
        ("producer_consumer", "producer_consumer.pdf", "Producteurs - Consommateurs (POSIX vs TAS vs TATAS)", "131072 éléments | buffer=8 | for(10000) | -O0"),
        ("reader_writer", "reader_writer.pdf", "Lecteurs - Écrivains (POSIX vs TAS vs TATAS)", "6400 écritures | 25400 lectures | for(10000) | -O0"),
    ]

    for base, pdf_name, title, subtitle in programmes:
        series = {}
        for suffix, label in [("", "POSIX"), ("_tas", "TAS"), ("_tatas", "TATAS")]:
            csv_file = args.results_dir / f"{base}{suffix}.csv"
            if csv_file.exists():
                series[label] = read_csv(csv_file)

        make_plot(series, args.out_dir / pdf_name, title, subtitle, [2, 4, 8, 16, 32])

    # Tâche 2.2 & 2.3 : verrous TAS vs TATAS
    locks = {}
    for csv_name, label in [("lock_tas.csv", "TAS"), ("lock_tatas.csv", "TATAS")]:
        csv_file = args.results_dir / csv_name
        if csv_file.exists():
            locks[label] = read_csv(csv_file)
    make_plot(
        locks,
        args.out_dir / "Performance_TAS_TATAS.pdf",
        "Performance des verrous (Tâche 2.2 / 2.3)",
        "32768 sections critiques | boucle for(10000) | compilation -O0",
        [1, 2, 4, 8, 16, 32],
    )



if __name__ == "__main__":
    main()
