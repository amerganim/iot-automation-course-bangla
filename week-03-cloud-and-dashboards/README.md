# Week 3: Cloud and dashboards

[Course home](../README.md) · Before: [Week 2](../week-02-wireless-and-networks/README.md) · Next: [Week 4](../week-04-security/README.md)

**Goal:** You build your own IoT server on your PC. It keeps the data, shows a dashboard, and sends an alert to your phone when something is wrong.

> **বাংলা অনুবাদ**
>
> **লক্ষ্য:** আপনি নিজের পিসিতে নিজের IoT সার্ভার বানাবেন। এটি ডেটা জমা রাখবে, ড্যাশবোর্ড দেখাবে, আর কোনো সমস্যা হলে ফোনে অ্যালার্ট পাঠাবে।

## Plan for this week

| Day | What to do | Time |
|---|---|---|
| 1 | Class 1, parts 1 to 4 | 2 h |
| 2 | Class 1, part 5 and Lab 3.1 with the public broker | 2 h |
| 3 | Class 2, parts 1 to 3. Install Docker. Do Lab 3.2 | 3 h |
| 4 | Class 2, parts 4 and 5. Make your own dashboard panel | 2 h |
| 5 | Class 2, part 6 and Lab 3.3. Then part 7 | 2.5 h |
| 6 | Homework and quiz | 2 h |

## Lessons

1. [Class 1: Professional MQTT messages and relay control](class-1.md)
2. [Class 2: Your own server, dashboard and alerts](class-2.md)
3. [Server guide: install and repair](../server/README.md)

## Labs

| Lab | What you build | Where |
|---|---|---|
| 3.1 | JSON messages, online/offline status, relay control | [w03_lab1_mqtt_telemetry](code/w03_lab1_mqtt_telemetry/w03_lab1_mqtt_telemetry.ino) |
| 3.2 | Your own server with a dashboard | [server folder](../server/README.md) |
| 3.3 | Alerts on your phone | [Class 2, part 6](class-2.md#6-alerts-tell-a-person-only-when-it-matters) |

## Parts for this week

ESP32-S3, 1 relay module (or 1 LED), a PC with 8 GB memory. No ESP32 near you? The [device simulator](../tools/device_simulator.py) sends data like a real device.

> **বাংলা:** ESP32-S3, একটি রিলে মডিউল (অথবা একটি LED) এবং ৮ GB মেমরির একটি পিসি লাগবে। বোর্ড হাতে না থাকলে সিমুলেটর দিয়ে নকল ডিভাইসের ডেটা পাঠিয়ে শিখতে পারবেন।

## New words

| English | বাংলা | Simple meaning |
|---|---|---|
| Telemetry | টেলিমেট্রি | Measurements that a device sends |
| JSON | জেসন | A simple text format for data |
| QoS | কিউওএস | How sure we are that a message arrives |
| Retained message | রিটেইনড মেসেজ | The broker keeps the last message |
| Last Will | লাস্ট উইল | A message the broker sends when a device dies |
| Relay | রিলে | A switch that a small signal can control |
| Docker | ডকার | Runs ready-made programs in boxes |
| Database | ডেটাবেস | A place that keeps data |
| Time series | টাইম সিরিজ | Values with a time |
| Dashboard | ড্যাশবোর্ড | A page with graphs and numbers |
| Alert | অ্যালার্ট | A warning to a person |
| Server | সার্ভার | A computer that works for other devices |

## Homework

1. Put your real temperature sensor (Lab 1.5) into Lab 3.1. See the real value in Grafana.
2. Add a panel to your dashboard: the **lowest** temperature of the last 24 hours. (Tip: change one word in the Flux text.)
3. Start 50 fake devices with the simulator. Does your PC still work well?
4. Write a topic plan for a garment factory with 3 floors and 40 machines per floor.

<details>
<summary>Answer for 4 (উত্তর)</summary>

One good plan: `iot/factory1/f2-m17/telemetry`. Site = `factory1`. Device = `f2-m17` (floor 2, machine 17). The same plan works for a second factory: `iot/factory2/...`.

একটি ভালো পরিকল্পনা: `iot/factory1/f2-m17/telemetry`। এখানে site হলো `factory1`, আর device হলো `f2-m17` (২য় তলা, ১৭ নম্বর মেশিন)। দ্বিতীয় কারখানা হলে শুধু `factory2` লিখলেই চলবে।
</details>

## Checklist: can you do this now?

- [ ] I can write a topic plan for a real site.
- [ ] I can explain QoS, retained message and Last Will.
- [ ] My server starts with one command.
- [ ] I see live data from my board in Grafana.
- [ ] My phone or my PC shows an alert when the temperature is too high.
- [ ] I can control the relay from my PC.

> **বাংলা:** এই সপ্তাহের কাজই আপনার ভবিষ্যৎ ব্যবসার মূল ভিত্তি। গ্রাহক প্রথমে ড্যাশবোর্ড আর অ্যালার্টই দেখতে চান।
