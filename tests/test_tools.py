"""Tests for the Python tools. Run:  python -m unittest discover tests"""
import csv
import math
import pathlib
import random
import re
import struct
import sys
import tempfile
import unittest
from datetime import datetime, timedelta

ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "week-12-15-capstone/example-smart-irrigation/analytics"))

import before_after
import check_signature
import device_simulator
import digital_twin_motor
import irrigation_report
import make_sample_vibration_data
import modbus_slave_sim as slave
import modbus_tcp_read
import train_vibration_model as trainer


class ModbusRtu(unittest.TestCase):
    def setUp(self):
        self.registers = [650, 254] + [0] * 18

    def ask(self, *body):
        return slave.handle_request(slave.add_crc(body), 1, self.registers)

    def test_crc_matches_known_example(self):
        self.assertEqual(slave.add_crc([1, 3, 0, 0, 0, 2]).hex(), "010300000002c40b")

    def test_read_two_registers(self):
        answer = self.ask(1, 3, 0, 0, 0, 2)
        self.assertEqual(answer[:3], bytes([1, 3, 4]))
        self.assertEqual(struct.unpack(">HH", answer[3:7]), (650, 254))
        self.assertEqual(slave.crc16(answer), 0)

    def test_write_register(self):
        self.ask(1, 6, 0, 0, 2, 8)
        self.assertEqual(self.registers[0], 520)

    def test_errors(self):
        self.assertEqual(self.ask(1, 3, 0, 99, 0, 1)[1:3], bytes([0x83, 2]))   # no such register
        self.assertEqual(self.ask(1, 5, 0, 0, 0, 0)[1:3], bytes([0x85, 1]))    # unknown function
        self.assertIsNone(self.ask(2, 3, 0, 0, 0, 1))                          # other slave
        self.assertIsNone(slave.handle_request(b"\x01\x03\x00\x00\x00\x02\x00\x00", 1, self.registers))


class ModbusTcp(unittest.TestCase):
    def test_request_and_answer(self):
        self.assertEqual(modbus_tcp_read.make_request(1, 1, 0, 3).hex(), "000100000006010300000003")
        answer = bytes.fromhex("000100000009010306") + struct.pack(">HHH", 451, 7, 1)
        self.assertEqual(modbus_tcp_read.read_answer(answer), [451, 7, 1])
        with self.assertRaises(ValueError):
            modbus_tcp_read.read_answer(bytes.fromhex("000100000003018302"))


class BeforeAfter(unittest.TestCase):
    def days(self, values, start=datetime(2026, 12, 1)):
        return [(start + timedelta(days=d, hours=h), v) for d, v in enumerate(values) for h in range(24)]

    def test_reads_the_csv_of_grafana(self):
        rows = ["sep=,", '"Time","soil"', "2026-12-01 10:00:00,28.3 C", "2026-12-01T11:00:00,29", "2026-12-01 12:00:00,"]
        self.assertEqual(before_after.read_csv(rows),
                         [(datetime(2026, 12, 1, 10), 28.3), (datetime(2026, 12, 1, 11), 29.0)])
        milliseconds = str(int(datetime(2026, 12, 1, 10).timestamp() * 1000))
        self.assertEqual(before_after.read_time(milliseconds), datetime(2026, 12, 1, 10))

    def test_clear_result(self):
        before, after = before_after.compare(self.days([40, 41, 39, 99, 30, 31, 32]), datetime(2026, 12, 4, 9))
        self.assertEqual((before, after), ([40, 41, 39], [30, 31, 32]))      # the day of the change is not used
        self.assertIn("clear result", before_after.judge(before, after))

    def test_careful_answers(self):
        self.assertIn("too short", before_after.judge([40, 41], [30, 31, 32]))
        self.assertIn("Measure longer", before_after.judge([40, 41, 30], [30, 31, 32]))

    def test_half_days_do_not_count(self):
        points = self.days([40, 40, 40]) + [(datetime(2026, 12, 4, h), 5.0) for h in range(6)]
        self.assertEqual(len(before_after.one_number_per_day(points)), 3)

    def test_counter_with_a_restart(self):
        points = [(datetime(2026, 12, 1, h), float(h)) for h in range(12)]                 # 0 to 11
        points += [(datetime(2026, 12, 1, h), float(h - 12)) for h in range(12, 24)]       # restart, again 0 to 11
        day = before_after.one_number_per_day(points, counter=True)
        self.assertEqual(list(day.values()), [22.0])


class Signature(unittest.TestCase):
    def test_known_answer(self):   # RFC 4231, test case 2
        self.assertEqual(check_signature.sign("Jefe", "what do ya want for nothing?"),
                         "5bdcc146bf60754e6a042426089575c75a003f089d2739839dec58b964ec3843")

    def test_changed_message(self):
        good = check_signature.sign("key", "1;pump=on")
        self.assertTrue(check_signature.is_good("key", "1;pump=on", good))
        self.assertFalse(check_signature.is_good("key", "1;pump=off", good))


class MachineLearning(unittest.TestCase):
    def test_model_learns(self):
        rows = [(list(row[:5]), row[5]) for row in make_sample_vibration_data.make_rows(seed=11)]
        model = trainer.train(rows[:220], steps=600)
        self.assertGreater(trainer.test(model, rows[220:])["accuracy"], 0.85)

    def test_header_file(self):
        with tempfile.TemporaryDirectory() as folder:
            path = pathlib.Path(folder) / "model.h"
            trainer.save_header({"mean": [0] * 5, "std": [1] * 5, "weight": [1] * 5, "bias": 0.5}, path)
            self.assertIn("const float MODEL_BIAS = 0.500000f;", path.read_text())


class DigitalTwin(unittest.TestCase):
    def test_finds_fault_and_no_false_alarm(self):
        alarm = digital_twin_motor.run(fault_at=60, show=False)
        self.assertTrue(60 <= alarm <= 75)
        self.assertIsNone(digital_twin_motor.run(fault_at=999, show=False))


class Simulator(unittest.TestCase):
    def test_values(self):
        random.seed(1)
        for kind in ("farm", "factory", "cold"):
            values = device_simulator.make_values(kind, 1, 100)
            self.assertTrue(all(isinstance(v, (int, float)) for v in values.values()))
        self.assertGreater(device_simulator.make_values("cold", 1, 30, 20)["temperature"], 60)
        self.assertLess(device_simulator.make_values("cold", 2, 30, 20)["temperature"], 10)


class Irrigation(unittest.TestCase):
    def test_drying_speed(self):
        points = [(hour, 60 - 0.5 * hour) for hour in range(21)]        # loses 0.5 % per hour
        self.assertAlmostEqual(irrigation_report.drying_speed(points), -0.5)
        self.assertAlmostEqual(irrigation_report.hours_until_dry(points, 35), 30.0)

    def test_after_watering(self):
        points = [(0, 40), (1, 38), (2, 60), (3, 59), (4, 58)]          # watering at hour 2
        self.assertAlmostEqual(irrigation_report.hours_until_dry(points, 35), 23.0)
        self.assertIsNone(irrigation_report.hours_until_dry([(0, 40), (1, 40)], 35))


class PriceSheet(unittest.TestCase):
    """The Excel formulas must give the numbers that are written in business/pricing.md."""

    def setUp(self):
        file = ROOT / "business/templates/price-calculation.csv"
        with open(file, encoding="utf-8-sig", newline="") as f:
            self.rows = list(csv.reader(f))

    def cell(self, name):
        text = self.rows[int(name[1:]) - 1]["ABCDE".index(name[0])]
        return self.calculate(text[1:]) if text.startswith("=") else float(text)

    def calculate(self, formula):
        formula = re.sub(r"([A-E])([0-9]+):[A-E]([0-9]+)", lambda m: ",".join(
            f"{m[1]}{row}" for row in range(int(m[2]), int(m[3]) + 1)), formula)
        formula = re.sub(r"[A-E][0-9]+", lambda m: f"({self.cell(m[0])})", formula)
        return eval(formula, {"__builtins__": {}, "ROUND": round,
                              "SUM": lambda *n: sum(n),
                              "CEILING": lambda n, step: math.ceil(n / step) * step})

    def test_numbers_of_the_lesson(self):
        self.assertAlmostEqual(self.cell("B16"), 10800)
        self.assertAlmostEqual(self.cell("B17"), 12000)
        self.assertAlmostEqual(self.cell("B19"), 3870)
        self.assertAlmostEqual(self.cell("B20"), 29670)
        self.assertEqual(self.cell("B21"), 30000)
        self.assertEqual([self.cell(c) for c in ("B23", "B24", "B25")], [15000, 12000, 3000])
        self.assertEqual(self.cell("B29"), 7.5)


class ReferencePage(unittest.TestCase):
    """GitHub compiles patterns.ino. The page must show the same lines."""

    def test_patterns_are_the_compiled_code(self):
        page = (ROOT / "reference/README.md").read_text(encoding="utf-8")
        sketch = (ROOT / "reference/code/patterns/patterns.ino").read_text(encoding="utf-8")
        code = {line.strip() for line in sketch.splitlines()}
        blocks = re.findall(r"```cpp\n(.*?)```", page, re.S)
        self.assertEqual(len(blocks), 6)
        for line in "".join(blocks).splitlines():
            self.assertIn(line.strip(), code)

    def test_read_code_page_shows_the_compiled_program(self):
        page = (ROOT / "reference/read-code.md").read_text(encoding="utf-8")
        sketch = (ROOT / "reference/code/thermostat/thermostat.ino").read_text(encoding="utf-8")
        self.assertIn("```cpp\n" + sketch.strip() + "\n```", page)
        for line in re.findall(r"^\| `(.+?)` \|", page.split("## 7.")[1], re.M):   # every explained line is in the program
            self.assertIn(line.split(" { ...")[0].split("(...")[0], sketch)

    def test_help_page_uses_the_real_messages(self):
        page = (ROOT / "reference/troubleshooting.md").read_text(encoding="utf-8")
        programs = "".join(f.read_text(encoding="utf-8") for f in ROOT.glob("week-*/**/*.ino"))
        for message in ("No data from the GPS module", "No answer from the meter", "NOT sent:", "FAULT: wire is broken"):
            self.assertIn("`" + message, page)
            self.assertIn('"' + message, programs)


class SafeStart(unittest.TestCase):
    """The ESP32 core 3 and newer ignores digitalWrite before pinMode.
    A relay that turns on with LOW would then start the pump after every power cut."""

    RELAYS = {"PUMP_PIN", "RELAY_PIN", "LOAD_PIN", "ACID_PIN", "BASE_PIN"}

    def test_output_first_then_off(self):
        found = 0
        for folder in ("week-*/**/*", "reference/**/*"):
            for file in sorted(f for f in ROOT.glob(folder) if f.suffix in (".ino", ".h")):
                text = file.read_text(encoding="utf-8")
                for match in re.finditer(r"pinMode\((\w+), OUTPUT\);", text):
                    pin = match.group(1)
                    start = text.rfind("\nvoid ", 0, match.start())       # begin of this function
                    before = text[start:match.start()]
                    self.assertNotIn(f"digitalWrite({pin}", before, file.name)
                    if pin in self.RELAYS:
                        found += 1
                        self.assertNotIn("setPumps(", before, file.name)
                        after = "\n".join(text[match.end():].splitlines()[:3])
                        self.assertRegex(after, rf"digitalWrite\({pin}, \w+_OFF\)|setPumps\(PUMP_NONE\)", file.name)
        self.assertEqual(found, 8)

    def test_relays_and_buzzers_are_on_quiet_pins(self):
        """The chip makes GPIO 40 HIGH at every start, before our program runs.
        GPIO 41 and 42 stay quiet, GPIO 39 is LOW. Source: see reference/README.md."""
        allowed = {name: (41, 42) for name in self.RELAYS} | {"BUZZER_PIN": (39,), "ALARM_PIN": (39,)}
        found = 0
        for file in sorted(f for f in ROOT.rglob("*") if f.suffix in (".ino", ".h", ".md", ".svg")):
            text = file.read_text(encoding="utf-8")
            for line in text.splitlines():
                if "GPIO 40" in line:                   # only a warning, never a wiring
                    self.assertIn("HIGH", line, file.name)
            if file.suffix in (".ino", ".h"):
                code = re.sub(r"//.*", "", text)
                self.assertNotRegex(code, r'(?i)pin\w* = 40\b|\{"[^"]+", 40,', file.name)
                for name, number in re.findall(r"\b(\w+_PIN) = (\d+)", code):
                    if name in allowed:
                        found += 1
                        self.assertIn(int(number), allowed[name], f"{file.name}: {name}")
        self.assertEqual(found, 12)                     # 8 relays and 4 buzzers


if __name__ == "__main__":
    unittest.main()
