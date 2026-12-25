# Week 8: Logistics and garments

[Course home](../README.md) · Before: [Week 7](../week-07-smart-factory/README.md) · Next: [Week 9](../week-09-energy-management/README.md)

**Goal:** You follow a bundle through a garment factory, protect a cold room without losing data, and track a truck on the map.

Garments are the biggest export of Bangladesh. If you solve one real problem on a sewing floor, thousands of factories have the same problem.

> **বাংলা অনুবাদ**
>
> **লক্ষ্য:** আপনি গার্মেন্টস কারখানায় একটি বান্ডেলের পথ অনুসরণ করবেন, ডেটা না হারিয়ে কোল্ড রুম পাহারা দেবেন এবং ম্যাপে ট্রাক দেখবেন।
>
> গার্মেন্টস বাংলাদেশের সবচেয়ে বড় রপ্তানি খাত। সেলাই ফ্লোরের একটি আসল সমস্যার সমাধান করতে পারলে হাজার হাজার কারখানায় একই সমাধান লাগবে।

## Plan for this week

| Day | What to do | Time |
|---|---|---|
| 1 | Class 1, parts 1 and 2 and Lab 8.1 | 2.5 h |
| 2 | Class 1, parts 3 and 4. Do the calculations by hand | 2 h |
| 3 | Class 1, parts 5 and 6 and Lab 8.3 | 2 h |
| 4 | Class 2, parts 1 to 3 and Lab 8.2 with the "stop the server" test | 3.5 h |
| 5 | Class 2, part 4 and Lab 8.4 (go outside!) | 2.5 h |
| 6 | Class 2, parts 5 and 6. Homework | 2 h |

## Lessons

1. [Class 1: Tracking, sewing lines and worker safety](class-1.md)
2. [Class 2: Cold chain, trucks and warehouse](class-2.md)

## Labs

| Lab | What you build | Code |
|---|---|---|
| 8.1 | Follow a garment bundle with RFID | [w08_lab1_rfid_tracking](code/w08_lab1_rfid_tracking/w08_lab1_rfid_tracking.ino) |
| 8.2 | Cold room logger that never loses data | [w08_lab2_cold_chain_logger](code/w08_lab2_cold_chain_logger/w08_lab2_cold_chain_logger.ino) |
| 8.3 | Andon: call for help from a sewing line | [w08_lab3_andon](code/w08_lab3_andon/w08_lab3_andon.ino) |
| 8.4 | Truck tracker with geofence | [w08_lab4_gps_geofence](code/w08_lab4_gps_geofence/w08_lab4_gps_geofence.ino) |

## Parts for this week

| Part | Lab | Without it |
|---|---|---|
| RC522 RFID reader with 2 cards | 8.1 | read the code and the output text |
| DS18B20 sensor and 4.7 kΩ resistor | 8.2 | write `PRACTICE = true` in the program |
| 3 push buttons, LED, **active** buzzer | 8.3 | wires in place of buttons |
| NEO-6M GPS module | 8.4 | test the geofence with the examples in Class 2 |

> **বাংলা:** RC522 রিডার, DS18B20 সেন্সর, ৩টি বোতাম, LED, **active** বাজার (buzzer) ও NEO-6M GPS লাগবে। DS18B20 না থাকলেও Lab 8.2 করা যায়: প্রোগ্রামে `PRACTICE = true` লিখুন, তখন এটি অনুশীলনের মান তৈরি করবে।

## New words

| English | বাংলা | Simple meaning |
|---|---|---|
| Bundle | বান্ডেল | A pack of cut fabric parts, sewn together |
| RFID | আরএফআইডি | Reading a card by radio, without touch |
| SMV | এসএমভি | Standard minutes to make one piece |
| Line efficiency | লাইন দক্ষতা | Produced minutes ÷ available minutes |
| Bottleneck | বটলনেক | The slowest step. It decides the speed of all |
| DHU | ডিএইচইউ | Defects per 100 checked pieces |
| Andon | অ্যান্ডন | A light that calls for help |
| Cold chain | কোল্ড চেইন | Always cold, from factory to customer |
| Geofence | জিওফেন্স | A circle on the map |
| Warehouse | গুদাম | A place to store goods |
| Audit trail | অডিট ট্রেইল | A record of who did what, and when |
| Traceability | ট্রেসেবিলিটি | You can follow a product back to its start |

## Homework

1. A line has 25 workers and works 480 minutes. The SMV of a polo shirt is 15 minutes. The line made 480 shirts. What is the efficiency?
2. 400 shirts were checked. 26 defects were found. What is the DHU?
3. A sewing line has 5 steps: 30, 35, 60, 32 and 40 seconds. How many pieces per hour are possible? What do you change first?
4. Visit a medicine shop. Ask how they check the fridge for insulin or vaccines. What happens at night when the power goes off?

<details>
<summary>Answers (উত্তর)</summary>

**1.** 480 × 15 = 7,200 produced minutes. 25 × 480 = 12,000 available minutes. 7,200 ÷ 12,000 = **60%**.

**2.** 26 ÷ 400 × 100 = **6.5**.

**3.** The slowest step needs 60 seconds: 3,600 ÷ 60 = **60 pieces per hour**. Put a second worker at step 3 (60 ÷ 2 = 30 seconds). Now the slowest step needs 40 seconds: 90 pieces per hour.

সবচেয়ে ধীর ধাপে ৬০ সেকেন্ড লাগে, তাই ঘণ্টায় **৬০ পিস**। ৩ নম্বর ধাপে আরেকজন দিন। তখন সবচেয়ে ধীর ধাপ ৪০ সেকেন্ড, ঘণ্টায় ৯০ পিস।
</details>

## Checklist: can you do this now?

- [ ] I can explain when to use a barcode, a QR code or RFID.
- [ ] I can calculate line efficiency and DHU by hand.
- [ ] My andon light measures the waiting time.
- [ ] I stopped the server for 5 minutes, and the graph has no hole.
- [ ] I tested a temperature sensor in ice water.
- [ ] I know which business needs a BTRC license.

> **বাংলা:** Lab 8.2 এর "সার্ভার বন্ধ করে পরীক্ষা" অবশ্যই করবেন। যে লগার ডেটা হারায় না, সেটিই পেশাদার পণ্য। এই একটি বৈশিষ্ট্যই আপনাকে সস্তা প্রতিযোগীদের থেকে আলাদা করবে।
