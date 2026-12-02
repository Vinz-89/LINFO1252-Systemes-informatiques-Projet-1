#!/usr/bin/env python3
"""Programme python générer en grande partie par IA"""
"""Génération des graphiques de performance (moyenne + écart-type, axe y à 0)."""

import argparse
import csv
from collections import defaultdict
from pathlib import Path
import matplotlib.pyplot as plt
import numpy as np


def _default_label_from_stem(stem: str) -> str:
    """Donne un label clair pour la légende à partir du nom du fichier CSV."""
    if stem.endswith("_tas"):
        return "TAS"
    if stem.endswith("_tatas"):
        return "TATAS"
    return "POSIX"


def load_csv_stats(csv_path: Path, label_override: str | None = None):
    """Lit un CSV 'threads,run,time' et retourne {label: {threads: (mean, std)}}."""
    grouped = defaultdict(lambda: defaultdict(list))
    fallback_label = label_override or _default_label_from_stem(csv_path.stem)

    with csv_path.open("r", newline="", encoding="utf-8") as f:
        reader = csv.DictReader(f)
        for row in reader:
            if not row or "threads" not in row:
                continue

            raw_time = row.get("time")
            if raw_time is None or raw_time.strip() == "":
                raw_time = row.get("time_sec", "")

            if not raw_time.strip():
                continue

            try:
                threads = int(row["threads"].strip())
                time_val = float(raw_time.strip())
            except ValueError:
                print(f"Avertissement : ligne ignorée dans {csv_path.name} : {row}")
                continue

            if time_val < 0:
                print(f"Avertissement : temps négatif ignoré dans {csv_path.name} ({threads} threads) : {time_val}")
                continue

            raw_lock = row.get("lock")
            label = raw_lock.strip() if (raw_lock is not None and raw_lock.strip()) else fallback_label
            grouped[label][threads].append(time_val)

    stats = {}
    for label, thread_map in grouped.items():
        stats[label] = {}
        for t in sorted(thread_map.keys()):
            vals = np.array(thread_map[t], dtype=float)
            mean = float(np.mean(vals))
            std = float(np.std(vals, ddof=1)) if len(vals) > 1 else 0.0
            stats[label][t] = (mean, std)

    return stats


def merge_stats(target: dict, source: dict):
    """Fusionne proprement les statistiques de plusieurs CSV dans un même dictionnaire."""
    for label, thread_map in source.items():
        if not thread_map:
            continue
        target.setdefault(label, {}).update(thread_map)


def plot_curves(all_stats: dict, out_pdf: Path, title: str, subtitle_info: str, xticks=None):
    """Trace une ou plusieurs courbes (moyenne ± écart-type) avec axe y commençant à 0."""
    fig, ax = plt.subplots(figsize=(8, 5))

    has_data = False
    all_threads = set()
    markers = ["o", "s", "^", "D", "v"]

    for idx, (label, thread_stats) in enumerate(all_stats.items()):
        if not thread_stats:
            continue
        has_data = True
        xs = sorted(thread_stats.keys())
        all_threads.update(xs)
        means = [thread_stats[x][0] for x in xs]
        stds = [thread_stats[x][1] for x in xs]

        ax.errorbar(
            xs,
            means,
            yerr=stds,
            marker=markers[idx % len(markers)],
            capsize=4,
            linewidth=1.8,
            label=f"{label} (moyenne ± écart-type, 5 runs)",
        )

    if not has_data:
        plt.close(fig)
        return

    ax.set_title(f"{title}\n{subtitle_info}", fontsize=11)
    ax.set_xlabel("Nombre de threads (N)", fontsize=10)
    ax.set_ylabel("Temps d'exécution total (secondes)", fontsize=10)
    ax.set_ylim(bottom=0)

    if xticks is not None:
        ax.set_xticks(xticks)
    else:
        ax.set_xticks(sorted(all_threads))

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

    # 1. Tâche 1.4 & 2.5 : comparaison POSIX / TAS / TATAS pour chaque programme
    prog_configs = [
        (
            "philosophes",
            "philosophes.pdf",
            "Philosophes (POSIX vs TAS vs TATAS)",
            "1,000,000 cycles/philosophe | compilation -O0",
        ),
        (
            "producer_consumer",
            "producer_consumer.pdf",
            "Producteurs - Consommateurs (POSIX vs TAS vs TATAS)",
            "131072 éléments | buffer=8 | for(10000) | -O0",
        ),
        (
            "reader_writer",
            "reader_writer.pdf",
            "Lecteurs - Écrivains (POSIX vs TAS vs TATAS)",
            "6400 écritures | 25400 lectures | for(10000) | -O0",
        ),
    ]

    variants = [
        ("", "POSIX"),
        ("_tas", "TAS"),
        ("_tatas", "TATAS"),
    ]

    for base_name, pdf_name, title, subtitle in prog_configs:
        combined_stats = {}
        for suffix, label in variants:
            csv_path = args.results_dir / f"{base_name}{suffix}.csv"
            if csv_path.exists():
                parsed = load_csv_stats(csv_path, label_override=label)
                merge_stats(combined_stats, parsed)

        if combined_stats:
            out_file = args.out_dir / pdf_name
            plot_curves(combined_stats, out_file, title=title, subtitle_info=subtitle, xticks=[2, 4, 8, 16, 32])
            print(f"> Graphique généré : {out_file}")

    # 2. Tâche 2.2 & 2.3 : comparaison des verrous TAS et TATAS
    lock_stats = {}
    for csv_name, label in [("lock_tas.csv", "TAS"), ("lock_tatas.csv", "TATAS")]:
        csv_path = args.results_dir / csv_name
        if csv_path.exists():
            parsed = load_csv_stats(csv_path, label_override=label)
            merge_stats(lock_stats, parsed)

    if lock_stats:
        out_file = args.out_dir / "Performance_TAS_TATAS.pdf"
        plot_curves(
            lock_stats,
            out_file,
            title="Performance des verrous (Tâche 2.2 / 2.3)",
            subtitle_info="32768 sections critiques | boucle for(10000) | compilation -O0",
            xticks=[1, 2, 4, 8, 16, 32],
        )
        print(f"> Graphique de comparaison des verrous généré : {out_file}")


if __name__ == "__main__":
    main()
