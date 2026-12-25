"""Makes practice data for Lab 5. The data is NOT from a real machine.

Use it to learn the steps. For a real machine, collect real data with Lab 5.2.
"""
import random
import sys


def make_rows(count=150, seed=7):
    maker = random.Random(seed)
    rows = []
    for label in (0, 1):
        for _ in range(count):
            strength = maker.gauss(0.32, 0.07) if label == 0 else maker.gauss(0.62, 0.17)
            strength = max(strength, 0.08)
            crest = maker.gauss(3.0, 0.35) if label == 0 else maker.gauss(3.9, 0.6)
            crest = max(crest, 1.8)
            x = strength * maker.uniform(0.8, 1.2)
            y = strength * maker.uniform(0.6, 1.0)
            z = strength * maker.uniform(0.3, 0.6)
            total = (x * x + y * y + z * z) ** 0.5
            rows.append((x, y, z, total * crest, crest, label))
    maker.shuffle(rows)
    return rows


if __name__ == "__main__":
    path = sys.argv[1] if len(sys.argv) > 1 else "vibration_sample.csv"
    with open(path, "w", newline="\n") as file:
        file.write("rms_x,rms_y,rms_z,peak,crest,label\n")
        for row in make_rows():
            file.write("%.4f,%.4f,%.4f,%.4f,%.3f,%d\n" % row)
    print("Saved", path)
