# Week 9: Energy management

[Course home](../README.md) · Before: [Week 8](../week-08-logistics-and-garments/README.md) · Next: [Week 10](../week-10-deployment-and-scale/README.md)

**Goal:** You measure electricity, find where it is wasted, and show the saving in taka. This is the easiest service to sell, because every company has an electricity bill.

> **বাংলা অনুবাদ**
>
> **লক্ষ্য:** আপনি বিদ্যুৎ মাপবেন, কোথায় অপচয় হচ্ছে খুঁজবেন এবং সাশ্রয় টাকায় দেখাবেন। এই সেবা বিক্রি করা সবচেয়ে সহজ, কারণ প্রতিটি কোম্পানিরই বিদ্যুৎ বিল আছে।

**Danger:** 220 V kills. In this week you work only on the **low-voltage side**. A licensed electrician connects the 220 V side, with the main switch off and in a closed box. Two of the three labs need no 220 V at all.

> **বাংলা:** **বিপদ:** ২২০ ভোল্টে মানুষ মারা যায়। এই সপ্তাহে আপনি শুধু **কম ভোল্টের দিকে** কাজ করবেন। ২২০ ভোল্টের দিক লাইসেন্সধারী ইলেকট্রিশিয়ান মেইন সুইচ বন্ধ করে বন্ধ বাক্সে সংযোগ দেবেন। তিনটি ল্যাবের দুটিতে ২২০ ভোল্ট একেবারেই লাগে না।

## Plan for this week

| Day | What to do | Time |
|---|---|---|
| 1 | Class 1, parts 1 and 2. Read your own electricity bill | 2 h |
| 2 | Class 1, part 3 and Lab 9.1 (with an electrician) | 3 h |
| 3 | Class 1, parts 4 and 5. Walk through one building at night | 2.5 h |
| 4 | Class 2, part 1 and Lab 9.2 | 2 h |
| 5 | Class 2, part 2 and Lab 9.3 | 2.5 h |
| 6 | Class 2, parts 3 to 5. Homework: a small energy report | 3 h |

## Lessons

1. [Class 1: Measure energy and find waste](class-1.md)
2. [Class 2: Load control, solar and payback](class-2.md)

## Labs

| Lab | What you build | Code |
|---|---|---|
| 9.1 | Energy meter with cost in taka | [w09_lab1_energy_meter](code/w09_lab1_energy_meter/w09_lab1_energy_meter.ino) |
| 9.2 | Keep the power under a limit | [w09_lab2_load_manager](code/w09_lab2_load_manager/w09_lab2_load_manager.ino) |
| 9.3 | Solar battery monitor | [w09_lab3_solar_battery](code/w09_lab3_solar_battery/w09_lab3_solar_battery.ino) |

## Parts for this week

| Part | Lab | Without it |
|---|---|---|
| PZEM-004T v3 (100 A version with a clamp) | 9.1 | read the lesson and use the [device simulator](../tools/device_simulator.py) |
| 10k potentiometer, 3 LEDs with 220 Ω | 9.2 | - |
| INA219 module, relay module, small 12 V lamp or fan, 12 V battery **with fuse** | 9.3 | a 9 V or 12 V DC adapter in place of the battery |

> **বাংলা:** PZEM-004T v3 (ক্ল্যাম্পসহ ১০০ অ্যাম্পিয়ার ভার্সন), একটি পটেনশিওমিটার, ৩টি LED, INA219 মডিউল, রিলে মডিউল, ১২ ভোল্টের ছোট বাতি বা ফ্যান এবং **ফিউজসহ** ১২ ভোল্ট ব্যাটারি লাগবে। ব্যাটারি না থাকলে ৯ বা ১২ ভোল্টের DC অ্যাডাপ্টার দিয়েও Lab 9.3 করা যায়।

## New words

| English | বাংলা | Simple meaning |
|---|---|---|
| Power (W, kW) | ক্ষমতা | How fast energy is used now |
| Energy (kWh, unit) | শক্তি (ইউনিট) | Power × time. You pay for this |
| Power factor (PF) | পাওয়ার ফ্যাক্টর | How well the current is used. 1.0 is best |
| Demand | ডিমান্ড | The highest power that you need |
| Peak hours | পিক আওয়ার | The hours when everybody uses electricity |
| Base load | বেস লোড | Power that runs all the time, also at night |
| Energy audit | এনার্জি অডিট | A planned search for waste |
| Current transformer (CT) | কারেন্ট ট্রান্সফরমার | A ring that measures current without cutting the wire |
| Net metering | নেট মিটারিং | You sell your extra solar power to the grid |
| Payback time | টাকা উঠে আসার সময় | How long until the saving pays the cost |
| Load shedding | লোড শেডিং | Turning off loads to save the system |
| Inverter | ইনভার্টার | Changes DC from solar into 220 V AC |

## Homework

1. A 1.5 kW air conditioner runs 8 hours per day for 26 days. How many units? What does it cost at 15 taka per unit?
2. Take the electricity bill of your home or shop. Find: units, price per unit, demand charge, VAT.
3. Walk through a shop, school or office after closing time. Write down everything that is still running.
4. **A small energy report** (one page): the 5 biggest loads, the night base load, and 3 ideas with the saving in taka per month.

<details>
<summary>Answer for 1 (উত্তর)</summary>

1.5 × 8 × 26 = 312 units. 312 × 15 = **4,680 taka** per month. (A real air conditioner stops and starts, so it is often less. That is why we measure!)

১.৫ × ৮ × ২৬ = ৩১২ ইউনিট। মাসে **৪,৬৮০ টাকা**। (আসল এসি মাঝে মাঝে থামে, তাই প্রায়ই কম হয়। এজন্যই আমরা মাপি!)
</details>

## Checklist: can you do this now?

- [ ] I can explain kW and kWh to a shopkeeper.
- [ ] I can read an electricity bill.
- [ ] I know what is dangerous with a CT.
- [ ] My load manager turns off the water heater before the water pump.
- [ ] I can calculate the size of a small solar system.
- [ ] I can calculate a payback time.

> **বাংলা:** ৪ নম্বর হোমওয়ার্কের এনার্জি রিপোর্টটি যত্ন করে রাখুন। এটি আপনার পোর্টফোলিওর প্রথম "গ্রাহক রিপোর্ট" হতে পারে।
