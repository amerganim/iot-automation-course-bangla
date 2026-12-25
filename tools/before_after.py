"""Did the change really help? Compare the days before and after it.

It needs a CSV file with two columns: time and value. Grafana can make it:
panel menu > Inspect > Data > turn off "Formatted data" > Download CSV.

Examples:
  python before_after.py --demo
  python before_after.py data.csv --change 2026-12-28
  python before_after.py liters.csv --change 2026-12-28 --counter
"""
import argparse
import csv
import random
import re
from datetime import datetime, timedelta


def read_time(text):
    """Understands 2026-12-28, 2026-12-28 10:00:00, 2026-12-28T10:00:00Z and unix time."""
    text = text.strip()
    if text.isdigit():
        stamp = int(text)
        return datetime.fromtimestamp(stamp / 1000 if stamp > 100_000_000_000 else stamp)
    moment = datetime.fromisoformat(text.replace("Z", "+00:00"))
    return moment.astimezone().replace(tzinfo=None) if moment.tzinfo else moment


def read_number(text):
    """'28.3 C' becomes 28.3. An empty field becomes None."""
    found = re.match(r"\s*(-?\d+(?:\.\d+)?)", text)
    return float(found.group(1)) if found else None


def read_csv(lines):
    points = []
    for row in csv.reader(lines):
        if len(row) < 2:
            continue
        try:
            moment = read_time(row[0])
        except ValueError:
            continue                                  # the title line
        value = read_number(row[1])
        if value is not None:
            points.append((moment, value))
    return sorted(points)


def one_number_per_day(points, counter=False):
    """The average of every day. For a counter (liters, kWh): how much was used."""
    days = {}
    hours = {}
    last = None
    for moment, value in points:
        day = moment.date()
        hours.setdefault(day, set()).add(moment.hour)
        if counter:
            # The counter starts from 0 after a restart. So we add only the steps up.
            step = max(0.0, value - last) if last is not None else 0.0
            days.setdefault(day, []).append(step)
            last = value
        else:
            days.setdefault(day, []).append(value)
    return {
        day: sum(values) if counter else sum(values) / len(values)
        for day, values in days.items()
        if len(hours[day]) >= 20                      # half days are not fair
    }


def compare(points, change, counter=False):
    """Returns two lists: the days before and the days after. The day of the change does not count."""
    days = one_number_per_day(points, counter)
    before = [value for day, value in days.items() if day < change.date()]
    after = [value for day, value in days.items() if day > change.date()]
    return before, after


def judge(before, after):
    if min(len(before), len(after)) < 3:
        return "Less than 3 full days on one side. This is too short for a result."
    if max(before) < min(after) or max(after) < min(before):
        return "No day after the change looks like a day before it. This is a clear result."
    return "Some days look the same before and after. Measure longer."


def demo_data():
    """Practice numbers, not real measurements: 7 days before, 7 days after."""
    dice = random.Random(7)
    start = datetime(2026, 12, 1)
    points = []
    for hour in range(15 * 24):
        level = 40 if hour < 7 * 24 + 10 else 33
        points.append((start + timedelta(hours=hour), level + dice.uniform(-6, 6)))
    return points, datetime(2026, 12, 8, 10)


def line(name, days):
    if not days:
        return f"{name} no full day"
    return (f"{name} {len(days)} full days, average {sum(days) / len(days):.1f}"
            f"  (lowest day {min(days):.1f}, highest day {max(days):.1f})")


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("file", nargs="?", help="CSV file with time and value")
    parser.add_argument("--change", help="the day of the change, for example 2026-12-28")
    parser.add_argument("--counter", action="store_true", help="the value only goes up (liters, kWh, pieces)")
    parser.add_argument("--demo", action="store_true", help="use practice numbers")
    args = parser.parse_args()

    if args.demo:
        points, change = demo_data()
    elif args.file and args.change:
        with open(args.file, encoding="utf-8-sig", newline="") as source:
            points = read_csv(source)
        change = read_time(args.change)
    else:
        parser.error("give a CSV file and --change, or use --demo")

    before, after = compare(points, change, args.counter)
    print(line("Before:", before))
    print(line("After: ", after))
    if before and after and sum(before) != 0:
        difference = (sum(after) / len(after)) / (sum(before) / len(before)) - 1
        print(f"Change: {100 * difference:+.1f} %")
    print(judge(before, after))


if __name__ == "__main__":
    main()
