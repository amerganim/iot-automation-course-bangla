"""End-to-end test of the course server.

It sends data like a real device. Then it checks every part of the chain:
  MQTT broker -> Telegraf -> InfluxDB -> Grafana      and      Node-RED -> alert

Start the server first (see server/README.md). Then run:
  python tests/server_test.py --settings server/settings.env
"""
import argparse
import base64
import csv
import io
import json
import pathlib
import subprocess
import sys
import time
import urllib.error
import urllib.request

import paho.mqtt.client as mqtt

ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "week-12-15-capstone/example-smart-irrigation/analytics"))
import irrigation_report

SITE = f"test{int(time.time())}"          # a new site name for every test
problems = []


def check(name, ok, details=""):
    print(("OK      " if ok else "FAILED  ") + name + (f"   {details}" if details else ""))
    if not ok:
        problems.append(name)


def read_settings(path):
    settings = {}
    for line in pathlib.Path(path).read_text().splitlines():
        if "=" in line and not line.startswith("#"):
            name, value = line.split("=", 1)
            settings[name.strip()] = value.strip()
    return settings


def call(url, body=None, headers=None):
    request = urllib.request.Request(url, data=body, headers=headers or {})
    with urllib.request.urlopen(request, timeout=20) as answer:
        return answer.read().decode()


def ask_influx(settings, flux):
    text = call("http://localhost:8086/api/v2/query?org=course", flux.encode(),
                {"Authorization": "Token " + settings["INFLUX_TOKEN"],
                 "Content-Type": "application/vnd.flux", "Accept": "application/csv"})
    return [row for row in csv.DictReader(io.StringIO(text)) if row.get("_time") or row.get("_value")]


def wait_for(function, seconds=40):
    """Try again and again until the answer is not empty."""
    end = time.time() + seconds
    while time.time() < end:
        try:
            result = function()
            if result:
                return result
        except (urllib.error.URLError, ConnectionError, KeyError):
            pass
        time.sleep(1)
    return None


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--settings", default=str(ROOT / "server/settings.env"))
    settings = read_settings(parser.parse_args().settings)

    # 1) The broker must refuse people without a password
    answers = []
    stranger = mqtt.Client(mqtt.CallbackAPIVersion.VERSION2, client_id="stranger")
    stranger.on_connect = lambda c, u, f, code, p: answers.append(code.is_failure)
    stranger.connect("localhost", 1883)
    stranger.loop_start()
    wait_for(lambda: answers, 10)
    stranger.loop_stop()
    check("Broker refuses a device without a password", bool(answers) and answers[0])

    # 2) Listen for alerts. Then send data with the simulator, and one old message.
    alerts = []
    client = mqtt.Client(mqtt.CallbackAPIVersion.VERSION2, client_id="server-test")
    client.username_pw_set(settings["MQTT_USER"], settings["MQTT_PASSWORD"])
    client.on_message = lambda c, u, message: alerts.append((message.topic, json.loads(message.payload)))
    client.connect("localhost", 1883)
    client.loop_start()
    check("Broker accepts the right password", bool(wait_for(client.is_connected, 10)))
    client.subscribe(f"iot/{SITE}/+/alert", qos=1)

    old_time = int(time.time()) - 3600
    old_message = {"ts": old_time, "temperature": 75, "soil": 44}       # hot, but one hour ago
    client.publish(f"iot/{SITE}/node09/history", json.dumps(old_message), qos=1)
    client.publish(f"iot/{SITE}/node08/status", "offline", qos=1)
    client.publish(f"iot/{SITE}/node07/history", json.dumps({"ts": int(time.time()), "tank_ok": 0}), qos=1)
    cold_room = {"ts": int(time.time()), "temperature": 9.5, "sensor_ok": 1, "alarm": 1}      # Lab 8.2
    client.publish(f"iot/{SITE}/node06/history", json.dumps(cold_room), qos=1)

    simulator = subprocess.run(
        [sys.executable, str(ROOT / "tools/device_simulator.py"), "--user", settings["MQTT_USER"],
         "--password", settings["MQTT_PASSWORD"], "--site", SITE, "--count", "3",
         "--interval", "1", "--seconds", "15", "--spike", "6"], capture_output=True, text=True)
    check("Simulator sends data", simulator.returncode == 0, simulator.stderr[-300:])

    # 3) Is the data in the database?
    start = f'from(bucket: "iot") |> range(start: -2h) |> filter(fn: (r) => r.site == "{SITE}")'
    rows = wait_for(lambda: ask_influx(settings, start + ' |> filter(fn: (r) => r._measurement == "telemetry"'
                    ' and r._field == "temperature" and r.device == "node01") |> max()'))
    check("Data is in InfluxDB (temperature of node01)", bool(rows) and float(rows[0]["_value"]) > 60,
          f"highest value: {rows[0]['_value'] if rows else 'nothing'}")

    rows = wait_for(lambda: ask_influx(settings, start + ' |> filter(fn: (r) => r._measurement == "telemetry"'
                    ' and r._field == "temperature" and r.device == "node09")'))
    good = bool(rows) and time.strftime("%Y-%m-%dT%H:%M:%SZ", time.gmtime(old_time)) == rows[0]["_time"]
    check("Old data keeps its own time", good, rows[0]["_time"] if rows else "nothing")

    rows = wait_for(lambda: ask_influx(settings, start + ' |> filter(fn: (r) => r._measurement == "health"'
                    ' and r._field == "version") |> last()'))
    check("Health reports are in InfluxDB", bool(rows) and rows[0]["_value"] == "1.0.0")

    # The question from Week 3, Class 2: the highest temperature of the last 24 hours
    rows = ask_influx(settings, '''from(bucket: "iot")
  |> range(start: -24h)
  |> filter(fn: (r) => r._measurement == "telemetry" and r._field == "temperature")
  |> max()''')
    check("The Flux question from the lesson works", any(r["device"] == "node01" for r in rows), f"{len(rows)} devices")

    # The question from Week 14: how many messages arrived?
    rows = ask_influx(settings, '''from(bucket: "iot")
  |> range(start: -7d)
  |> filter(fn: (r) => r._measurement == "telemetry" and r._field == "soil")
  |> count()''')
    counted = [int(r["_value"]) for r in rows if r["site"] == SITE and r["device"] == "node01"]
    check("The counting question from Week 14 works", bool(counted) and counted[0] >= 5, f"{counted}")

    # 4) Node-RED: one alert for every problem. No alert for old data.
    wait_for(lambda: len(alerts) >= 4, 20)
    found = sorted((topic.split("/")[2], a["rule"], a["level"]) for topic, a in alerts)
    wanted = [("node01", "hot", "high"), ("node06", "alarm", "high"),
              ("node07", "tank", "high"), ("node08", "offline", "high")]
    check("Node-RED sends the right alerts", found == wanted, "; ".join(a["text"] for _, a in alerts) or "no alert")

    # 5) Grafana: are the dashboards there, and does every panel find data?
    login = base64.b64encode(f"{settings['ADMIN_USER']}:{settings['ADMIN_PASSWORD']}".encode()).decode()
    headers = {"Authorization": "Basic " + login, "Content-Type": "application/json"}
    grafana = "http://localhost:3000"
    boards = wait_for(lambda: json.loads(call(grafana + "/api/search?tag=iot-course", headers=headers)), 60) or []
    check("Grafana has 3 dashboards", len(boards) == 3, ", ".join(b["title"] for b in boards))

    for board in boards:
        dashboard = json.loads(call(f"{grafana}/api/dashboards/uid/{board['uid']}", headers=headers))["dashboard"]
        for panel in dashboard["panels"]:
            query = dict(panel["targets"][0])
            query["query"] = query["query"].replace("${site:regex}", SITE).replace("${device:regex}", ".*")
            query.update({"intervalMs": 10000, "maxDataPoints": 500})
            body = json.dumps({"from": "now-1h", "to": "now", "queries": [query]}).encode()
            try:
                result = json.loads(call(grafana + "/api/ds/query", body, headers))["results"]["A"]
                frames = [f for f in result.get("frames", []) if f["data"]["values"] and f["data"]["values"][0]]
                check(f"Panel: {board['title']} / {panel['title']}", bool(frames), result.get("error", ""))
            except urllib.error.HTTPError as error:
                check(f"Panel: {board['title']} / {panel['title']}", False, error.read().decode()[:300])

    # 6) The irrigation report of the capstone can read the data
    soil = irrigation_report.read_influx("http://localhost:8086", settings["INFLUX_TOKEN"], SITE, "node01", "soil", 2)
    speed = irrigation_report.drying_speed(irrigation_report.after_last_watering(soil))
    check("Irrigation report reads the soil data", len(soil) >= 5 and speed is not None and speed < 0,
          f"{len(soil)} values, {speed} % per hour")

    client.loop_stop()
    client.disconnect()
    print(f"\n{len(problems)} problems" if problems else "\nEverything works.")
    sys.exit(1 if problems else 0)


if __name__ == "__main__":
    main()
