"""Irrigation report: how fast does the soil dry, and when must we water again?

It reads the data from the course server (InfluxDB). No extra package needed.

Example:
  python irrigation_report.py --token YOUR_INFLUX_TOKEN --site farm1 --device node01
"""
import argparse
import csv
import io
import urllib.parse
import urllib.request
from datetime import datetime


def drying_speed(points):
    """points = [(hour, soil percent), ...]. Returns percent per hour.

    We draw the best straight line through the points (linear regression).
    A negative number means: the soil gets dry.
    """
    count = len(points)
    if count < 2:
        return None
    mean_x = sum(x for x, _ in points) / count
    mean_y = sum(y for _, y in points) / count
    bottom = sum((x - mean_x) ** 2 for x, _ in points)
    if bottom == 0:
        return None
    return sum((x - mean_x) * (y - mean_y) for x, y in points) / bottom


def after_last_watering(points):
    """Keep only the points after the soil became wet the last time."""
    start = 0
    for i in range(1, len(points)):
        if points[i][1] > points[i - 1][1] + 5:      # a jump up = watering or rain
            start = i
    return points[start:]


def hours_until_dry(points, limit):
    """Returns the hours until the soil reaches the limit, or None."""
    part = after_last_watering(points)
    speed = drying_speed(part)
    if speed is None or speed >= 0:
        return None                                  # the soil does not get dry
    return max(0.0, (part[-1][1] - limit) / -speed)


def read_influx(url, token, site, device, field, hours):
    flux = f'''from(bucket: "iot")
  |> range(start: -{int(hours)}h)
  |> filter(fn: (r) => r._measurement == "telemetry" and r._field == "{field}")
  |> filter(fn: (r) => r.site == "{site}" and r.device == "{device}")
  |> keep(columns: ["_time", "_value"])
  |> sort(columns: ["_time"])'''
    request = urllib.request.Request(
        url + "/api/v2/query?" + urllib.parse.urlencode({"org": "course"}),
        data=flux.encode(),
        headers={"Authorization": "Token " + token, "Content-Type": "application/vnd.flux", "Accept": "application/csv"},
    )
    with urllib.request.urlopen(request, timeout=20) as answer:
        text = answer.read().decode()
    points = []
    for row in csv.DictReader(io.StringIO(text)):
        if row.get("_time") and row.get("_value"):
            moment = datetime.fromisoformat(row["_time"].replace("Z", "+00:00"))
            points.append((moment.timestamp() / 3600, float(row["_value"])))
    return points


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--url", default="http://localhost:8086")
    parser.add_argument("--token", required=True)
    parser.add_argument("--site", default="farm1")
    parser.add_argument("--device", default="node01")
    parser.add_argument("--hours", type=float, default=72)
    parser.add_argument("--limit", type=float, default=35, help="water again at this soil percent")
    args = parser.parse_args()

    soil = read_influx(args.url, args.token, args.site, args.device, "soil", args.hours)
    if len(soil) < 2:
        raise SystemExit("Not enough data yet.")
    print(f"Messages: {len(soil)}   Soil now: {soil[-1][1]:.0f} %")

    speed = drying_speed(after_last_watering(soil))
    left = hours_until_dry(soil, args.limit)
    if left is None:
        print("The soil is not getting dry now.")
    else:
        print(f"The soil loses {-speed:.2f} % every hour.")
        print(f"Next watering in about {left:.1f} hours.")

    liters = read_influx(args.url, args.token, args.site, args.device, "liters", args.hours)
    if len(liters) >= 2:
        # The counter starts from 0 after a restart. So we add only the steps up.
        used = sum(max(0.0, b[1] - a[1]) for a, b in zip(liters, liters[1:]))
        print(f"Water used in {args.hours:.0f} hours: {used:.0f} liters")


if __name__ == "__main__":
    main()
