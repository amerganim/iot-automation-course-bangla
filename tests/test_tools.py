"""Tests for the Python tools. Run:  python -m unittest discover tests"""
import pathlib
import random
import struct
import sys
import tempfile
import unittest

ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "week-12-15-capstone/example-smart-irrigation/analytics"))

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


if __name__ == "__main__":
    unittest.main()
