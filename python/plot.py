#!/usr/bin/env python3
"""Plot a log produced by logger.py.

Usage:
    python plot.py data/log.csv
    python plot.py data/log.csv --save plot.png
"""
import argparse

import matplotlib.pyplot as plt
import pandas as pd


def main():
    p = argparse.ArgumentParser()
    p.add_argument("csv", help="path to the log CSV")
    p.add_argument("--save", help="save to this image file instead of opening a window")
    args = p.parse_args()

    df = pd.read_csv(args.csv, parse_dates=["timestamp"])
    if df.empty:
        raise SystemExit("The log file has no data rows yet.")

    fig, axes = plt.subplots(3, 1, figsize=(10, 8), sharex=True)
    axes[0].plot(df["timestamp"], df["temp_c"], color="tab:red")
    axes[0].set_ylabel("Temperature (C)")
    axes[1].plot(df["timestamp"], df["humidity_pct"], color="tab:blue")
    axes[1].set_ylabel("Humidity (%)")
    axes[2].plot(df["timestamp"], df["light_raw"], color="tab:orange")
    axes[2].set_ylabel("Light (raw 0-1023)")
    axes[2].set_xlabel("Time")
    for ax in axes:
        ax.grid(alpha=0.3)
    fig.suptitle("Smart Desk Environment Monitor")
    fig.autofmt_xdate()
    fig.tight_layout()

    if args.save:
        fig.savefig(args.save, dpi=150)
        print(f"Saved {args.save}")
    else:
        plt.show()


if __name__ == "__main__":
    main()
