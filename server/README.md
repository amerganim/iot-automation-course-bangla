# Server guide: install, use and repair

[Course home](../README.md) · Used in [Week 3](../week-03-cloud-and-dashboards/README.md)

This folder has a full IoT server: MQTT broker, database, dashboards and alerts.

> **বাংলা:** এই ফোল্ডারে একটি সম্পূর্ণ IoT সার্ভার আছে: MQTT ব্রোকার, ডেটাবেস, ড্যাশবোর্ড ও অ্যালার্ট।

| Program | Address on your PC | Job |
|---|---|---|
| Mosquitto | port 1883 | MQTT broker |
| Telegraf | no page | takes data from MQTT to the database |
| InfluxDB 2 | [localhost:8086](http://localhost:8086) | database |
| Grafana | [localhost:3000](http://localhost:3000) | dashboards |
| Node-RED | [localhost:1880](http://localhost:1880) | rules and alerts |

## Step 1: Install Docker

- **Windows:** install [Docker Desktop](https://www.docker.com/products/docker-desktop/). Restart the PC. Open Docker Desktop and wait until it says that the engine is running.
- **Raspberry Pi (64-bit) or Ubuntu server:** follow [docs.docker.com/engine/install](https://docs.docker.com/engine/install/).

Docker Desktop is free for learning and for small companies. Read the license on their page before you use it in a big company.

> **বাংলা:** Windows এ Docker Desktop ইনস্টল করে পিসি রিস্টার্ট দিন। এরপর Docker Desktop খুলে ইঞ্জিন চালু হওয়া পর্যন্ত অপেক্ষা করুন।

## Step 2: Get the course files

```powershell
git clone https://github.com/amerganim/iot-automation-course-bangla.git
```

```powershell
cd iot-automation-course-bangla/server
```

No Git? On the GitHub page press **Code > Download ZIP**.

> **বাংলা:** Git দিয়ে কোর্সের ফাইল নামান। Git না থাকলে GitHub পাতায় **Code > Download ZIP** চাপুন।

## Step 3: Make your own passwords

```powershell
Copy-Item settings.example.env settings.env
```

```powershell
notepad settings.env
```

Change `MQTT_PASSWORD`, `ADMIN_PASSWORD` (8 letters or more) and `INFLUX_TOKEN` (a long random text). Do not use spaces or `$` in them.

**Do this before the first start.** InfluxDB and Grafana take the password only one time.

> **বাংলা:** `settings.env` ফাইলে নিজের পাসওয়ার্ড দিন। `ADMIN_PASSWORD` কমপক্ষে ৮ অক্ষরের হবে, আর `INFLUX_TOKEN` হবে লম্বা এলোমেলো লেখা। ফাঁকা জায়গা বা `$` চিহ্ন দেবেন না। **প্রথমবার চালু করার আগেই এটি করুন**, কারণ InfluxDB ও Grafana শুধু একবারই পাসওয়ার্ড নেয়।

## Step 4: Start

```powershell
docker compose --env-file settings.env up -d
```

The first time it downloads some files. This can take 5 to 15 minutes. Check that all five programs run:

```powershell
docker compose --env-file settings.env ps
```

> **বাংলা:** এই কমান্ডে সার্ভার চালু হবে। প্রথমবার ফাইল নামাতে ৫ থেকে ১৫ মিনিট লাগতে পারে। পরের কমান্ডটি দিয়ে দেখুন পাঁচটি প্রোগ্রামই চলছে কি না।

## Step 5: Test with fake devices

Install [Python](https://www.python.org/downloads/) first. In the setup window turn on **Add python.exe to PATH**.

```powershell
python -m pip install paho-mqtt pyserial
```

```powershell
python ../tools/device_simulator.py --password YOUR_PASSWORD
```

Open Grafana. Choose **Dashboards > IoT Course - Overview**.

The simulator has more options:

| Option | Meaning |
|---|---|
| `--type factory` or `--type cold` | other kinds of devices |
| `--count 50` | 50 devices |
| `--spike 10` | after 10 seconds one device becomes very hot |
| `--site shop2` | another site name |

> **বাংলা:** Python ইনস্টল করুন (সেটআপে **Add python.exe to PATH** চালু রাখুন)। সিমুলেটর চালিয়ে Grafana খুলুন। আসল বোর্ড ছাড়াই ড্যাশবোর্ড পরীক্ষা করতে পারবেন।

## Step 6: Connect your ESP32

1. Find the IP address of your PC. Run `ipconfig`. Look for **IPv4 Address**, for example `192.168.0.105`.
2. Write this address as `MQTT_HOST` in `secrets.h`. **Not** `localhost`. For the ESP32, `localhost` means the ESP32 itself.
3. The PC and the ESP32 must be in the same network. The ESP32 needs 2.4 GHz Wi-Fi.

The board cannot connect? Windows Firewall may block it. Open PowerShell as administrator and allow port 1883 for private networks:

```powershell
New-NetFirewallRule -DisplayName "Course MQTT" -Direction Inbound -Protocol TCP -LocalPort 1883 -Action Allow -Profile Private
```

> **বাংলা:** `ipconfig` চালিয়ে পিসির **IPv4 Address** বের করুন এবং `secrets.h` এ `MQTT_HOST` হিসেবে লিখুন। `localhost` লিখবেন না, কারণ ESP32 এর কাছে `localhost` মানে ESP32 নিজেই। পিসি ও ESP32 একই নেটওয়ার্কে থাকতে হবে এবং Wi-Fi ২.৪ GHz হতে হবে। যুক্ত না হলে ফায়ারওয়ালে 1883 পোর্টের অনুমতি দিন।

## Stop, start and save

| You want to | Command |
|---|---|
| Stop. The data stays | `docker compose --env-file settings.env down` |
| Start again | `docker compose --env-file settings.env up -d` |
| See messages of one program | `docker compose --env-file settings.env logs --tail 50 nodered` |
| Delete **all data** and start from zero | `docker compose --env-file settings.env down -v` |

**Backup of the database.** Do this every week for a real customer. The first command makes the backup. The second one copies it to your folder.

```powershell
docker compose --env-file settings.env exec influxdb sh -c 'influx backup /tmp/backup -t $DOCKER_INFLUXDB_INIT_ADMIN_TOKEN'
```

```powershell
docker compose --env-file settings.env cp influxdb:/tmp/backup ./backup
```

> **বাংলা:** `down` দিলে সার্ভার বন্ধ হয়, কিন্তু ডেটা থাকে। `down -v` দিলে **সব ডেটা মুছে যায়**, তাই সাবধান। আসল গ্রাহকের ক্ষেত্রে প্রতি সপ্তাহে ডেটাবেসের ব্যাকআপ নিন।

## Problems and answers

| Problem | What to do |
|---|---|
| `docker` is not recognized | Install Docker Desktop. Open a new terminal |
| `port is already allocated` | Another program uses this port. Close it, or change the first number in `docker-compose.yml`, for example `"3001:3000"` |
| I changed the password but the old one still works | The programs saved the old one. Start from zero with `down -v` (this deletes all data) |
| MQTT says `not authorised` | The user name or password is wrong |
| Grafana is empty | Is the simulator running? Choose "Last 15 minutes" at the top right |
| I changed a file in `node-red/` but nothing happened | The flow is copied only at the first start. Change it in the browser and press **Deploy** |

The device does not connect, or Grafana shows no data? See [MQTT](../reference/troubleshooting.md#7-mqtt) and [server and dashboard](../reference/troubleshooting.md#10-server-and-dashboard).

> **বাংলা:**
> - পোর্ট ব্যস্ত দেখালে অন্য প্রোগ্রাম বন্ধ করুন অথবা `docker-compose.yml` এ প্রথম সংখ্যাটি বদলান।
> - পাসওয়ার্ড বদলালেও পুরনোটি কাজ করলে `down -v` দিয়ে শূন্য থেকে শুরু করুন (সব ডেটা মুছে যাবে)।
> - Grafana খালি দেখালে সিমুলেটর চলছে কি না দেখুন এবং উপরে ডানে "Last 15 minutes" বাছাই করুন।

## Before you put this server on the internet

This setup is for your home or a closed factory network. Port 1883 has **no encryption**. For the internet you need more: TLS on port 8883, a firewall, automatic updates and backups. Learn this in [Week 4](../week-04-security/README.md) first. For a small project, a ready service like HiveMQ Cloud is easier and safer.

> **বাংলা:** এই সেটআপ বাসা বা কারখানার ভিতরের নেটওয়ার্কের জন্য। 1883 পোর্টে **কোনো এনক্রিপশন নেই**। ইন্টারনেটে দেওয়ার আগে TLS, ফায়ারওয়াল, আপডেট ও ব্যাকআপ লাগবে। আগে [Week 4](../week-04-security/README.md) শিখুন। ছোট প্রজেক্টে HiveMQ Cloud এর মতো তৈরি সার্ভিস সহজ ও নিরাপদ।
