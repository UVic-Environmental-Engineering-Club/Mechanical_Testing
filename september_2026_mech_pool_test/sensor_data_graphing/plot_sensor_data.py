#!/usr/bin/env python3
"""Parse and graph the glider sensor serial log."""

from __future__ import annotations

import argparse
import re
from pathlib import Path

import matplotlib.pyplot as plt


NUMBER_RE = re.compile(r"(?<![\w.])[+-]?(?:\d+(?:\.\d*)?|\.\d+)(?![\w.])")


def parse_sensor_data(text: str) -> tuple[list[dict[str, float]], int]:
    """Recover plausible readings from a noisy, partially concatenated log.

    The labels are too corrupted to depend on spelling. Instead, readings are
    recognized by their fixed numeric order and physical ranges.
    """
    numbers = [float(match.group()) for match in NUMBER_RE.finditer(text)]
    readings: list[dict[str, float]] = []
    cursor = 0
    skipped = 0

    while cursor < len(numbers) - 2:
        temperature, humidity, pressure = numbers[cursor : cursor + 3]
        if 10 <= temperature <= 40 and 0 <= humidity <= 100 and 20_000 <= pressure <= 110_000:
            readings.append(
                {
                    "temperature": temperature,
                    "humidity": humidity,
                    "pressure": pressure,
                }
            )
            cursor += 3
        else:
            skipped += 1
            cursor += 1

    skipped += len(numbers) - cursor
    return readings, skipped


def plot_sensor_data(
    readings: list[dict[str, float]], output: Path | None, show: bool = True
) -> None:
    """Plot all recovered sensor channels against sample number."""
    samples = range(1, len(readings) + 1)
    temperature = [reading["temperature"] for reading in readings]
    humidity = [reading["humidity"] for reading in readings]
    pressure = [reading["pressure"] for reading in readings]

    figure, axes = plt.subplots(3, 1, sharex=True, figsize=(12, 9), constrained_layout=True)
    figure.suptitle("Glider sensor data")

    axes[0].plot(samples, temperature, color="tab:red", linewidth=0.8)
    axes[0].set_ylabel("Temperature (C)")
    axes[0].grid(alpha=0.25)

    axes[1].plot(samples, humidity, color="tab:blue", linewidth=0.8)
    axes[1].set_ylabel("Humidity (%)")
    axes[1].grid(alpha=0.25)

    axes[2].plot(samples, pressure, color="tab:green", linewidth=0.8)
    axes[2].set_ylabel("Pressure (Pa)")
    axes[2].set_xlabel("Recovered sample")
    axes[2].grid(alpha=0.25)

    if output is not None:
        figure.savefig(output, dpi=160)
        print(f"Saved graph to {output}")
    if show:
        plt.show()


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "input_file",
        nargs="?",
        type=Path,
        default=Path("glider_sensors_serial.txt"),
        help="sensor log to parse (default: glider_sensors_serial.txt)",
    )
    parser.add_argument(
        "-o",
        "--output",
        type=Path,
        help="also save the graph as an image",
    )
    parser.add_argument(
        "--no-show",
        action="store_true",
        help="save without opening the interactive plot window",
    )
    args = parser.parse_args()

    text = args.input_file.read_text(encoding="utf-8", errors="replace")
    readings, skipped = parse_sensor_data(text)
    if not readings:
        raise SystemExit("No plausible sensor readings were found.")

    print(f"Recovered {len(readings)} readings; skipped {skipped} malformed numeric values.")
    plot_sensor_data(readings, args.output, show=not args.no_show)


if __name__ == "__main__":
    main()