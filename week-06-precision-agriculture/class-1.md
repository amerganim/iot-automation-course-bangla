# Week 6, Class 1: Soil, water and safe irrigation

[Back to Week 6](README.md) · Next: [Class 2](class-2.md)

**Today you will learn:**
- how plants, soil and water work together
- how to make a soil sensor tell the truth
- how to build a pump controller that cannot flood the field
- how rice can grow with less water

## 1. What is precision agriculture?

Normal farming gives every part of the field the same water on the same day. But one corner is dry and another corner is wet.

**Precision agriculture** means: measure first, then act. Give the **right amount**, at the **right place**, at the **right time**.

The circle is always the same:

```mermaid
flowchart TD
    A[Measure<br>soil, weather, tank] --> B[Decide<br>rules]
    B --> C[Act<br>pump, valve]
    C --> D[Check<br>did it work?]
    D --> A
```

The step **check** is what beginners forget. The pump is ON. But is water really coming? A professional system knows it.

> **বাংলা অনুবাদ**
>
> সাধারণ চাষে জমির সব জায়গায় একই দিনে একই পরিমাণ পানি দেওয়া হয়। অথচ এক কোণ শুকনা, আরেক কোণ ভেজা।
>
> **প্রিসিশন এগ্রিকালচার** মানে: আগে মাপুন, তারপর কাজ করুন। **সঠিক পরিমাণ**, **সঠিক জায়গায়**, **সঠিক সময়ে** দিন।
>
> চক্রটি সবসময় একই: মাপা → সিদ্ধান্ত → কাজ → যাচাই। নতুনরা **যাচাই** ধাপটি ভুলে যায়। পাম্প চালু হয়েছে, কিন্তু সত্যিই কি পানি আসছে? পেশাদার সিস্টেম তা জানে।

## 2. Soil and water

Soil is like a sponge. After much rain it is full. Then the extra water goes down. The rest stays for the plants. When the sponge is almost dry, the roots cannot take the last water, and the plant hangs its leaves.

We want to stay **in the middle**: not full, not empty.

| Soil | Holds water | Irrigation |
|---|---|---|
| Sand | little | often, small amounts |
| Loam | good | normal |
| Clay | much | seldom, bigger amounts, slowly |

**Three kinds of soil sensors:**

| Sensor | Good | Bad |
|---|---|---|
| Resistive (two metal legs) | very cheap | the metal rusts in some weeks. **Do not buy** |
| Capacitive | cheap, no rust on the plate | the electronics on top must stay dry |
| Industrial RS-485 | strong, exact, long cable | expensive |

**Where to put it:** in the depth of the roots. For vegetables this is about 10 to 20 cm. Not next to the pipe, and not at the edge of the field. For a bigger field use 3 sensors and take the middle value.

> **বাংলা অনুবাদ**
>
> মাটি স্পঞ্জের মতো। বেশি বৃষ্টির পর এটি ভরা থাকে, তারপর বাড়তি পানি নিচে চলে যায়। বাকিটা গাছের জন্য থাকে। স্পঞ্জ প্রায় শুকিয়ে গেলে শিকড় শেষ পানিটুকু নিতে পারে না, গাছ নেতিয়ে পড়ে। আমরা **মাঝামাঝি** থাকতে চাই: একদম ভরা নয়, একদম খালিও নয়।
>
> - **বেলে মাটি:** পানি কম ধরে রাখে, তাই ঘন ঘন অল্প পানি দিন।
> - **দোআঁশ মাটি:** ভালো ধরে রাখে।
> - **এঁটেল মাটি:** অনেক ধরে রাখে, তাই অনেক দিন পর পর ধীরে বেশি পানি দিন।
>
> **তিন ধরনের সেন্সর:**
> - **রেজিস্টিভ (দুটি ধাতব পা):** খুব সস্তা, কিন্তু কয়েক সপ্তাহেই মরিচা ধরে। **কিনবেন না।**
> - **ক্যাপাসিটিভ:** সস্তা, মরিচা ধরে না, তবে ওপরের ইলেকট্রনিক্স শুকনা রাখতে হবে।
> - **শিল্পমানের RS-485:** মজবুত ও নির্ভুল, তবে দামি।
>
> **কোথায় বসাবেন:** শিকড়ের গভীরতায়, সবজির জন্য প্রায় ১০ থেকে ২০ সেমি। পাইপের একদম পাশে বা জমির কিনারায় নয়। বড় জমিতে ৩টি সেন্সর দিয়ে মাঝের মানটি নিন।

## 3. Calibration: teach the sensor

The sensor gives a voltage, for example 1,850 mV. What does this mean? Nobody knows. Every sensor and every soil is different.

So we teach it two points:
- **dry** soil from your field = 0%
- the same soil, **full of water** = 100%

Everything between is calculated with a straight line. This percent is **our own scale**. It is not the same number that a laboratory gives. But for the decision "water or not" it works well.

With the sensors of this lab the voltage goes **down** when the soil gets wet. Many beginners expect the opposite.

> **বাংলা অনুবাদ**
>
> সেন্সর একটি ভোল্টেজ দেয়, যেমন ১,৮৫০ mV। এর অর্থ কী? কেউ জানে না, কারণ প্রতিটি সেন্সর ও মাটি আলাদা।
>
> তাই তাকে দুটি মান শেখাই: জমির **শুকনা** মাটি = ০%, আর সেই একই মাটি **পানিতে ভরা** অবস্থায় = ১০০%। মাঝের মানগুলো সরলরেখা দিয়ে হিসাব হয়। এই শতাংশ **আমাদের নিজের স্কেল**। ল্যাবরেটরির সংখ্যার সাথে মিলবে না, কিন্তু "পানি দেব কি না" সিদ্ধান্তের জন্য যথেষ্ট।
>
> এই ল্যাবের সেন্সরে মাটি ভিজলে ভোল্টেজ **কমে**। নতুনরা প্রায়ই উল্টোটা ভাবে।

### Lab 6.1: A soil sensor with percent

![Wiring for irrigation](images/irrigation.svg)

For this lab you need only the soil sensor: VCC to 3V3, GND to GND, AOUT to **GPIO 4**.

1. Take two cups of soil from your field. Dry one in the sun for two days. Put water in the other until it is full.
2. Upload [w06_lab1_soil_calibration.ino](code/w06_lab1_soil_calibration/w06_lab1_soil_calibration.ino).
3. **Test the new sensor first.** Hold it in the air and read the mV. Then put it in a glass of water, only up to the line. In a few seconds the number must fall a lot, for example from 2,500 to 1,200 mV. It stays the same, or it falls very slowly? Then it is a bad copy. There are many of them, so take another one.
4. Put the sensor in the dry cup. Wait 1 minute. Type `d`.
5. Put it in the wet cup. Wait 1 minute. Type `w`.

**You should see** `Saved: dry = ... mV`, then `Saved: wet = ... mV`, and then lines like `1850 mV  ->  50 % moisture`.

6. Write the two numbers on paper. You need them in Lab 6.2.

| Problem | What to do |
|---|---|
| `Dry and wet are too close` | The sensor is not deep enough, or it is broken |
| The number jumps | Shorter cable. Check GND. The program already uses the average of 50 readings |
| Always 0 or 100% | Calibrate again with your own soil |

> **বাংলা অনুবাদ**
>
> ১. জমি থেকে দুই কাপ মাটি নিন। এক কাপ দুই দিন রোদে শুকান, অন্য কাপ পানিতে পুরো ভেজান।  
> ২. কোড আপলোড করুন।  
> ৩. **আগে নতুন সেন্সরটি পরীক্ষা করুন।** বাতাসে ধরে mV পড়ুন। তারপর দাগ পর্যন্ত এক গ্লাস পানিতে ডুবান। কয়েক সেকেন্ডেই সংখ্যাটি অনেক কমবে, যেমন ২,৫০০ থেকে ১,২০০ mV। না কমলে বা খুব ধীরে কমলে সেটি খারাপ নকল। বাজারে এমন অনেক আছে, তাই অন্য একটি নিন।  
> ৪. শুকনা মাটিতে সেন্সর দিন, ১ মিনিট অপেক্ষা করে `d` লিখুন।  
> ৫. ভেজা মাটিতে দিন, ১ মিনিট অপেক্ষা করে `w` লিখুন।  
> ৬. সংখ্যা দুটি কাগজে লিখে রাখুন, Lab 6.2 তে লাগবে।
>
> মানগুলো ফ্ল্যাশে জমা থাকে, তাই বিদ্যুৎ চলে গেলেও হারায় না।

## 4. A pump controller that thinks about danger

A beginner writes: `if (soil < 40) pump ON, else pump OFF`. This has two problems.

**Problem 1: the pump goes ON and OFF every second** when the value is 39.9 and then 40.1. This kills the pump and the relay. The answer is **hysteresis**: start below 35%, stop above 60%.

**Problem 2: what if something breaks?**

| What breaks | Bad result | Our rule |
|---|---|---|
| Tank is empty | the pump runs dry and burns | stop at once |
| Sensor cable is cut | the soil looks dry forever, and the field floods | "sensor fault", stop |
| Pipe is broken | the pump runs for hours, soil stays dry | maximum run time |
| It happens again and again | water and money are lost | after 3 bad runs: **LOCKED**. A person must check |
| No internet | nothing works | all rules are in the device |

After every run the controller **rests**. Water needs time to go down to the sensor.

This list is the difference between a school project and a product. Customers do not pay for "pump ON". They pay for **sleeping well at night**.

> **বাংলা অনুবাদ**
>
> নতুনরা লেখে: মাটি ৪০% এর কম হলে পাম্প চালু, নয়তো বন্ধ। এতে দুটি সমস্যা:
>
> **সমস্যা ১:** মান ৩৯.৯ আর ৪০.১ এর মাঝে নড়লে পাম্প প্রতি সেকেন্ডে অন-অফ হবে, এতে পাম্প ও রিলে নষ্ট হয়। সমাধান **হিস্টেরেসিস**: ৩৫% এর নিচে শুরু, ৬০% এর ওপরে বন্ধ।
>
> **সমস্যা ২: কিছু নষ্ট হলে কী হবে?**
> - ট্যাংক খালি: পাম্প পানি ছাড়া চলে পুড়ে যায়। নিয়ম: সাথে সাথে বন্ধ।
> - সেন্সরের তার কাটা: মাটি সবসময় শুকনা দেখায়, জমি ডুবে যায়। নিয়ম: "sensor fault" এবং বন্ধ।
> - পাইপ ফাটা: পাম্প ঘণ্টার পর ঘণ্টা চলে। নিয়ম: সর্বোচ্চ সময়সীমা।
> - বারবার একই সমস্যা: ৩ বার ব্যর্থ হলে **LOCKED**, মানুষকে এসে দেখতে হবে।
> - ইন্টারনেট নেই: সব নিয়ম ডিভাইসের ভিতরেই আছে, তাই সমস্যা নেই।
>
> প্রতিবার চলার পর কন্ট্রোলার **বিশ্রাম** নেয়, কারণ পানি নিচে সেন্সর পর্যন্ত পৌঁছাতে সময় লাগে।
>
> এই তালিকাটিই স্কুলের প্রজেক্ট আর আসল পণ্যের পার্থক্য। গ্রাহক "পাম্প চালু হওয়ার" জন্য নয়, **রাতে নিশ্চিন্তে ঘুমানোর** জন্য টাকা দেন।

### Lab 6.2: Smart irrigation with safety

Use the picture from Lab 6.1. For practice take a potentiometer in place of the soil sensor, an LED in place of the pump, and a wire between GPIO 47 and GND as the float switch.

1. Open [w06_lab2_smart_irrigation.ino](code/w06_lab2_smart_irrigation/w06_lab2_smart_irrigation.ino). Write your `DRY_MV` and `WET_MV` from Lab 6.1. (With a potentiometer keep the numbers.)
2. Upload. The lab uses short times: 20 seconds maximum run, 10 seconds rest.
3. Do **all 6 tests**. A professional never skips them:

| # | Test | You should see |
|---|---|---|
| 1 | Turn to dry (under 35%) | `>>> Pump ON`, reason: `soil is dry` |
| 2 | Turn to wet (over 60%) | `>>> Pump OFF`, then `resting`, then `soil is ok` |
| 3 | Pump is ON. Open the float switch | `>>> Pump OFF`, reason: `tank is empty` |
| 4 | Turn the potentiometer completely to the GND side | reason: `sensor fault` |
| 5 | Keep it dry for more than 20 seconds | `maximum time`, then a rest, then it tries again |
| 6 | Keep it dry until the third bad run | `LOCKED, please check`. Press the button on GPIO 6 to unlock |

The brain is in the file [irrigation_logic.h](code/w06_lab2_smart_irrigation/irrigation_logic.h). It has no hardware code. So a PC can test it automatically. GitHub does this after every change in this course.

**Two small details of a professional:**

- Only a **new press** of the button unlocks. If the button is stuck, it cannot unlock again and again.
- In this lab a restart also opens the lock. The [example project of Week 12](../week-12-15-capstone/example-smart-irrigation/README.md) keeps the lock in flash memory. So a power cut cannot delete it.

**Before you connect a real pump:** many relay modules turn on with LOW. Then change `PUMP_ON` to `LOW` and `PUMP_OFF` to `HIGH`.

> **বাংলা অনুবাদ**
>
> অনুশীলনে মাটির সেন্সরের বদলে পটেনশিওমিটার, পাম্পের বদলে LED, আর ফ্লোট সুইচের বদলে GPIO 47 ও GND এর মাঝে একটি তার ব্যবহার করুন।
>
> **৬টি পরীক্ষার সবগুলোই করুন:**  
> ১. শুকনা অবস্থা দিন: পাম্প চালু হবে।  
> ২. ভেজা অবস্থা দিন: পাম্প বন্ধ হবে, তারপর বিশ্রাম নেবে।  
> ৩. পাম্প চলার সময় ফ্লোট সুইচ খুলে দিন: সাথে সাথে বন্ধ হবে।  
> ৪. পটেনশিওমিটার পুরো GND এর দিকে ঘোরান: `sensor fault` দেখাবে।  
> ৫. ২০ সেকেন্ডের বেশি শুকনা রাখুন: `maximum time` দেখিয়ে থামবে, পরে আবার চেষ্টা করবে।  
> ৬. তৃতীয়বারও ব্যর্থ হলে `LOCKED` হবে। GPIO 6 এর বোতাম চাপলে আবার চালু হবে।
>
> নিয়মগুলো `irrigation_logic.h` ফাইলে আছে। এতে হার্ডওয়্যারের কোড নেই, তাই পিসি নিজে নিজেই এটি পরীক্ষা করতে পারে।
>
> **পেশাদার কাজের দুটি ছোট বিষয়:**
> - শুধু **নতুন করে চাপলে** বোতাম লক খোলে। বোতাম আটকে গেলে বারবার লক খুলে যাবে না।
> - এই ল্যাবে রিস্টার্ট করলেও লক খুলে যায়। Week 12 এর উদাহরণ প্রজেক্টে লক ফ্ল্যাশ মেমোরিতে জমা থাকে, তাই বিদ্যুৎ গেলেও লক মুছে যায় না।
>
> **আসল পাম্প লাগানোর আগে:** অনেক রিলে LOW তে চালু হয়। তখন `PUMP_ON` ও `PUMP_OFF` এর মান অদলবদল করুন।

## 5. From LED to a real pump

**First the small pump from your shopping list.** The relay is only a switch in its plus wire:

1. Read the label of the pump: 5 V or 12 V? Its supply must have the same voltage. **A 5 V pump breaks with 12 V.**
2. The pump has its **own** supply. For a 5 V pump take an old phone charger and an old USB cable. Pull out the charger, then cut the cable. Red is normally plus and black is minus. Measure it with the multimeter.
3. Supply plus → COM of the relay. NO → pump plus. Pump minus → supply minus. See the [picture in Week 3](../week-03-cloud-and-dashboards/class-1.md#5-relay-control-a-big-load).
4. Put the pump completely under water before it runs. Relay and ESP32 stay dry, higher than the water.

**Later the big pump:**

```mermaid
flowchart TD
    E[ESP32<br>3.3 V] --> R[Relay module<br>or 24 V relay]
    R --> K[Contactor<br>in a closed panel]
    K --> P[220 V or 3-phase pump]
    T[Float switch 1] --> E
    F[Float switch 2] -->|stops directly| K
```

| Load | Switch it with |
|---|---|
| Small DC pump or valve, 5 V or 12 V | relay module or MOSFET module |
| 220 V pump, 1 HP and more | relay + **contactor** + overload protection. A licensed electrician does this |
| Several zones with one pump | one 12 or 24 V **solenoid valve** for each zone |

**Three professional tips:**

1. A pump motor takes 5 to 7 times more current at the start. A small relay contact can weld together, and then the pump never stops. So use a contactor.
2. Use **two** float switches. Number 1 goes to the ESP32. Number 2 goes directly into the line of the contactor, and the electrician connects it. If the program hangs, the pump still stops. **Never connect one switch to both:** then 220 V can reach the ESP32 and your hand.
3. A valve or relay coil makes a high voltage when it turns off. Put a diode (1N4007) across a DC coil. Most modules have it already.

> **বাংলা অনুবাদ**
>
> **আগে আপনার তালিকার ছোট পাম্প।** রিলে শুধু এর প্লাস তারের একটি সুইচ।  
> ১. পাম্পের গায়ে দেখুন: ৫ নাকি ১২ ভোল্ট? সাপ্লাইও ঠিক তত ভোল্টের হতে হবে। **৫ ভোল্টের পাম্পে ১২ ভোল্ট দিলে নষ্ট হয়ে যায়।**  
> ২. পাম্পের **নিজের** সাপ্লাই থাকবে। ৫ ভোল্টের পাম্পের জন্য পুরনো ফোন চার্জার ও পুরনো USB ক্যাবল নিন। আগে চার্জার খুলে রাখুন, তারপর ক্যাবল কাটুন। সাধারণত লাল তার প্লাস, কালো তার মাইনাস। মাল্টিমিটার দিয়ে মেপে নিন।  
> ৩. সাপ্লাইয়ের প্লাস → রিলের COM। NO → পাম্পের প্লাস। পাম্পের মাইনাস → সাপ্লাইয়ের মাইনাস। [Week 3 এর ছবি](../week-03-cloud-and-dashboards/class-1.md#5-relay-control-a-big-load) দেখুন।  
> ৪. চালানোর আগে পাম্প পুরোপুরি পানিতে ডোবান। রিলে ও ESP32 থাকবে শুকনো জায়গায়, পানির চেয়ে উঁচুতে।
>
> **কোন লোড কী দিয়ে অন-অফ করবেন:**
> - **ছোট DC পাম্প বা ভালভ:** রিলে মডিউল বা MOSFET মডিউল দিয়ে চালান।
> - **২২০ ভোল্টের ১ HP বা বড় পাম্প:** রিলে + **কন্টাক্টর** + ওভারলোড সুরক্ষা। এই কাজ লাইসেন্সধারী ইলেকট্রিশিয়ান করবেন।
> - **এক পাম্পে কয়েকটি জোন:** প্রতিটি জোনে একটি ১২ বা ২৪ ভোল্টের **সলিনয়েড ভালভ**।
>
> **তিনটি পেশাদার পরামর্শ:**  
> ১. চালু হওয়ার সময় মোটর ৫ থেকে ৭ গুণ বেশি কারেন্ট নেয়। ছোট রিলের কন্টাক্ট গলে জোড়া লেগে যেতে পারে, তখন পাম্প আর থামে না। তাই কন্টাক্টর ব্যবহার করুন।  
> ২. **দুটি** ফ্লোট সুইচ লাগান। ১ নম্বরটি যাবে ESP32 তে। ২ নম্বরটি ইলেকট্রিশিয়ান সরাসরি কন্টাক্টরের লাইনে লাগাবেন। প্রোগ্রাম আটকে গেলেও পাম্প বন্ধ হবে। **একই সুইচ কখনো দুই জায়গায় লাগাবেন না:** তাহলে ২২০ ভোল্ট ESP32 তে এবং আপনার হাতে চলে আসতে পারে।  
> ৩. ভালভ বা রিলের কয়েল বন্ধ হওয়ার সময় উচ্চ ভোল্টেজ তৈরি করে। DC কয়েলের দুই মাথায় একটি ডায়োড (1N4007) দিন। বেশিরভাগ মডিউলে এটি আগে থেকেই থাকে।

## 6. Rice with less water: AWD

Many farmers keep rice fields under water all the time. This costs much diesel or electricity. The method **AWD** (Alternate Wetting and Drying) comes from the International Rice Research Institute (IRRI). It can save up to about 30% of the water without losing harvest.

**How it works:**

1. Take a pipe, 30 cm long and 10 to 15 cm wide, with many small holes in the lower half. Put half of it into the soil. Take out the soil inside. Farmers call it a *pani pipe*.
2. After irrigation the water goes down slowly. Look into the pipe.
3. When the water is **15 cm below the soil surface**, irrigate again until there are about 5 cm of water on the field.
4. **Exception:** from one week before to one week after flowering, always keep water on the field.

**Where IoT helps:** a distance or pressure sensor in the pipe measures the level. LoRa sends it to the pump owner. The owner sees all fields on one page and starts the pump only where it is needed.

In Bangladesh one pump often serves many farmers. So the **pump owner** is your customer, not every single farmer. The owner pays the electricity bill.

> **বাংলা অনুবাদ**
>
> অনেক কৃষক ধানের জমি সবসময় ডুবিয়ে রাখেন। এতে ডিজেল বা বিদ্যুতের খরচ অনেক। **AWD** (পর্যায়ক্রমে ভেজানো ও শুকানো) পদ্ধতি আন্তর্জাতিক ধান গবেষণা ইনস্টিটিউট (IRRI) থেকে এসেছে। এতে ফলন না কমিয়ে প্রায় ৩০% পর্যন্ত পানি বাঁচানো যায়।
>
> **কীভাবে:**  
> ১. ৩০ সেমি লম্বা, ১০ থেকে ১৫ সেমি চওড়া একটি পাইপ নিন, যার নিচের অর্ধেকে অনেক ছোট ছিদ্র আছে। অর্ধেক মাটিতে পুঁতে ভিতরের মাটি তুলে ফেলুন। একে "পানি পাইপ" বলে।  
> ২. সেচের পর পানি ধীরে ধীরে নামে। পাইপের ভিতরে দেখুন।  
> ৩. পানি **মাটির উপরিভাগ থেকে ১৫ সেমি নিচে** নামলে আবার সেচ দিন, যেন জমিতে প্রায় ৫ সেমি পানি দাঁড়ায়।  
> ৪. **ব্যতিক্রম:** ফুল আসার এক সপ্তাহ আগে থেকে এক সপ্তাহ পর পর্যন্ত জমিতে সবসময় পানি রাখুন।
>
> **IoT কোথায় সাহায্য করে:** পাইপের ভিতরের সেন্সর পানির স্তর মাপে, LoRa দিয়ে পাম্প মালিকের কাছে পাঠায়। তিনি এক পাতায় সব জমি দেখে শুধু দরকারি জায়গায় পানি দেন।
>
> বাংলাদেশে একটি পাম্প প্রায়ই অনেক কৃষককে পানি দেয়। তাই আপনার গ্রাহক প্রতিটি কৃষক নন, বরং **পাম্পের মালিক**। বিদ্যুৎ বিল তিনিই দেন।

## Quiz

1. Why do we use 35% to start and 60% to stop, and not one number?
2. The cable of the soil sensor is cut. What does a bad controller do? What does our controller do?
3. Why must the pump rest after a run?
4. Why does a 2 HP pump need a contactor?
5. In AWD, when must the field always have water?

<details>
<summary>Answers (উত্তর)</summary>

1. So the pump does not go ON and OFF every second. (যাতে পাম্প বারবার অন-অফ না হয়।)
2. The bad one floods the field. Ours stops and says `sensor fault`. (খারাপটি জমি ডুবিয়ে দেয়। আমাদেরটি থামে এবং জানায়।)
3. The water needs time to reach the sensor. (পানি সেন্সর পর্যন্ত পৌঁছাতে সময় লাগে।)
4. The start current is very high. A small relay can weld together. (শুরুর কারেন্ট অনেক বেশি, ছোট রিলে জোড়া লেগে যেতে পারে।)
5. From one week before to one week after flowering. (ফুল আসার এক সপ্তাহ আগে থেকে এক সপ্তাহ পর পর্যন্ত।)
</details>

**Next:** [Class 2: Weather, pH, animals and money](class-2.md)
