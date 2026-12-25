# Week 9, Class 2: Load control, solar and payback

[Back to Week 9](README.md) · Before: [Class 1](class-1.md)

**Today you will learn:**
- how to keep the power under a limit automatically
- how to protect a solar battery
- how to calculate a small solar system
- how to make a home and a factory smart without danger
- how to show a customer when the money comes back

## 1. Load management: not all at once

A workshop has a contract for 5 kW. The welding machine, the pump, the AC and the heater start together, and the main breaker trips. A bigger connection costs a lot of money. But is it really needed?

**The idea:** some machines can wait for 5 minutes, and nobody feels it. A water heater, a cold room, a battery charger. Others cannot wait: a lathe in the middle of a cut, or a server.

So every machine gets a **priority**:

| Machine | Priority | Can it wait? |
|---|---|---|
| Water pump for the house | 1 | not long |
| Air cooler | 2 | some minutes |
| Water heater | 3 | yes, the water stays hot |

**Our rules:**
1. Over the limit? Turn off the **least important** machine.
2. Wait 5 seconds, look again. Still over? Turn off the next one.
3. Enough space again? Turn on the **most important** one first. Keep 200 W free.
4. A machine that was turned off must **rest** before it starts again. A compressor breaks if it starts again too quickly.

> **বাংলা অনুবাদ**
>
> একটি ওয়ার্কশপের সংযোগ ৫ কিলোওয়াটের। ওয়েল্ডিং মেশিন, পাম্প, এসি ও হিটার একসাথে চালু হলে মেইন ব্রেকার পড়ে যায়। বড় সংযোগ নিতে অনেক টাকা লাগে। কিন্তু সত্যিই কি দরকার?
>
> **ধারণা:** কিছু মেশিন ৫ মিনিট অপেক্ষা করলে কেউ টের পায় না, যেমন ওয়াটার হিটার, কোল্ড রুম, ব্যাটারি চার্জার। অন্যগুলো অপেক্ষা করতে পারে না।
>
> **আমাদের নিয়ম:**  
> ১. সীমা পেরোলে **সবচেয়ে কম জরুরি** মেশিনটি বন্ধ করো।  
> ২. ৫ সেকেন্ড পর আবার দেখো। এখনো বেশি হলে পরেরটি বন্ধ করো।  
> ৩. আবার জায়গা হলে **সবচেয়ে জরুরিটি** আগে চালু করো। ২০০ ওয়াট খালি রাখো।  
> ৪. বন্ধ হওয়া মেশিন আবার চালুর আগে **বিশ্রাম** নেবে। কম্প্রেসর খুব তাড়াতাড়ি আবার চালু হলে নষ্ট হয়।

### Lab 9.2: A load manager

No 220 V. Three LEDs are our machines.

1. Potentiometer: middle leg to **GPIO 4**, outer legs to 3V3 and GND. It means "power of all other machines", from 0 to 3,000 W.
2. LEDs with 220 Ω: pump **GPIO 41**, cooler **GPIO 42**, heater **GPIO 15**.
3. Upload [w09_lab2_load_manager.ino](code/w09_lab2_load_manager/w09_lab2_load_manager.ino). The limit is 3,500 W. Our three machines need 750 + 900 + 1,000 = 2,650 W.
4. Turn the potentiometer slowly up.

**You should see** in this form:

```text
>>> water heater is OFF to save power
total 3630 W  limit 3500 W  | water pump:on air cooler:on water heater:OFF
total 2630 W  limit 3500 W  | water pump:on air cooler:on water heater:OFF
```

5. Turn it higher. The air cooler goes off next. The pump stays longest.
6. Turn it down again. After the rest time (15 seconds in the lab) the machines come back, the most important one first.

> **বাংলা অনুবাদ**
>
> ২২০ ভোল্ট লাগবে না। তিনটি LED আমাদের মেশিন। পটেনশিওমিটার মানে "অন্য সব মেশিনের ক্ষমতা", ০ থেকে ৩,০০০ ওয়াট।
>
> সীমা ৩,৫০০ ওয়াট। আমাদের তিন মেশিনের দরকার ২,৬৫০ ওয়াট। পটেনশিওমিটার ধীরে বাড়ান: আগে হিটার, তারপর কুলার বন্ধ হবে, পাম্প সবচেয়ে বেশি সময় চালু থাকবে। কমালে ১৫ সেকেন্ড বিশ্রামের পর সবচেয়ে জরুরিটি আগে ফিরে আসবে।

## 2. Batteries: do not kill them

| Battery (12 V) | Full (at rest) | Nearly empty | Note |
|---|---|---|---|
| Lead-acid | about 12.7 V | about 11.8 V | cheap and heavy. Use only half of it |
| LiFePO4 (4 cells) | about 13.4 V | about 12.0 V | lighter, many more cycles. Needs a **BMS** (protection board) |

A lead-acid battery that is often completely empty dies in some months. So a guard turns off the load early.

**Two limits again (hysteresis):** cut at 11.8 V, return at 12.6 V. When the load goes off, the battery voltage jumps up a little. With only one limit the load goes ON and OFF for hours.

**And wait 10 seconds:** a motor start pulls the voltage down for a moment. This is not an empty battery.

**And look first:** when the board starts, it measures the battery before it switches the load on. Empty battery: the load stays off.

> **বাংলা অনুবাদ**
>
> - **লেড-অ্যাসিড ব্যাটারি:** পূর্ণ থাকলে প্রায় ১২.৭ ভোল্ট, প্রায় খালি হলে ১১.৮ ভোল্ট। সস্তা ও ভারী। অর্ধেকের বেশি খরচ করবেন না।
> - **LiFePO4 ব্যাটারি:** পূর্ণ প্রায় ১৩.৪, প্রায় খালি ১২.০ ভোল্ট। হালকা, অনেক বেশি বার চার্জ করা যায়। **BMS** (সুরক্ষা বোর্ড) লাগবে।
>
> লেড-অ্যাসিড ব্যাটারি বারবার পুরো খালি হলে কয়েক মাসেই নষ্ট হয়। তাই একটি পাহারাদার আগেই লোড বন্ধ করে দেয়।
>
> **আবার দুটি সীমা (হিস্টেরেসিস):** ১১.৮ ভোল্টে বন্ধ, ১২.৬ ভোল্টে আবার চালু। লোড বন্ধ হলে ব্যাটারির ভোল্টেজ একটু বেড়ে যায়। একটি সীমা হলে লোড ঘণ্টার পর ঘণ্টা অন-অফ হতো।
>
> **আর ১০ সেকেন্ড অপেক্ষা:** মোটর চালু হওয়ার মুহূর্তে ভোল্টেজ একটু কমে যায়, এর মানে ব্যাটারি খালি নয়।
>
> **আর আগে দেখা:** বোর্ড চালু হয়ে আগে ব্যাটারি মাপে, তারপর লোড চালু করে। ব্যাটারি খালি থাকলে লোড বন্ধই থাকে।

### Lab 9.3: Solar battery monitor

![Wiring for INA219](images/ina219.svg)

1. Install the library `Adafruit INA219`.
2. **A fuse comes first**, close to the battery plus. For this lab use 3 A or less.
3. Connect the thick wires like the picture: battery plus → fuse → VIN+ → VIN- → COM of the relay → NO → load plus → load minus → battery minus. Our load is a small 12 V lamp or fan (less than 2 A).
4. Connect the thin wires: SDA **GPIO 8**, SCL **GPIO 9**, IN of the relay **GPIO 41**. Battery minus and ESP32 GND must be connected.
5. Check plus and minus one more time. Connect the battery as the **last** part.
6. Upload [w09_lab3_solar_battery.ino](code/w09_lab3_solar_battery/w09_lab3_solar_battery.ino).

**You should see:** `12.48 V  0.85 A  10.6 W  used 0.42 Wh  load on`

7. **Test the guard without an empty battery:** in [battery_logic.h](code/w09_lab3_solar_battery/battery_logic.h) change `cutVolts` to `15.0f` and `returnVolts` to `16.0f`, and upload. Now every battery looks empty: the load does not start, and you see `load OFF (battery is low)`. Then write the old numbers again.

**Why does the INA219 come before the relay?** The board must see the battery also when the load is off. Only then it knows when the battery is good again.

**You see `load OFF` with a good battery?** Press RST. The board must see the battery when it starts.

**You use an adapter and not a battery?** Then write other numbers in `battery_logic.h`. If not, a 9 V adapter looks like an empty battery:

| You use | `cutVolts` | `returnVolts` |
|---|---|---|
| 12 V lead-acid battery | `11.8f` | `12.6f` |
| 12 V adapter | `11.0f` | `11.6f` |
| 9 V adapter | `8.0f` | `8.6f` |

For a LiFePO4 battery take the numbers from its manual.

**Danger:** a 12 V battery does not give an electric shock, but a short circuit makes hundreds of amps. The wire glows and starts a fire. Take off metal rings and watches.

> **বাংলা অনুবাদ**
>
> ১. `Adafruit INA219` লাইব্রেরি ইনস্টল করুন।  
> ২. **আগে ফিউজ**, ব্যাটারির প্লাসের একদম কাছে। এই ল্যাবে ৩ অ্যাম্পিয়ার বা কম।  
> ৩. ছবি দেখে মোটা তারগুলো লাগান: ব্যাটারির প্লাস → ফিউজ → VIN+ → VIN- → রিলের COM → NO → লোডের প্লাস → লোডের মাইনাস → ব্যাটারির মাইনাস। লোড হবে ১২ ভোল্টের ছোট বাতি বা ফ্যান (২ অ্যাম্পিয়ারের কম)।  
> ৪. চিকন তারগুলো লাগান: SDA **GPIO 8**, SCL **GPIO 9**, রিলের IN **GPIO 41**। ব্যাটারির মাইনাস ও ESP32 এর GND যুক্ত থাকতে হবে।  
> ৫. প্লাস ও মাইনাস আরেকবার মিলিয়ে নিন। ব্যাটারি লাগাবেন **সবার শেষে**।  
> ৬. আপলোড করলে ভোল্ট, অ্যাম্পিয়ার, ওয়াট ও খরচ হওয়া শক্তি দেখাবে।  
> ৭. **খালি ব্যাটারি ছাড়াই পরীক্ষা:** `cutVolts` এর মান `15.0f` ও `returnVolts` এর মান `16.0f` করে আপলোড করুন। এখন সব ব্যাটারিই খালি মনে হবে: লোড চালু হবে না এবং `load OFF (battery is low)` দেখাবে। তারপর আগের মান আবার লিখুন।
>
> **INA219 রিলের আগে কেন?** লোড বন্ধ থাকলেও বোর্ডকে ব্যাটারির ভোল্টেজ দেখতে হবে। না হলে ব্যাটারি আবার ভালো হয়েছে কি না, সে জানতে পারবে না।
>
> **ভালো ব্যাটারি, তবু `load OFF`?** RST চাপুন। চালু হওয়ার সময়ই বোর্ডকে ব্যাটারি দেখতে হয়।
>
> **ব্যাটারির বদলে অ্যাডাপ্টার?** তাহলে `battery_logic.h` এ উপরের টেবিলের মান লিখুন। না হলে ৯ ভোল্টের অ্যাডাপ্টারকে খালি ব্যাটারি মনে হবে। LiFePO4 ব্যাটারির মান তার ম্যানুয়ালে পাবেন।
>
> **বিপদ:** ১২ ভোল্ট ব্যাটারিতে শক লাগে না, কিন্তু শর্ট সার্কিটে শত শত অ্যাম্পিয়ার কারেন্ট যায়। তার লাল হয়ে আগুন ধরে যায়। ধাতব আংটি ও ঘড়ি খুলে রাখুন।

## 3. Solar: calculate before you buy

**Example: a small IoT station and light on a farm.** It needs 40 W for 5 hours in the night.

1. Energy per day: 40 × 5 = **200 Wh**
2. Lead-acid battery, use only half: 200 ÷ 0.5 = 400 Wh. 400 ÷ 12 V = 33 Ah. Take **40 Ah**.
3. Sun: calculate with about 4.5 good hours per day, and 30% loss (heat, dust, cable, charger). 200 ÷ (4.5 × 0.7) = **64 W**. Take an **80 W** panel.
4. For 2 dark days: take the double battery.

**Solar irrigation.** With solar you do not need a battery. Pump when the sun shines, and store **water** in a high tank. Water is the cheapest battery! Your controller from Week 6 fits here: tank level, soil, dry-run protection.

**Solar for a factory roof.** Factories use much power at daytime, exactly when the sun shines. In Bangladesh **net metering** lets them sell extra power to the grid. The rules changed in 2025: also single-phase customers can join, and the system can be as big as the sanctioned load. In September 2026 a better price for extra power was announced: 10.50 taka per unit until 28 February 2030, for systems that are installed by 28 February 2027. Read the newest rules at [SREDA](https://www.sreda.gov.bd) before you promise something.

**Your part as an IoT engineer:** monitoring. Dust, a broken string or a dead inverter can cost a lot of energy for months, and nobody sees it. Example: 1 of 5 inverters is dead. Then 20% is missing. Compare the real energy with the expected energy every day. That is again a digital twin (Week 7).

> **বাংলা অনুবাদ**
>
> **উদাহরণ: খামারে একটি ছোট IoT স্টেশন ও বাতি**, রাতে ৫ ঘণ্টা ৪০ ওয়াট লাগবে।  
> ১. দিনে শক্তি: ৪০ × ৫ = **২০০ Wh**।  
> ২. লেড-অ্যাসিড ব্যাটারির অর্ধেক ব্যবহার করব: ৪০০ Wh ÷ ১২ ভোল্ট = ৩৩ Ah। নিন **৪০ Ah**।  
> ৩. দিনে প্রায় ৪.৫ ঘণ্টা ভালো রোদ ও ৩০% ক্ষতি ধরে: ২০০ ÷ (৪.৫ × ০.৭) = **৬৪ ওয়াট**। নিন **৮০ ওয়াট** প্যানেল।  
> ৪. ২ দিন মেঘলা থাকলেও চলতে হলে দ্বিগুণ ব্যাটারি নিন।
>
> **সোলার সেচ:** ব্যাটারি লাগে না। রোদ থাকলে পাম্প চালিয়ে উঁচু ট্যাংকে **পানি** জমান। পানিই সবচেয়ে সস্তা ব্যাটারি!
>
> **কারখানার ছাদে সোলার:** কারখানা দিনে বেশি বিদ্যুৎ খায়, ঠিক যখন রোদ থাকে। **নেট মিটারিং** এ বাড়তি বিদ্যুৎ গ্রিডে বিক্রি করা যায়। ২০২৫ সালে নিয়ম বদলেছে: সিঙ্গেল ফেজ গ্রাহকও পারবেন এবং অনুমোদিত লোডের সমান বড় সিস্টেম করা যায়। সেপ্টেম্বর ২০২৬ এ ঘোষণা এসেছে: ২৮ ফেব্রুয়ারি ২০২৭ এর মধ্যে বসানো সিস্টেমের বাড়তি বিদ্যুতের দাম ২৮ ফেব্রুয়ারি ২০৩০ পর্যন্ত প্রতি ইউনিট ১০.৫০ টাকা। প্রতিশ্রুতি দেওয়ার আগে SREDA তে নতুন নিয়ম পড়ুন।
>
> **IoT ইঞ্জিনিয়ার হিসেবে আপনার কাজ:** পর্যবেক্ষণ। ধুলা বা নষ্ট ইনভার্টারে মাসের পর মাস অনেক বিদ্যুৎ নষ্ট হতে পারে, কেউ দেখে না। উদাহরণ: ৫টি ইনভার্টারের ১টি নষ্ট, মানে ২০% নেই। প্রতিদিন আসল আর প্রত্যাশিত বিদ্যুৎ তুলনা করুন।

## 4. Smart home and smart building

| Idea | Good solution | Take care |
|---|---|---|
| Light turns off when the room is empty | motion or presence sensor | not too fast, or people get angry |
| AC only when a person is there | presence sensor + infrared sender | respect the minimum rest time |
| Water tank full | level sensor + pump control (Week 6) | dry-run protection |
| Gas or smoke | **certified** detector with alarm | IoT only sends the message |

**Three rules for a home:**

1. **The normal switch must always work.** Grandmother does not want an app to turn on a lamp.
2. **It must work without internet.** Use local control, for example [Home Assistant](https://www.home-assistant.io) on a small PC. New products with the **Matter** standard also work locally.
3. **Certified products for 220 V.** For a customer do not put a hobby relay board into the wall. Buy certified smart relays, and let an electrician install them.

> **বাংলা অনুবাদ**
>
> **বাসার তিনটি নিয়ম:**  
> ১. **সাধারণ সুইচ সবসময় কাজ করতে হবে।** দাদি বাতি জ্বালাতে অ্যাপ খুলতে চান না।  
> ২. **ইন্টারনেট ছাড়াও চলতে হবে।** স্থানীয় নিয়ন্ত্রণ ব্যবহার করুন, যেমন ছোট পিসিতে Home Assistant। **Matter** মানদণ্ডের নতুন পণ্যও স্থানীয়ভাবে চলে।  
> ৩. **২২০ ভোল্টে সার্টিফাইড পণ্য।** গ্রাহকের দেয়ালে শখের রিলে বোর্ড বসাবেন না। সার্টিফাইড স্মার্ট রিলে কিনুন এবং ইলেকট্রিশিয়ান দিয়ে বসান।
>
> ভালো ধারণা: খালি ঘরে আলো বন্ধ হওয়া, মানুষ থাকলেই এসি চলা, ট্যাংক ভরলে পাম্প বন্ধ হওয়া। গ্যাস বা ধোঁয়ার জন্য **সার্টিফাইড** ডিটেক্টর লাগবে, IoT শুধু মেসেজ পাঠাবে।

## 5. Payback: the language of owners

**Payback time = cost ÷ saving per month**

**Example: energy monitoring for a small factory** (example prices)

| | Taka |
|---|---|
| 6 certified meters with CTs | 60,000 |
| Gateway, panel, cable | 25,000 |
| Installation by electrician | 15,000 |
| Dashboard, setup, training | 40,000 |
| **Total cost** | **140,000** |
| Electricity bill per month | 400,000 |
| Saving, carefully estimated: 5% | 20,000 |
| **Payback** | **7 months** |

**Be careful with your promise:**
- **A meter saves nothing.** Only people who **act** on the numbers save energy. Write in your offer who does what every week.
- Promise a low number and deliver more. "We expect 3 to 5%" is better than "30% guaranteed".
- Measure **before** you change something, for at least 2 weeks. Without this "before" line you can never prove your success.

> **বাংলা অনুবাদ**
>
> **টাকা উঠে আসার সময় = খরচ ÷ মাসিক সাশ্রয়**
>
> **উদাহরণ (দামগুলো কাল্পনিক):** মোট খরচ ১,৪০,০০০ টাকা। মাসিক বিদ্যুৎ বিল ৪,০০,০০০ টাকা। সাবধানে ধরলে ৫% সাশ্রয় = ২০,০০০ টাকা। টাকা উঠবে **৭ মাসে**।
>
> **প্রতিশ্রুতি দেওয়ার সময় সাবধান:**
> - **মিটার নিজে কিছু বাঁচায় না।** সংখ্যা দেখে যারা **কাজ করে**, তারাই বাঁচায়। প্রতি সপ্তাহে কে কী করবে তা অফারে লিখুন।
> - কম প্রতিশ্রুতি দিন, বেশি ফল দিন। "৩০% নিশ্চিত" এর চেয়ে "৩ থেকে ৫% আশা করছি" ভালো।
> - কিছু বদলানোর **আগে** কমপক্ষে ২ সপ্তাহ মাপুন। এই "আগের" রেখা না থাকলে সাফল্য কখনো প্রমাণ করতে পারবেন না।

## Quiz

1. The total is over the limit. Which machine goes off first?
2. Why does the battery guard use 11.8 V and 12.6 V?
3. A camera needs 10 W for 24 hours. How big is a lead-acid battery (12 V) for one day, if you use only half?
4. What is the cheapest "battery" for solar irrigation?
5. A system costs 90,000 taka and saves 15,000 taka per month. What is the payback time?

<details>
<summary>Answers (উত্তর)</summary>

1. The least important one (highest number). (সবচেয়ে কম জরুরিটি।)
2. Two limits stop the ON-OFF-ON-OFF problem. (দুটি সীমা বারবার অন-অফ হওয়া ঠেকায়।)
3. 10 × 24 = 240 Wh. ÷ 0.5 = 480 Wh. ÷ 12 V = 40 Ah. (৪০ Ah।)
4. Water in a high tank. (উঁচু ট্যাংকের পানি।)
5. 6 months. (৬ মাস।)
</details>

**Next:** [Week 10: Deployment and scale](../week-10-deployment-and-scale/README.md)
