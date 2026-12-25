# Week 9, Class 1: Measure energy and find waste

[Back to Week 9](README.md) · Next: [Class 2](class-2.md)

**Today you will learn:**
- the difference between power and energy
- how to read an electricity bill
- how to build an energy meter
- how to find waste like an energy auditor

## 1. Power and energy

People mix these two words every day. Think about water:

| | Water | Electricity |
|---|---|---|
| How fast? | liters per minute | **power**: watt (W), kilowatt (kW) |
| How much? | liters in the bucket | **energy**: kWh = 1 **unit** on your bill |

**Energy = power × time.** A 1 kW heater for 1 hour = 1 kWh = 1 unit. A 10 W LED lamp needs 100 hours for the same unit.

**Power factor (PF).** Motors take more current than they really use. Think about a glass of tea with foam. You pay for a big glass, but part of it is only foam.

- PF = 1.0: no foam. Heater, good LED driver.
- PF = 0.7: much foam. An old motor with little load.

Low PF makes the cables hot and needs bigger transformers. Many electricity companies let big customers pay extra for a low PF. A **capacitor bank** repairs it. Look for the words "power factor" on the bill, and read the rule of your electricity company.

**Formulas:**
- One phase: W = V × A × PF. Example: 220 × 5 × 0.8 = 880 W
- Three phases: W = 1.732 × 400 × A × PF. Example: 1.732 × 400 × 50 × 0.8 = 27,700 W = 27.7 kW

> **বাংলা অনুবাদ**
>
> মানুষ প্রতিদিন এই দুটি শব্দ গুলিয়ে ফেলে। পানির কথা ভাবুন: **ক্ষমতা (kW)** হলো কল থেকে কত জোরে পানি পড়ছে, আর **শক্তি (kWh)** হলো বালতিতে মোট কত পানি জমল। বিলের ১ **ইউনিট** = ১ kWh।
>
> **শক্তি = ক্ষমতা × সময়।** ১ কিলোওয়াটের হিটার ১ ঘণ্টা চললে ১ ইউনিট। ১০ ওয়াটের LED বাতিতে সেই ১ ইউনিট খরচ হতে ১০০ ঘণ্টা লাগে।
>
> **পাওয়ার ফ্যাক্টর (PF):** মোটর যতটা কাজে লাগায় তার চেয়ে বেশি কারেন্ট নেয়। ফেনাসহ এক গ্লাস চায়ের কথা ভাবুন: দাম বড় গ্লাসের, কিন্তু কিছুটা শুধু ফেনা। PF ১.০ মানে ফেনা নেই। PF ০.৭ মানে অনেক ফেনা।
>
> PF কম হলে তার গরম হয় এবং বড় ট্রান্সফরমার লাগে। অনেক বিদ্যুৎ কোম্পানি বড় গ্রাহকের কাছে কম PF এর জন্য বাড়তি টাকা নেয়। **ক্যাপাসিটর ব্যাংক** দিয়ে এটি ঠিক করা যায়। বিলে "power factor" শব্দটি খুঁজুন এবং আপনার বিদ্যুৎ কোম্পানির নিয়ম পড়ুন।
>
> **সূত্র:** এক ফেজ: ওয়াট = ভোল্ট × অ্যাম্পিয়ার × PF। তিন ফেজ: ওয়াট = ১.৭৩২ × ৪০০ × অ্যাম্পিয়ার × PF।

## 2. How to read the bill

| Line on the bill | Meaning | How to make it smaller |
|---|---|---|
| **Energy charge** | units × price | use less, or at a cheaper time |
| **Demand charge** | price for the connected or highest kW, every month | do not run all big machines at once |
| **Peak / off-peak** | some customers pay more in the evening | move work to another time |
| **Power factor** | extra cost if PF is low | capacitor bank |
| **VAT** | tax | - |

**Prices from June 2026** (per unit, for orientation): irrigation 6.04 taka, industry about 12.7 taka, shops and offices about 15.4 taka. Prices change. **Always use the bill of the customer**, not a number from the internet.

**Your first question to a customer:** "Can I see your electricity bills of the last 12 months?" This is free, and after 10 minutes you know if a project makes sense.

> **বাংলা অনুবাদ**
>
> - **এনার্জি চার্জ:** ইউনিট × দাম। কমাতে হলে কম ব্যবহার করুন বা সস্তা সময়ে করুন।
> - **ডিমান্ড চার্জ:** সংযুক্ত বা সর্বোচ্চ কিলোওয়াটের জন্য মাসিক দাম। সব বড় মেশিন একসাথে চালাবেন না।
> - **পিক / অফ-পিক:** কিছু গ্রাহককে সন্ধ্যায় বেশি দাম দিতে হয়। কাজ অন্য সময়ে সরান।
> - **পাওয়ার ফ্যাক্টর:** PF কম হলে বাড়তি খরচ। ক্যাপাসিটর ব্যাংক লাগান।
>
> **জুন ২০২৬ এর দাম** (ধারণার জন্য, প্রতি ইউনিট): সেচ ৬.০৪ টাকা, শিল্প প্রায় ১২.৭ টাকা, দোকান ও অফিস প্রায় ১৫.৪ টাকা। দাম বদলায়, তাই **সবসময় গ্রাহকের বিল দেখুন**।
>
> **গ্রাহকের কাছে আপনার প্রথম প্রশ্ন:** "গত ১২ মাসের বিদ্যুৎ বিল দেখতে পারি?" এতে কোনো খরচ নেই, আর ১০ মিনিটেই বুঝবেন প্রজেক্টটি লাভজনক কি না।

## 3. Build an energy meter

The **PZEM-004T** measures voltage, current, power, energy and power factor. It talks Modbus over a serial line. The current is measured with a **CT**: a ring around the wire. You do not cut the wire.

**Three rules for a CT:**

1. Put it around **one** wire only (the live wire). Around the whole cable it shows zero, because the two currents cancel each other.
2. The arrow points to the load.
3. **Never open the two wires of a CT while current flows.** A big industrial CT (for example 100/5 A) can then make a deadly high voltage. The electrician must first short-circuit it.

**For a customer** do not use the PZEM. Buy a certified three-phase meter for the DIN rail with RS-485 Modbus. You read it exactly like in Lab 2.6. It is safer, more exact and accepted by engineers.

> **বাংলা অনুবাদ**
>
> **PZEM-004T** ভোল্টেজ, কারেন্ট, ক্ষমতা, শক্তি ও পাওয়ার ফ্যাক্টর মাপে। কারেন্ট মাপা হয় **CT** দিয়ে, যা তারের চারপাশে একটি রিং। তার কাটতে হয় না।
>
> **CT এর তিনটি নিয়ম:**  
> ১. শুধু **একটি** তারের (লাইভ তার) চারপাশে লাগান। পুরো ক্যাবলের চারপাশে দিলে শূন্য দেখাবে।  
> ২. তীর চিহ্ন লোডের দিকে থাকবে।  
> ৩. **কারেন্ট চলার সময় কখনো CT এর দুই তার খুলবেন না।** বড় শিল্পকারখানার CT (যেমন 100/5 A) তখন প্রাণঘাতী উচ্চ ভোল্টেজ তৈরি করতে পারে। ইলেকট্রিশিয়ান আগে তার দুটি শর্ট করবেন।
>
> **গ্রাহকের জন্য** PZEM ব্যবহার করবেন না। RS-485 Modbus সহ সার্টিফাইড থ্রি-ফেজ DIN রেল মিটার কিনুন। Lab 2.6 এর মতোই পড়তে পারবেন। এটি বেশি নিরাপদ, নির্ভুল এবং ইঞ্জিনিয়ারদের কাছে গ্রহণযোগ্য।

### Lab 9.1: Energy meter with taka

![Wiring for PZEM-004T](images/pzem.svg)

**Do this lab together with an electrician.** The electrician connects the 220 V side with the main switch **off**, inside a closed plastic box. You touch only the four thin signal wires.

1. Install the library `PZEM004Tv30`.
2. Connect four wires: `5V` of the meter → **3V3**, GND → GND, RX → **GPIO 17**, TX → **GPIO 18**. Yes, `5V` goes to 3V3: this pin feeds only the small signal part. The meter takes its own power from the 220 V side. With 3.3 V your board is safe.
3. In [w09_lab1_energy_meter.ino](code/w09_lab1_energy_meter/w09_lab1_energy_meter.ino) write the price from your bill in `TAKA_PER_UNIT`.
4. Close the box. Then turn on the main switch.

**You should see** lines in this form (here a small water kettle):

```text
224.3 V  5.12 A  1148 W  PF 1.00  |  0.086 units  1.09 taka
```

If the 220 V side is off, you see `No answer from the meter.`

**220 V is on, but still no answer?** First change the two wires at GPIO 17 and GPIO 18. Do it at the ESP32, and never open the box while the main switch is on. Still nothing? Some meters need real 5 V at the pin `5V`. Then TX sends 5 V too, and that is too much for the ESP32. So use two resistors: TX → 10 kΩ → **GPIO 18**, and 20 kΩ from GPIO 18 to GND.

5. Measure 5 things at home: fridge, fan, phone charger, iron, TV in standby. Make a table: watts and cost per month.

> **বাংলা অনুবাদ**
>
> **এই ল্যাব ইলেকট্রিশিয়ানের সাথে করুন।** তিনি মেইন সুইচ **বন্ধ** করে, বন্ধ প্লাস্টিক বাক্সের ভিতরে ২২০ ভোল্টের দিক সংযোগ দেবেন। আপনি শুধু সিগন্যালের চারটি চিকন তারে হাত দেবেন।
>
> ১. `PZEM004Tv30` লাইব্রেরি ইনস্টল করুন।  
> ২. চারটি তার লাগান: মিটারের `5V` → **3V3**, GND → GND, RX → **GPIO 17**, TX → **GPIO 18**। হ্যাঁ, `5V` লেখা পিন যাবে 3V3 তে: এই পিন শুধু ছোট সিগন্যালের অংশ চালায়, মিটার নিজের পাওয়ার নেয় ২২০ ভোল্টের দিক থেকে। ৩.৩ ভোল্ট দিলে আপনার বোর্ড নিরাপদ থাকে।  
> ৩. কোডে `TAKA_PER_UNIT` এর জায়গায় নিজের বিলের দাম লিখুন।  
> ৪. বাক্স বন্ধ করে তারপর মেইন সুইচ চালু করুন।  
> ৫. বাসার ৫টি জিনিস মাপুন: ফ্রিজ, ফ্যান, ফোনের চার্জার, ইস্ত্রি, স্ট্যান্ডবাই টিভি। ওয়াট ও মাসিক খরচের টেবিল বানান।
>
> **২২০ ভোল্ট চালু, তবুও উত্তর নেই?** আগে ESP32 এর দিকে GPIO 17 ও GPIO 18 এর তার দুটি বদলে দিন। মেইন সুইচ চালু থাকলে কখনো বাক্স খুলবেন না। তাতেও না হলে: কিছু মিটারের `5V` পিনে সত্যিই ৫ ভোল্ট লাগে। তখন TX থেকেও ৫ ভোল্ট আসে, যা ESP32 এর জন্য বেশি। তাই দুটি রেজিস্টর দিন: TX → ১০ কিলোওহম → GPIO 18, আর GPIO 18 থেকে GND তে ২০ কিলোওহম।

## 4. The energy audit: find the waste

An energy audit is detective work. You need a clamp meter, a notebook and one week of data.

**Step 1: the list.** Write all loads: name, kW, hours per day, days per month. Multiply. Sort by units. Usually **a few of them use most of the energy**. Forget the phone chargers.

**Step 2: the night line.** Look at the power at 3 at night when nobody works. This is the **base load**. It is often much bigger than people think, and nobody can say why. Go there at night with a torch and find out.

**Step 3: the usual suspects:**

| Waste | How to see it | Repair |
|---|---|---|
| Compressed air leaks | compressor runs at night. In bad systems 20 to 30% of the air is lost | find leaks with soap water, repair |
| Motors that run empty | power is constant, but no product | automatic stop after some minutes |
| Dirty AC filters | more watts than last month | clean every month |
| Too cold, too bright | thermostat at 18 °C | 24 to 26 °C, LED, light sensor |
| Steam leaks, bad steam traps | you see or hear steam | repair, insulate the pipes |
| Low power factor | PF under 0.9 on the meter | capacitor bank |

**Step 4: money.** Write every idea like this: *saving per month in taka, cost of the repair, payback time.*

**Example.** An 11 kW compressor feeds only leaks at night. It runs 30% of 10 hours. That is 33 units per night, × 12.73 taka = 420 taka per night, × 300 nights = **126,000 taka per year**. The repair with soap water, new hoses and a timer costs maybe 40,000 taka. Payback: **4 months**.

> **বাংলা অনুবাদ**
>
> এনার্জি অডিট গোয়েন্দার কাজ। লাগবে একটি ক্ল্যাম্প মিটার, একটি নোটবুক এবং এক সপ্তাহের ডেটা।
>
> **ধাপ ১: তালিকা।** সব লোড লিখুন: নাম, কিলোওয়াট, দিনে কত ঘণ্টা, মাসে কত দিন। গুণ করে ইউনিট অনুযায়ী সাজান। সাধারণত **অল্প কয়েকটি লোডই বেশিরভাগ বিদ্যুৎ খায়**। ফোনের চার্জারের কথা ভুলে যান।
>
> **ধাপ ২: রাতের রেখা।** রাত ৩টায় কেউ যখন কাজ করে না তখন কত বিদ্যুৎ চলছে দেখুন। একে **বেস লোড** বলে। অনেক জায়গায় এটি মানুষ যা ভাবে তার চেয়ে অনেক বেশি, অথচ কেউ কারণ জানে না। রাতে টর্চ নিয়ে গিয়ে খুঁজে বের করুন।
>
> **ধাপ ৩: সাধারণ অপরাধী:** কম্প্রেসড এয়ারের লিক (খারাপ সিস্টেমে ২০ থেকে ৩০% বাতাস নষ্ট হয়), খালি চলা মোটর, এসির নোংরা ফিল্টার, অতিরিক্ত ঠান্ডা বা আলো, বাষ্পের লিক, কম পাওয়ার ফ্যাক্টর।
>
> **ধাপ ৪: টাকা।** প্রতিটি পরামর্শ এভাবে লিখুন: মাসে কত টাকা বাঁচবে, ঠিক করতে কত লাগবে, কত দিনে টাকা উঠবে।
>
> **উদাহরণ:** ১১ কিলোওয়াটের কম্প্রেসর রাতে শুধু লিকের জন্য ১০ ঘণ্টার ৩০% সময় চলে। রাতে ৩৩ ইউনিট = ৪২০ টাকা, বছরে **১,২৬,০০০ টাকা**। ঠিক করতে ধরুন ৪০,০০০ টাকা। টাকা উঠবে **৪ মাসে**।

## 5. One number for the boss: energy per piece

The bill of this month is higher. Is this bad? Maybe the factory made more products. So we divide:

**Energy KPI = kWh ÷ number of good pieces** (or per kg of fabric)

| Month | kWh | Pieces | kWh per piece |
|---|---|---|---|
| May | 60,000 | 100,000 | 0.60 |
| June | 66,000 | 120,000 | **0.55** |

June used more energy, but it was the **better** month.

Put this number on the Grafana dashboard next to OEE (Week 7). Now energy and production are in one picture. The international standard for this work is **ISO 50001**. Its idea is a circle: **Plan, Do, Check, Act**. Then again.

> **বাংলা অনুবাদ**
>
> এই মাসের বিল বেশি এসেছে। এটি কি খারাপ? হয়তো কারখানা বেশি পণ্য বানিয়েছে। তাই ভাগ করি:
>
> **এনার্জি KPI = kWh ÷ ভালো পিসের সংখ্যা** (অথবা প্রতি কেজি কাপড়ে)
>
> মে মাসে ৬০,০০০ ইউনিটে ১,০০,০০০ পিস = ০.৬০। জুনে ৬৬,০০০ ইউনিটে ১,২০,০০০ পিস = **০.৫৫**। জুনে বিদ্যুৎ বেশি লেগেছে, তবুও জুনই **ভালো** মাস।
>
> এই সংখ্যাটি Grafana ড্যাশবোর্ডে OEE এর পাশে রাখুন। এই কাজের আন্তর্জাতিক মানদণ্ড **ISO 50001**। এর মূল ধারণা একটি চক্র: **পরিকল্পনা, কাজ, যাচাই, উন্নতি**, তারপর আবার।

## Quiz

1. A 60 W fan runs 10 hours. How many units?
2. You put a CT around the whole cable, and it shows 0 A. Why?
3. What is the base load?
4. 230 V, 10 A, PF 0.85, one phase. How many watts?
5. Last month: 0.80 kWh per piece. This month: 0.72. Better or worse?

<details>
<summary>Answers (উত্তর)</summary>

1. 0.06 × 10 = 0.6 units. (০.৬ ইউনিট।)
2. The currents of the two wires cancel each other. Use one wire only. (দুই তারের কারেন্ট একে অপরকে বাতিল করে। শুধু একটি তারে লাগান।)
3. The power that runs all the time, also at night. (যে বিদ্যুৎ সবসময় চলে, রাতেও।)
4. 230 × 10 × 0.85 = 1,955 W. (১,৯৫৫ ওয়াট।)
5. Better. (ভালো।)
</details>

**Next:** [Class 2: Load control, solar and payback](class-2.md)
