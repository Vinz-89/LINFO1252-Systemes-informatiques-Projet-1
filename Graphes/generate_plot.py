#!/usr/bin/env python3
import argparse
import csv
from collections import defaultdict
from pathlib import Path
import numpy as np
import matplotlib.pyplot as plt

"""Génération des graphiques de performance (moyenne + écart-type, axe y à 0)."""


def load_csv_stats(csv_path: Path):
    """dict {lock_name: {threads: (mean, std)}} à partir d'un CSV"""
    grouped = defaultdict(lambda: defaultdict(list))

    with csv_path.open("r", newline="", encoding="utf-8") as f:
        reader = csv.DictReader(f)
        for row in reader:
            lock = row.get("lock", csv_path.stem).strip()
            threads = int(row["threads"])
            time_sec = float(row["time_sec"])
            grouped[lock][threads].append(time_sec)

    stats = {}
    for lock, thread_map in grouped.items():
        stats[lock] = {}
        for t in sorted(thread_map.keys()):
            vals = np.array(thread_map[t], dtype=float)
            stats[lock][t] = (float(np.mean(vals)), float(np.std(vals, ddof=1)) if len(vals) > 1 else 0.0)

    return stats


"""Génère le graph comparatif avec une moyenne et un écart-type pour des résultats plus fiables"""
def plot_lock_comparison(all_stats: dict, out_pdf: Path, title: str, subtitle_info: str):
    fig, ax = plt.subplots(figsize=(8, 5))

    has_data = False
    for lock, thread_stats in sorted(all_stats.items()):
        if not thread_stats:
            continue
        has_data = True
        xs = sorted(thread_stats.keys())
        means = [thread_stats[x][0] for x in xs]
        stds = [thread_stats[x][1] for x in xs]

        ax.errorbar(
            xs,
            means,
            yerr=stds,
            marker="o",
            capsize=4,
            linewidth=1.8,
            label=f"{lock} (moyenne ± écart-type, 5 runs)",
        )

    if not has_data:
        plt.close(fig)
        return

    ax.set_title(f"{title}\n{subtitle_info}", fontsize=11)
    ax.set_xlabel("Nombre de threads (N)", fontsize=10)
    ax.set_ylabel("Temps d'exécution total (secondes)", fontsize=10)
    ax.set_ylim(bottom=0)
    ax.set_xticks([1, 2, 4, 8, 16, 32])
    ax.grid(True, linestyle="--", alpha=0.5)
    ax.legend(loc="best", fontsize=9)

    fig.tight_layout()
    out_pdf.parent.mkdir(parents=True, exist_ok=True)
    fig.savefig(out_pdf, format="pdf")
    plt.close(fig)


def main():
    parser = argparse.ArgumentParser(description="Graphiques de performance depuis les CSV.")
    parser.add_argument("--results-dir", type=Path, default=Path("results"), help="Dossier des CSV")
    parser.add_argument("--out-dir", type=Path, default=Path("results/plots"), help="Dossier de sortie des graph PDF")
    args = parser.parse_args()

	# 1. Tâche 1.4



    # 2. Tâche 2.2 / 2.3 : comparaison des verrous (TAS, TATAS)
    lock_stats = {}
    for csv_name in ["tas_lock.csv", "tatas_lock.csv"]:
        csv_path = args.results_dir / csv_name
        if csv_path.exists():
            parsed = load_csv_stats(csv_path)
            for lock, t_map in parsed.items():
                lock_stats[lock] = t_map

    if lock_stats:
        plot_lock_comparison(
            lock_stats,
            args.out_dir / "tache_2_2_TAS_TATAS.pdf",
            title="Performance des verrous (Tâche 2.2 / 2.3)", # par attente active
            subtitle_info="32768 sections critiques | boucle for(10000) | compilation -O0",
        )
        print(f"> Graphique de comparaison des verrous généré\n{args.out_dir / 'tache_2_2_TAS_TATAS.pdf'}")


if __name__ == "__main__":
    main()
