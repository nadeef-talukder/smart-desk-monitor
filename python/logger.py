#!/usr/bin/env python3
"""Log CSV lines from the Smart Desk Monitor Arduino to a timestamped CSV file.

Usage:
    python logger.py --port COM3
    python logger.py --port /dev/ttyACM0 --out data/log.csv

Find your port in Arduino IDE under Tools > Port. Close the IDE's Serial
Monitor first, since only one program can use the port at a time.
"""
import argparse
import csv
import os
import sys
from datetime import datetime

import serial  # pip install pyserial


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("--port", required=True, help="serial port, e.g. COM3 or /dev/ttyACM0")
    p.add_argument("--baud", type=int, default=9600)
    p.add_argument("--out", default="data/log.csv", help="output CSV path")
    args = p.parse_args()

    os.makedirs(os.path.dirname(args.out) or ".", exist_ok=True)
    new_file = not os.path.exists(args.out)

    try:
        ser = serial.Serial(args.port, args.baud, timeout=3)
    except serial.SerialException as e:
        sys.exit(f"Could not open {args.port}: {e}\n"
                 "Is the Serial Monitor still open? Is the port name right?")

    print(f"Logging from {args.port} to {args.out}. Press Ctrl+C to stop.")
    with open(args.out, "a", newline="") as f:
        w = csv.writer(f)
        if new_file:
            w.writerow(["timestamp", "temp_c", "humidity_pct", "light_raw"])
            f.flush()
        try:
            while True:
                line = ser.readline().decode("utf-8", errors="ignore").strip()
                if not line or line.startswith("#"):
                    continue  # skip blanks and Arduino debug lines
                parts = line.split(",")
                if len(parts) != 3:
                    continue
                try:
                    temp, hum, light = float(parts[0]), float(parts[1]), int(parts[2])
                except ValueError:
                    continue  # partial line at startup
                ts = datetime.now().isoformat(timespec="seconds")
                w.writerow([ts, temp, hum, light])
                f.flush()  # so data survives an unplug
                print(f"{ts}  {temp:.1f} C  {hum:.0f} %  light {light}")
        except KeyboardInterrupt:
            print("\nStopped.")
        finally:
            ser.close()


if __name__ == "__main__":
    main()
