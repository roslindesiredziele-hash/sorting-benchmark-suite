#!/usr/bin/env python3
"""Plot the long-format CSV produced by the sorting benchmark."""

import argparse
from pathlib import Path

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
import pandas as pd

REQUIRED_COLUMNS = {
    "InputSize", "Distribution", "Algorithm",
    "MedianMs", "Q1Ms", "Q3Ms", "IQRMs",
}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--input", type=Path, default=Path("data/data.csv"))
    parser.add_argument("--output-dir", type=Path, default=Path("report"))
    args = parser.parse_args()

    if not args.input.is_file():
        raise SystemExit(f"Benchmark CSV not found: {args.input}")

    data = pd.read_csv(args.input)
    missing = REQUIRED_COLUMNS.difference(data.columns)
    if missing:
        raise SystemExit(
            "CSV does not match the benchmark's long format; missing columns: "
            + ", ".join(sorted(missing))
        )

    for column in ("InputSize", "MedianMs", "Q1Ms", "Q3Ms", "IQRMs"):
        data[column] = pd.to_numeric(data[column], errors="coerce")

    if data[list(REQUIRED_COLUMNS - {"Distribution", "Algorithm"})].isna().any().any():
        raise SystemExit("CSV contains missing or non-numeric benchmark values.")

    if (data["InputSize"] <= 0).any() or (data["MedianMs"] <= 0).any():
        raise SystemExit("InputSize and MedianMs must be positive.")

    args.output_dir.mkdir(parents=True, exist_ok=True)

    for distribution, group in data.groupby("Distribution", sort=True):
        fig, ax = plt.subplots(figsize=(11, 6))

        for algorithm, samples in group.groupby("Algorithm", sort=True):
            samples = samples.sort_values("InputSize")
            lower = (samples["MedianMs"] - samples["Q1Ms"]).clip(lower=0)
            upper = (samples["Q3Ms"] - samples["MedianMs"]).clip(lower=0)

            ax.errorbar(
                samples["InputSize"],
                samples["MedianMs"],
                yerr=[lower, upper],
                marker="o",
                capsize=3,
                linewidth=1.8,
                label=algorithm,
            )

        ax.set_title(f"Sorting performance — {distribution}")
        ax.set_xlabel("Input size (elements)")
        ax.set_ylabel("Median execution time (ms)")
        ax.set_yscale("log")
        ax.grid(True, which="both", linestyle="--", alpha=0.45)
        ax.legend()
        fig.tight_layout()

        safe_name = "".join(
            char if char.isalnum() or char in "-_" else "_"
            for char in str(distribution)
        )
        output = args.output_dir / f"{safe_name}.png"
        fig.savefig(output, dpi=180)
        plt.close(fig)
        print(f"Generated {output}")


if __name__ == "__main__":
    main()
