"""A small digital twin of a motor. No extra package needed.

A digital twin is a copy of a real machine inside the computer.
The twin knows: "With this load, the motor should be 62 C now."
If the real motor is much hotter, something is wrong.

Run:  python digital_twin_motor.py
"""
import argparse
import random


class MotorTwin:
    """Simple heat model. The motor gets warm from load and cools in the air."""

    def __init__(self, air=30.0, full_load_rise=45.0, minutes_to_heat=20.0):
        self.air = air                              # air temperature (C)
        self.full_load_rise = full_load_rise        # how much hotter at 100 % load (C)
        self.minutes_to_heat = minutes_to_heat      # big motor = slow = high number
        self.temperature = air

    def step(self, load, minutes=1.0):
        """load: 0.0 (stopped) to 1.0 (full). Returns the expected temperature."""
        target = self.air + self.full_load_rise * load ** 2
        self.temperature += (target - self.temperature) * min(1.0, minutes / self.minutes_to_heat)
        return self.temperature


def run(fault_at=60, minutes=100, limit=5.0, seed=3, show=True):
    """Return the minute of the first alarm, or None."""
    noise = random.Random(seed)
    twin = MotorTwin()                              # the good motor in the computer
    real = MotorTwin()                              # our practice "real" motor
    first_alarm = None

    for minute in range(1, minutes + 1):
        load = 0.8 if minute % 40 < 30 else 0.3     # the machine works, then rests
        if minute == fault_at:
            real.full_load_rise *= 1.5              # fault: the cooling fan is blocked
        expected = twin.step(load)
        measured = real.step(load) + noise.uniform(-0.8, 0.8)
        difference = measured - expected

        alarm = difference > limit
        if alarm and first_alarm is None:
            first_alarm = minute
        if show and minute % 5 == 0:
            print(f"minute {minute:3d}  load {load:.0%}  twin {expected:5.1f} C  "
                  f"real {measured:5.1f} C  difference {difference:+5.1f}  {'ALARM' if alarm else 'ok'}")
    return first_alarm


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--fault-at", type=int, default=60, help="minute when the fault starts")
    args = parser.parse_args()
    alarm = run(fault_at=args.fault_at)
    if alarm is None:
        print("\nNo alarm. The real motor and the twin stayed close to each other.")
    else:
        print(f"\nThe fault started at minute {args.fault_at}. The twin found it at minute {alarm}.")
