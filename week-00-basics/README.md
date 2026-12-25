# Week 0: Start from zero

[Course home](../README.md) · Next: [Week 1](../week-01-iot-foundations/README.md)

**Goal:** You learn basic electricity and basic programming. After this week, you can light an LED with your own program.

This week is for beginners. Do you already know electricity and C++? Then read it fast and do the two labs.

> **বাংলা অনুবাদ**
>
> **লক্ষ্য:** আপনি বিদ্যুতের মূল ধারণা এবং প্রোগ্রামিংয়ের মূল ধারণা শিখবেন। এই সপ্তাহ শেষে আপনি নিজের প্রোগ্রাম দিয়ে একটি LED জ্বালাতে পারবেন।
>
> এই সপ্তাহটি একদম নতুনদের জন্য। আপনি যদি আগে থেকেই বিদ্যুৎ ও C++ জানেন, তাহলে দ্রুত পড়ে নিন এবং দুটি ল্যাব করুন।

## Plan for this week

| Day | What to do | Time |
|---|---|---|
| 1 | Read [Safety](../start/README.md#safety). Read Class 1, parts 1 to 4 | 1.5 h |
| 2 | Class 1, parts 5 to 7. Practice with the multimeter | 1.5 h |
| 3 | Install the [software](../start/README.md#software). Do Lab 0.1 | 2 h |
| 4 | Class 2, parts 1 to 5 | 1.5 h |
| 5 | Class 2, parts 6 to 9. Do Lab 0.2 | 2 h |
| 6 | Homework and quiz | 1 h |

## Lessons

1. [Class 1: Electricity and electronic parts](class-1.md)
2. [Class 2: Programming basics](class-2.md)

## Labs

| Lab | What you build | Code |
|---|---|---|
| 0.1 | A blinking LED | [w00_lab1_blink](code/w00_lab1_blink/w00_lab1_blink.ino) |
| 0.2 | C++ practice (no wiring) | [w00_lab2_cpp_practice](code/w00_lab2_cpp_practice/w00_lab2_cpp_practice.ino) |

## Parts for this week

1 ESP32-S3 board, 1 USB data cable, 1 breadboard, jumper wires, 2 LEDs, 2 resistors of 220 ohm, 1 multimeter. See the full list in [Equipment](../start/README.md#equipment).

No parts yet? Use the free simulator at [wokwi.com](https://wokwi.com). You can do both labs there.

> **বাংলা:** এই সপ্তাহে লাগবে ESP32-S3 বোর্ড, USB ডেটা ক্যাবল, ব্রেডবোর্ড, জাম্পার তার, LED, ২২০ ওহম রেজিস্টর এবং একটি মাল্টিমিটার। যন্ত্রপাতি হাতে না থাকলে [wokwi.com](https://wokwi.com) এ বিনামূল্যে অনলাইনে দুটি ল্যাবই করতে পারবেন।

## New words

| English | বাংলা | Simple meaning |
|---|---|---|
| Voltage (V) | ভোল্টেজ / বিভব পার্থক্য | The push of electricity |
| Current (A) | কারেন্ট / তড়িৎ প্রবাহ | How much electricity flows |
| Resistance (ohm) | রোধ | How hard it is to flow |
| Power (W) | ক্ষমতা | Voltage × current |
| Ground (GND) | গ্রাউন্ড | The zero point. All parts must share it |
| Circuit | সার্কিট / বর্তনী | A closed path for current |
| Variable | চলক | A box that keeps a value |
| Function | ফাংশন | A small job with a name |
| Loop | লুপ | Work that repeats |
| Array | অ্যারে | A row of boxes with one name |
| Upload | আপলোড | Send your program to the board |

## Homework

1. Change Lab 0.1. The LED must be ON for 1 second and OFF for 0.2 second.
2. Make the LED blink "SOS": 3 short, 3 long, 3 short.
3. A 12 V pump takes 2 A. How many watts is it? It runs 3 hours per day. How many units (kWh) does it use in 30 days?

<details>
<summary>Answer for number 3 (উত্তর)</summary>

Power = 12 V × 2 A = **24 W**.
Energy = 24 W × 3 h × 30 days = 2,160 Wh = **2.16 kWh (units)**.

ক্ষমতা = ১২ × ২ = ২৪ ওয়াট। ৩০ দিনে শক্তি = ২৪ × ৩ × ৩০ = ২,১৬০ ওয়াট-আওয়ার = ২.১৬ ইউনিট।
</details>

## Checklist: can you do this now?

- [ ] I can explain voltage, current and resistance in my own words.
- [ ] I can measure a battery voltage with a multimeter.
- [ ] I can upload a program to the ESP32-S3.
- [ ] I can use a variable, `if`, `for` and a function.
- [ ] I know why an LED needs a resistor.

> **বাংলা:** উপরের পাঁচটি কাজ নিজে নিজে করতে পারলে Week 1 শুরু করুন। না পারলে সেই অংশটি আবার পড়ুন। তাড়াহুড়ার দরকার নেই।
