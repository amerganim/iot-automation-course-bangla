# Week 6: Precision agriculture

[Course home](../README.md) · Before: [Week 5](../week-05-ai-on-devices/README.md) · Next: [Week 7](../week-07-smart-factory/README.md)

**Goal:** You build a smart irrigation controller that is safe. You also learn how to help fish, poultry and cattle farms with IoT.

> **বাংলা অনুবাদ**
>
> **লক্ষ্য:** আপনি একটি নিরাপদ স্মার্ট সেচ কন্ট্রোলার বানাবেন। এছাড়া মাছ, মুরগি ও গরুর খামারে IoT কীভাবে কাজে লাগে তাও শিখবেন।

## Plan for this week

| Day | What to do | Time |
|---|---|---|
| 1 | Class 1, parts 1 to 3 and Lab 6.1 | 2.5 h |
| 2 | Class 1, part 4 and Lab 6.2 with all tests | 3 h |
| 3 | Class 1, parts 5 and 6 | 1.5 h |
| 4 | Class 2, parts 1 and 2 and Lab 6.3 | 2 h |
| 5 | Class 2, parts 3 and 4 and Lab 6.4 | 2.5 h |
| 6 | Class 2, parts 5 to 7. Homework: visit a farm | 3 h |

## Lessons

1. [Class 1: Soil, water and safe irrigation](class-1.md)
2. [Class 2: Weather, pH, animals and money](class-2.md)

## Labs

| Lab | What you build | Code |
|---|---|---|
| 6.1 | Soil sensor that shows a real percent | [w06_lab1_soil_calibration](code/w06_lab1_soil_calibration/w06_lab1_soil_calibration.ino) |
| 6.2 | Irrigation controller with safety rules | [w06_lab2_smart_irrigation](code/w06_lab2_smart_irrigation/w06_lab2_smart_irrigation.ino) |
| 6.3 | Ask the weather before watering | [w06_lab3_weather_irrigation](code/w06_lab3_weather_irrigation/w06_lab3_weather_irrigation.ino) |
| 6.4 | pH control for hydroponics | [w06_lab4_ph_dosing](code/w06_lab4_ph_dosing/w06_lab4_ph_dosing.ino) |

## Parts for this week

| Part | For | Without it |
|---|---|---|
| Capacitive soil moisture sensor | 6.1, 6.2 | a 10k potentiometer |
| 1 relay module, small 5 V or 12 V DC pump | 6.2 | LED with 220 Ω |
| Float switch for the tank | 6.2 | a wire that you connect by hand |
| Second relay, RS-485 module, pH sensor | 6.4 | LED and the [Modbus simulator](../tools/modbus_slave_sim.py) |

> **বাংলা:** সেন্সর বা পাম্প না থাকলেও সব ল্যাব করা যাবে। মাটির সেন্সরের বদলে পটেনশিওমিটার, পাম্পের বদলে LED, আর pH সেন্সরের বদলে পিসির সিমুলেটর ব্যবহার করুন।

## New words

| English | বাংলা | Simple meaning |
|---|---|---|
| Irrigation | সেচ | Giving water to plants |
| Soil moisture | মাটির আর্দ্রতা | Water in the soil |
| Calibration | ক্যালিব্রেশন | Teach a sensor with known values |
| Hysteresis | হিস্টেরেসিস | Two limits: one to start, one to stop |
| Fail-safe | ফেইল-সেফ | Goes to a safe state when something breaks |
| Float switch | ফ্লোট সুইচ | A switch that swims on water |
| Valve | ভালভ | A gate for water |
| Evapotranspiration (ET0) | বাষ্পীভবন ও প্রস্বেদন | Water that a field loses in one day |
| Hydroponics | হাইড্রোপনিক্স | Plants in water, without soil |
| Dosing | ডোজিং | Adding a small, exact amount |
| Dissolved oxygen | দ্রবীভূত অক্সিজেন | Oxygen in water, for fish |
| Livestock | গবাদিপশু | Cows, goats, chickens |

## Homework

1. A field has 20 decimals of land. It needs 4 mm of water. How many liters? (1 decimal = 40.47 m²)
2. The pump gives 150 liters per minute. How long must it run?
3. Visit one farm: vegetables, fish or poultry. Ask the farmer three questions: "What costs the most?", "What goes wrong at night?", "What do you check by hand every day?" Write the answers.
4. Change `maxTimeouts` to 1 in Lab 6.2. What is different? When is this better?

<details>
<summary>Answers (উত্তর)</summary>

**1.** 20 × 40.47 m² = 809 m². 809 × 4 mm = 3,238 liters. (1 mm on 1 m² is 1 liter.)
২০ শতক = ৮০৯ বর্গমিটার। ৪ মিমি পানি = ৩,২৩৮ লিটার।

**2.** 3,238 ÷ 150 = about 22 minutes. (প্রায় ২২ মিনিট।)

**4.** The controller locks after the first bad run. This is better when water damage is expensive, for example inside a greenhouse. (প্রথম ব্যর্থতার পরেই কন্ট্রোলার লক হয়ে যাবে। পানিতে ক্ষতি বেশি হওয়ার আশঙ্কা থাকলে, যেমন গ্রিনহাউসে, এটি ভালো।)
</details>

## Checklist: can you do this now?

- [ ] I calibrated a soil sensor with dry and wet soil.
- [ ] My controller passed all 6 tests of Lab 6.2.
- [ ] I can change millimeters of water into liters.
- [ ] I can explain to a farmer what AWD is.
- [ ] I know why a cheap NPK sensor cannot replace a soil laboratory.
- [ ] I talked to a real farmer.

> **বাংলা:** একজন কৃষকের সাথে এক ঘণ্টা কথা বলা দশটি ভিডিও দেখার চেয়ে বেশি শেখায়। এই কাজটি বাদ দেবেন না।
