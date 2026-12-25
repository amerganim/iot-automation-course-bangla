"""Fake IoT devices. Use them when you have no hardware, or to test your server.

Examples:
  python device_simulator.py --password YOUR_PASSWORD
  python device_simulator.py --count 50 --interval 5 --password YOUR_PASSWORD
  python device_simulator.py --type cold --spike 20 --password YOUR_PASSWORD

Every device sends JSON to:  iot/<site>/<device>/telemetry   (measurements)
                             iot/<site>/<device>/health      (is the device OK?)
--spike 20 means: 20 seconds after the start, node01 becomes very hot.
"""
import argparse
import json
import math
import random
import time


def make_values(kind, index, seconds, spike_at=None):
    """Return the measurements of one device at one moment."""
    day = math.sin(2 * math.pi * seconds / 600)     # one "day" is 10 minutes
    noise = random.uniform(-0.3, 0.3)

    if kind == "farm":
        # The soil gets dry for 4 minutes. Then the pump runs for 1 minute.
        rounds, part = divmod(seconds + index * 40, 300)
        pump = part >= 240
        soil = 35 + 25 * (part - 240) / 60 if pump else 60 - 25 * part / 240
        values = {
            "temperature": 30 + 4 * day + noise,
            "humidity": 70 - 12 * day + noise,
            "soil": soil,
            "pump": int(pump),
            "liters": rounds * 30 + max(0, part - 240) * 0.5,
            "tank_ok": 1,
            "sensor_ok": 1,
            "flow_fault": 0,
        }
    elif kind == "factory":
        values = {
            "temperature": 34 + 2 * day + noise,
            "humidity": 60 + noise,
            "vibration": 1.2 + 0.2 * random.random(),
            "pieces": int(seconds / 6),
        }
    else:  # cold room
        values = {
            "temperature": 4 + 0.8 * day + noise,
            "humidity": 85 + noise,
            "door_open": 1 if random.random() < 0.05 else 0,
        }

    if spike_at is not None and index == 1 and seconds >= spike_at:
        values["temperature"] = 65 + noise           # something is wrong!

    values["rssi"] = -55 - index % 25
    values["uptime"] = int(seconds)
    return {name: round(value, 2) for name, value in values.items()}


def make_health(index, seconds):
    """Return the health report of one device (see Week 10)."""
    return {
        "version": "1.0.0",
        "uptime": int(seconds),
        "rssi": -55 - index % 25,
        "free_memory": 210000 - index * 100,
        "waiting": 0,
        "restart_reason": "power on",
    }


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--host", default="localhost", help="address of the MQTT broker")
    parser.add_argument("--port", type=int, default=1883)
    parser.add_argument("--user", default="course")
    parser.add_argument("--password", default="")
    parser.add_argument("--site", default="farm1")
    parser.add_argument("--type", choices=["farm", "factory", "cold"], default="farm")
    parser.add_argument("--count", type=int, default=3, help="number of devices")
    parser.add_argument("--interval", type=float, default=5, help="seconds between messages")
    parser.add_argument("--seconds", type=float, default=0, help="stop after this time (0 = never)")
    parser.add_argument("--spike", type=float, default=None, help="make node01 very hot after this time")
    args = parser.parse_args()

    import paho.mqtt.client as mqtt

    client = mqtt.Client(mqtt.CallbackAPIVersion.VERSION2, client_id=f"simulator-{random.randint(1000, 9999)}")
    if args.user:
        client.username_pw_set(args.user, args.password)
    client.connect(args.host, args.port)
    client.loop_start()

    deadline = time.time() + 10
    while not client.is_connected():
        if time.time() > deadline:
            raise SystemExit("Cannot connect. Check the host, the user name and the password.")
        time.sleep(0.1)
    print(f"Connected. {args.count} devices send data every {args.interval} seconds. Press Ctrl+C to stop.")

    start = time.time()
    next_health = 0
    sent = 0
    try:
        while args.seconds == 0 or time.time() - start < args.seconds:
            seconds = time.time() - start
            for index in range(1, args.count + 1):
                topic = f"iot/{args.site}/node{index:02d}/telemetry"
                values = make_values(args.type, index, seconds, args.spike)
                client.publish(topic, json.dumps(values), qos=1)
                sent += 1
            if seconds >= next_health:               # health report every 30 seconds
                next_health += 30
                for index in range(1, args.count + 1):
                    topic = f"iot/{args.site}/node{index:02d}/health"
                    client.publish(topic, json.dumps(make_health(index, seconds)), qos=1)
            print(f"{int(seconds):5d} s   messages sent: {sent}")
            time.sleep(args.interval)
    except KeyboardInterrupt:
        pass
    client.loop_stop()
    client.disconnect()
    print("Stopped.")


if __name__ == "__main__":
    main()
