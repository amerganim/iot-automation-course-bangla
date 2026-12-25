# Week 7: Smart factory

[Course home](../README.md) · Before: [Week 6](../week-06-precision-agriculture/README.md) · Next: [Week 8](../week-08-logistics-and-garments/README.md)

**Goal:** You connect an old machine to a modern dashboard. You can speak with factory engineers in their own words: PLC, 24 V, OEE, Modbus, VFD.

> **বাংলা অনুবাদ**
>
> **লক্ষ্য:** আপনি একটি পুরনো মেশিনকে আধুনিক ড্যাশবোর্ডের সাথে যুক্ত করবেন। কারখানার ইঞ্জিনিয়ারদের সাথে তাদের ভাষাতেই কথা বলতে পারবেন: PLC, ২৪ ভোল্ট, OEE, Modbus, VFD।

## Plan for this week

| Day | What to do | Time |
|---|---|---|
| 1 | Class 1, parts 1 and 2. Install CODESYS and look around | 2.5 h |
| 2 | Class 1, part 3 (24 V sensors). Learn the wire colors | 1.5 h |
| 3 | Class 1, parts 4 and 5 and Lab 7.1 | 3 h |
| 4 | Class 2, parts 1 and 2 and Lab 7.2 | 2.5 h |
| 5 | Class 2, parts 3 to 5 | 2 h |
| 6 | Class 2, parts 6 to 8 and Lab 7.3. Homework | 3 h |

## Lessons

1. [Class 1: Factory levels, 24 V sensors and OEE](class-1.md)
2. [Class 2: SCADA, maintenance, motors and digital twin](class-2.md)

## Labs

| Lab | What you build | Code |
|---|---|---|
| 7.1 | Production counter with OEE | [w07_lab1_production_oee](code/w07_lab1_production_oee/w07_lab1_production_oee.ino) |
| 7.2 | A Modbus TCP device for SCADA | [w07_lab2_modbus_tcp_server](code/w07_lab2_modbus_tcp_server/w07_lab2_modbus_tcp_server.ino) |
| 7.3 | Digital twin of a motor (PC only) | [digital_twin_motor.py](../tools/digital_twin_motor.py) |

## Parts for this week

ESP32-S3, 2 push buttons, 1 switch (or a wire).

**For real 24 V practice (recommended if you want factory work):** a 24 V DC power supply (1 to 2 A, from a good company), an inductive proximity sensor, an optocoupler module, a 24 V relay.

> **বাংলা:** ল্যাবের জন্য ESP32-S3, ২টি বোতাম ও ১টি সুইচ যথেষ্ট। কারখানায় কাজ করতে চাইলে আসল ২৪ ভোল্ট অনুশীলনের জন্য কিনুন: ভালো কোম্পানির ২৪ ভোল্ট DC পাওয়ার সাপ্লাই, একটি ইন্ডাকটিভ প্রক্সিমিটি সেন্সর, অপটোকাপলার মডিউল ও ২৪ ভোল্ট রিলে।

## New words

| English | বাংলা | Simple meaning |
|---|---|---|
| PLC | পিএলসি | The strong computer that controls a machine |
| HMI | এইচএমআই | The touch screen on a machine |
| SCADA | স্ক্যাডা | A control room program for many machines |
| MES | এমইএস | Software that plans and follows production |
| ERP | ইআরপি | Software for the whole company: orders, money, stock |
| OEE | ওইই | One number: how well do we use the machine? |
| Optocoupler | অপটোকাপলার | Sends a signal with light, without a wire connection |
| Retrofit | রেট্রোফিট | Make an old machine smart |
| Downtime | ডাউনটাইম | Time when the machine is stopped |
| VFD | ভিএফডি | A box that changes the speed of a motor |
| PID | পিআইডি | A method to hold a value steady |
| Digital twin | ডিজিটাল টুইন | A copy of a machine inside the computer |
| Emergency stop | ইমার্জেন্সি স্টপ | The red button that stops everything |

## Homework

1. A machine must work 600 minutes. It worked 480 minutes. Best speed: 3 seconds per piece. It made 8,000 pieces, and 7,600 were good. Calculate A, P, Q and OEE.
2. Install CODESYS. Make the start/stop program from Class 1 and run it in simulation.
3. Change `--fault-at` in the digital twin to 20 and to 90. When does the twin find the fault?
4. Look at one machine near you (rice mill, lathe, printing press, sewing machine). Write: how could you know that it is running, **without** opening its control box? Find 3 ways.

<details>
<summary>Answers for 1 and 4 (উত্তর)</summary>

**1.** A = 480 ÷ 600 = 80%. P = 3 × 8,000 ÷ (480 × 60) = 83.3%. Q = 7,600 ÷ 8,000 = 95%. OEE = 0.80 × 0.833 × 0.95 = **63.3%**.

**4.** A current clamp around the motor cable. A vibration sensor on the body. A light sensor on the green tower light. All three do not touch the machine's own control. (মোটরের তারে কারেন্ট ক্ল্যাম্প, গায়ে কম্পন সেন্সর, সবুজ বাতিতে আলোর সেন্সর। তিনটির কোনোটিই মেশিনের নিজের কন্ট্রোলে হাত দেয় না।)
</details>

## Checklist: can you do this now?

- [ ] I can draw the five levels of a factory.
- [ ] I know when to use a PLC and when an ESP32 is enough.
- [ ] I can tell PNP from NPN with the wire colors and a multimeter.
- [ ] I can calculate OEE and explain it to a manager.
- [ ] My PC reads registers from my ESP32 with Modbus TCP.
- [ ] I know the safety rules: emergency stop, lock and tag.

> **বাংলা:** এই সপ্তাহের কাজ বড় মনে হতে পারে। চিন্তা করবেন না। PLC নিয়ে মানুষ সারা জীবন শেখে। এখন লক্ষ্য হলো ভাষাটি বোঝা এবং ডেটা সংগ্রহ করতে পারা।
