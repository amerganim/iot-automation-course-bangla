# Week 2: Wireless and networks

[Course home](../README.md) · Before: [Week 1](../week-01-iot-foundations/README.md) · Next: [Week 3](../week-03-cloud-and-dashboards/README.md)

**Goal:** You choose the right network for a farm or a factory. You build Wi-Fi that repairs itself, a radio link without internet, a battery device that sleeps, and you read an industrial sensor with Modbus.

> **বাংলা অনুবাদ**
>
> **লক্ষ্য:** খামার বা কারখানার জন্য সঠিক নেটওয়ার্ক বেছে নিতে শিখবেন। এমন Wi-Fi প্রোগ্রাম বানাবেন যা নিজে নিজে আবার যুক্ত হয়। ইন্টারনেট ছাড়া রেডিও সংযোগ করবেন, ব্যাটারি বাঁচাতে ডিভাইসকে ঘুম পাড়াবেন, আর Modbus দিয়ে শিল্পকারখানার সেন্সর পড়বেন।

## Plan for this week

| Day | What to do | Time |
|---|---|---|
| 1 | Class 1, parts 1 to 4 and Lab 2.1 | 2 h |
| 2 | Class 1, parts 5 to 7 and Labs 2.2, 2.3 | 3 h |
| 3 | Class 2, parts 1 and 2 and Labs 2.4, 2.5 | 3 h |
| 4 | Class 2, parts 3 to 5 and Lab 2.6 | 3 h |
| 5 | Class 2, part 6, homework and quiz | 2 h |

## Lessons

1. [Class 1: Wi-Fi, signal, addresses and ESP-NOW](class-1.md)
2. [Class 2: LoRa, batteries, RS-485 and Modbus](class-2.md)

## Labs

| Lab | What you build | Code |
|---|---|---|
| 2.1 | See all Wi-Fi networks | [w02_lab1_wifi_scan](code/w02_lab1_wifi_scan/w02_lab1_wifi_scan.ino) |
| 2.2 | Wi-Fi that repairs itself | [w02_lab2_wifi_keep_alive](code/w02_lab2_wifi_keep_alive/w02_lab2_wifi_keep_alive.ino) |
| 2.3 | Two boards talk without a router | [sender](code/w02_lab3_espnow_sender/w02_lab3_espnow_sender.ino) and [receiver](code/w02_lab3_espnow_receiver/w02_lab3_espnow_receiver.ino) |
| 2.4 | Long distance radio (LoRa) | [sender](code/w02_lab4_lora_sender/w02_lab4_lora_sender.ino) and [receiver](code/w02_lab4_lora_receiver/w02_lab4_lora_receiver.ino) |
| 2.5 | A device that sleeps | [w02_lab5_deep_sleep](code/w02_lab5_deep_sleep/w02_lab5_deep_sleep.ino) |
| 2.6 | Read an industrial sensor (Modbus) | [w02_lab6_modbus_master](code/w02_lab6_modbus_master/w02_lab6_modbus_master.ino) |

## Parts for this week

- For Labs 2.1, 2.2 and 2.5: only one ESP32-S3.
- For Lab 2.3: two ESP32 boards.
- For Lab 2.4: two ESP32 boards and two LoRa modules with antennas. You can skip this lab and only read it.
- For Lab 2.6: **no extra parts.** Your PC can be the sensor. With a real sensor you need a 3.3 V RS-485 module.

> **বাংলা:** Lab 2.1, 2.2 ও 2.5 এ শুধু একটি ESP32-S3 লাগবে। Lab 2.3 এ দুটি বোর্ড লাগবে। LoRa মডিউল না থাকলে Lab 2.4 শুধু পড়ে নিন। Lab 2.6 এ **বাড়তি কিছু লাগবে না**, আপনার পিসিই সেন্সরের কাজ করবে।

## New words

| English | বাংলা | Simple meaning |
|---|---|---|
| RSSI | সিগন্যালের শক্তি | How strong the radio signal is, in dBm |
| IP address | আইপি ঠিকানা | The address of a device in the network |
| Router / gateway | রাউটার / গেটওয়ে | The door between your network and the internet |
| DNS | ডিএনএস | The phone book of the internet |
| Port | পোর্ট | A door number of a server |
| Mesh | মেশ নেটওয়ার্ক | Devices pass messages to each other |
| Deep sleep | ডিপ স্লিপ | The board sleeps and uses almost no power |
| Airtime | এয়ারটাইম | How long the radio is talking |
| Bus | বাস | One cable that many devices share |
| Master / slave | মাস্টার / স্লেভ | The one who asks / the one who answers |
| Register | রেজিস্টার | A numbered box with one value inside |
| Baud rate | বড রেট | Speed of a serial cable |

## Homework

1. Use Lab 2.1 in 5 places of your home. Write the RSSI in a table. Where is the best place for a device?
2. A soil sensor is awake for 3 seconds with 120 mA. It does this every 10 minutes. In sleep it uses 0.05 mA. The battery is 3000 mAh, and you can use 80% of it. How many days does it work?
3. Change Lab 2.6. When the temperature is over 30 °C, print `ALARM`. Test it with the PC simulator: type `1 301`.
4. A farmer has 4 fields. Each field is 1 km from the house. There is electricity only in the house. Draw a network for this farm.

<details>
<summary>Answers for 2 and 4 (উত্তর)</summary>

**2.** Average current = (3 s × 120 mA + 597 s × 0.05 mA) ÷ 600 s = **0.65 mA**. Usable battery = 3000 × 0.8 = 2400 mAh. 2400 ÷ 0.65 = 3,692 hours = about **154 days**.

গড় কারেন্ট = ০.৬৫ mA। ব্যবহারযোগ্য ব্যাটারি ২৪০০ mAh। তাই প্রায় ৩,৬৯২ ঘণ্টা বা **১৫৪ দিন** চলবে।

**4.** One battery LoRa node in every field. One LoRa receiver (gateway) with Wi-Fi in the house. The gateway sends the data to the server.

প্রতিটি জমিতে ব্যাটারিচালিত একটি LoRa নোড। বাড়িতে Wi-Fi সহ একটি LoRa গেটওয়ে, যা ডেটা সার্ভারে পাঠাবে।
</details>

## Checklist: can you do this now?

- [ ] I can read an RSSI value and say if it is good.
- [ ] I can explain IP address, gateway, DNS and port.
- [ ] My Wi-Fi program connects again after the router was off.
- [ ] I can calculate how long a battery will last.
- [ ] I can explain slave ID, function code and register.
- [ ] I can read a Modbus sensor (or the PC simulator).

> **বাংলা:** Modbus অংশটি ভালো করে শিখুন। বাংলাদেশের কারখানায় এনার্জি মিটার, VFD ও PLC পড়তে এটি সবচেয়ে বেশি কাজে লাগে।
