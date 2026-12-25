"""Train a small model with your vibration data. No extra Python package needed.

Example:
  python train_vibration_model.py my_data.csv --out model.h

The model is "logistic regression". It is the smallest useful model.
It gives a number from 0 (normal) to 1 (problem).
"""
import argparse
import math
import random

NAMES = ["rms_x", "rms_y", "rms_z", "peak", "crest"]


def read_csv(path):
    rows = []
    with open(path, encoding="utf-8") as file:
        for line in file:
            parts = line.strip().split(",")
            if len(parts) != 6 or parts[0] == NAMES[0]:
                continue                              # skip titles and broken lines
            try:
                values = [float(part) for part in parts]
            except ValueError:
                continue
            rows.append((values[:5], int(values[5])))
    return rows


def average_and_spread(rows):
    count = len(rows)
    mean = [sum(row[0][i] for row in rows) / count for i in range(5)]
    spread = []
    for i in range(5):
        variance = sum((row[0][i] - mean[i]) ** 2 for row in rows) / count
        spread.append(max(math.sqrt(variance), 1e-6))
    return mean, spread


def predict(model, values):
    total = model["bias"]
    for i in range(5):
        total += model["weight"][i] * (values[i] - model["mean"][i]) / model["std"][i]
    return 1 / (1 + math.exp(-max(-60, min(60, total))))


def train(rows, steps=1500, speed=0.3):
    mean, spread = average_and_spread(rows)
    data = [([(v[i] - mean[i]) / spread[i] for i in range(5)], label) for v, label in rows]
    weight, bias = [0.0] * 5, 0.0
    for _ in range(steps):
        push, push_bias = [0.0] * 5, 0.0
        for values, label in data:
            total = bias + sum(w * v for w, v in zip(weight, values))
            mistake = 1 / (1 + math.exp(-max(-60, min(60, total)))) - label
            for i in range(5):
                push[i] += mistake * values[i]
            push_bias += mistake
        for i in range(5):                           # a small step to a better model
            weight[i] -= speed * (push[i] / len(data) + 0.001 * weight[i])
        bias -= speed * push_bias / len(data)
    return {"mean": mean, "std": spread, "weight": weight, "bias": bias}


def test(model, rows):
    """Count right and wrong answers."""
    result = {"good_ok": 0, "false_alarm": 0, "missed": 0, "found": 0}
    for values, label in rows:
        answer = predict(model, values) > 0.5
        if label == 0:
            result["false_alarm" if answer else "good_ok"] += 1
        else:
            result["found" if answer else "missed"] += 1
    result["accuracy"] = (result["good_ok"] + result["found"]) / len(rows)
    return result


def save_header(model, path):
    def numbers(values):
        return ", ".join(f"{value:.6f}f" for value in values)

    with open(path, "w", encoding="utf-8", newline="\n") as file:
        file.write("// Made by tools/train_vibration_model.py. Do not edit by hand.\n")
        file.write(f"// Inputs: {', '.join(NAMES)}\n#pragma once\n\n")
        file.write("const int MODEL_INPUTS = 5;\n")
        file.write(f"const float MODEL_MEAN[5] = {{{numbers(model['mean'])}}};\n")
        file.write(f"const float MODEL_STD[5] = {{{numbers(model['std'])}}};\n")
        file.write(f"const float MODEL_WEIGHT[5] = {{{numbers(model['weight'])}}};\n")
        file.write(f"const float MODEL_BIAS = {model['bias']:.6f}f;\n")


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("csv")
    parser.add_argument("--out", default="model.h")
    args = parser.parse_args()

    rows = read_csv(args.csv)
    labels = {label for _, label in rows}
    if len(rows) < 40 or labels != {0, 1}:
        raise SystemExit("Need at least 40 lines, with both labels: 0 (normal) and 1 (problem).")

    random.Random(1).shuffle(rows)
    cut = int(len(rows) * 0.75)
    train_rows, test_rows = rows[:cut], rows[cut:]
    print(f"{len(train_rows)} lines for training, {len(test_rows)} lines for the exam.")

    model = train(train_rows)
    result = test(model, test_rows)
    print(f"Exam result: {result['accuracy'] * 100:.0f} % correct")
    print(f"  normal and said normal : {result['good_ok']}")
    print(f"  problem and found it   : {result['found']}")
    print(f"  false alarm            : {result['false_alarm']}")
    print(f"  missed problem         : {result['missed']}")
    save_header(model, args.out)
    print("Saved", args.out)


if __name__ == "__main__":
    main()
