# Week 6, Class 2: Weather, pH, animals and money

[Back to Week 6](README.md) · Before: [Class 1](class-1.md)

**Today you will learn:**
- how to use the weather forecast in a decision
- how to calculate water in liters
- how to control pH with small doses
- how IoT helps fish, poultry and cattle farms
- how to see if a system pays for itself

## 1. Ask the weather first

It is stupid to water today when heavy rain comes tonight. So the controller asks a weather service on the internet.

Two numbers are important:

| Number | Meaning |
|---|---|
| Rain (mm) and chance (%) | How much water comes for free? |
| **ET0** (mm per day) | How much water does a grass field lose today? Hot, dry and windy days: more. Cool and wet days: less |

**Our rule:** if 5 mm of rain or more is coming, and the chance is 60% or more, then wait.

**Important:** if the internet is off, the controller works only with the soil sensor. The weather **helps** the decision. It never controls the safety.

> **বাংলা অনুবাদ**
>
> আজ রাতে ভারী বৃষ্টি হবে, অথচ আজই সেচ দিলেন, এটি বোকামি। তাই কন্ট্রোলার ইন্টারনেটের একটি আবহাওয়া সার্ভিসকে জিজ্ঞেস করে।
>
> দুটি সংখ্যা গুরুত্বপূর্ণ:
> - **বৃষ্টি (মিমি) ও সম্ভাবনা (%):** বিনামূল্যে কত পানি আসছে?
> - **ET0 (দিনে মিমি):** আজ একটি ঘাসের মাঠ কত পানি হারাবে? গরম, শুকনো ও বাতাসের দিনে বেশি, ঠান্ডা ও ভেজা দিনে কম।
>
> **আমাদের নিয়ম:** ৫ মিমি বা বেশি বৃষ্টি এবং সম্ভাবনা ৬০% বা বেশি হলে অপেক্ষা করো।
>
> **গুরুত্বপূর্ণ:** ইন্টারনেট না থাকলে কন্ট্রোলার শুধু মাটির সেন্সর দিয়ে কাজ করে। আবহাওয়া সিদ্ধান্তে **সাহায্য** করে, কিন্তু নিরাপত্তা কখনো তার ওপর নির্ভর করে না।

### Lab 6.3: The board reads the forecast

1. Make `secrets.h` in the folder [w06_lab3_weather_irrigation](code/w06_lab3_weather_irrigation).
2. In Google Maps right-click your field. Copy the two numbers into `LATITUDE` and `LONGITUDE`.
3. Upload [w06_lab3_weather_irrigation.ino](code/w06_lab3_weather_irrigation/w06_lab3_weather_irrigation.ino).

**You should see** something like this (real values for Gazipur on a dry winter day):

```text
Rain in 2 days: 0.0 mm (chance 0 %)
The field loses about 2.5 mm of water today.
Decision: watering is allowed.
```

4. **Test the other answer.** You cannot order rain. So change `ENOUGH_RAIN` to `-1.0` and `ENOUGH_CHANCE` to `0` for one minute. The board must say `Decision: wait. Rain is coming.` Then change them back.

The service [Open-Meteo](https://open-meteo.com) is free for learning. For a business project read their rules and buy a plan.

> **বাংলা অনুবাদ**
>
> ১. `secrets.h` বানান।  
> ২. Google Maps এ আপনার জমির ওপর ডান ক্লিক করে সংখ্যা দুটি `LATITUDE` ও `LONGITUDE` এ বসান।  
> ৩. আপলোড করুন। দুই দিনের বৃষ্টি, আজকের পানির ক্ষতি এবং সিদ্ধান্ত দেখাবে।  
> ৪. **উল্টো উত্তরটিও পরীক্ষা করুন।** বৃষ্টি তো অর্ডার করা যায় না, তাই এক মিনিটের জন্য `ENOUGH_RAIN` এর মান `-1.0` এবং `ENOUGH_CHANCE` এর মান `0` দিন। বোর্ড বলবে "wait"। তারপর আগের মান ফিরিয়ে দিন।
>
> Open-Meteo শেখার জন্য বিনামূল্যে। ব্যবসায় ব্যবহারের আগে তাদের নিয়ম পড়ে প্ল্যান কিনুন।

## 2. How much water? Calculate it

This rule makes everything easy: **1 mm of water on 1 m² = 1 liter.**

| Land | Square meters | 5 mm of water |
|---|---|---|
| 1 decimal (শতক) | 40.47 m² | 202 liters |
| 1 bigha (33 decimals) | about 1,338 m² | about 6,690 liters |
| 1 acre (100 decimals) | 4,047 m² | about 20,235 liters |

**Example.** A vegetable field of 1 bigha loses 4 mm today. It needs 1,338 × 4 = **5,352 liters**. The pump gives 200 liters per minute. It must run 5,352 ÷ 200 = **27 minutes**.

ET0 is for grass. Every plant is different. So we multiply with a **crop factor (Kc)**: a small new plant needs about 0.4 to 0.5 of ET0, and a big green plant about 1.0 to 1.2.

> **বাংলা অনুবাদ**
>
> এই নিয়মটি সব সহজ করে দেয়: **১ বর্গমিটারে ১ মিমি পানি = ১ লিটার।**
>
> **উদাহরণ:** ১ বিঘা সবজির জমি আজ ৪ মিমি পানি হারাবে। দরকার ১,৩৩৮ × ৪ = **৫,৩৫২ লিটার**। পাম্প মিনিটে ২০০ লিটার দেয়। চালাতে হবে ৫,৩৫২ ÷ ২০০ = **২৭ মিনিট**।
>
> ET0 হলো ঘাসের হিসাব। প্রতিটি গাছ আলাদা, তাই **ফসলের গুণক (Kc)** দিয়ে গুণ করি। ছোট চারার জন্য প্রায় ০.৪ থেকে ০.৫, আর বড় সবুজ গাছের জন্য প্রায় ১.০ থেকে ১.২।

## 3. pH and hydroponics

**Hydroponics** means: plants grow in water with nutrients, without soil. Two numbers must be right:

| Number | Meaning | Typical for leafy vegetables |
|---|---|---|
| **pH** | acid or base? 0 to 14, 7 is neutral | 5.5 to 6.5 |
| **EC** | how much nutrient (salt) is in the water? | see the guide for your plant |

If the pH is wrong, the food is in the water, but the roots cannot take it.

**The golden rule of dosing:** small dose, **wait**, measure again. If you pour acid until the sensor shows the right value, it is already too much. The liquid needs time to mix.

Our controller gives a dose of half a second, and then waits one minute. More than 10 doses in one hour? Something is wrong: the bottle is empty, or the sensor is broken. Then it **locks**.

> **বাংলা অনুবাদ**
>
> **হাইড্রোপনিক্স** মানে মাটি ছাড়া পুষ্টিযুক্ত পানিতে গাছ চাষ। দুটি সংখ্যা ঠিক থাকা জরুরি:
> - **pH:** অম্ল না ক্ষার? ০ থেকে ১৪, ৭ হলো নিরপেক্ষ। পাতাজাতীয় সবজির জন্য সাধারণত ৫.৫ থেকে ৬.৫।
> - **EC:** পানিতে কত পুষ্টি (লবণ) আছে? গাছ অনুযায়ী গাইড দেখুন।
>
> pH ভুল হলে পানিতে খাবার থাকলেও শিকড় তা নিতে পারে না।
>
> **ডোজ দেওয়ার সোনালি নিয়ম:** অল্প দিন, **অপেক্ষা করুন**, আবার মাপুন। সেন্সরে সঠিক মান না আসা পর্যন্ত অ্যাসিড ঢালতে থাকলে শেষে অনেক বেশি হয়ে যাবে, কারণ মিশতে সময় লাগে।
>
> আমাদের কন্ট্রোলার আধা সেকেন্ডের ডোজ দিয়ে এক মিনিট অপেক্ষা করে। এক ঘণ্টায় ১০টির বেশি ডোজ লাগলে বুঝতে হবে সমস্যা আছে: বোতল খালি বা সেন্সর নষ্ট। তখন এটি **লক** হয়ে যায়।

### Lab 6.4: pH control

**Danger:** acid and base burn skin and eyes. In this lab use **only water** in the bottles.

You can do this lab without a sensor. Prepare it like Lab 2.6, Way B:

1. In [w06_lab4_ph_dosing.ino](code/w06_lab4_ph_dosing/w06_lab4_ph_dosing.ino) change `USB_PRACTICE` to `1`. Choose **USB CDC On Boot > Enabled**. Connect both USB ports.
2. Two LEDs (220 Ω): acid on GPIO 41, base on GPIO 42.
3. Start the simulator on the COM/UART port:

```powershell
python tools/modbus_slave_sim.py --port COM5
```

4. Type `0 720` in the simulator (pH 7.20). The **acid** LED makes a short flash, then waits 15 seconds, then flashes again.
5. Type `0 600` (pH 6.00). Now it is quiet.
6. Type `0 480` (pH 4.80). The **base** LED flashes.
7. Leave it at 480. After 10 doses you see `LOCKED: too many doses. Check the bottles and the sensor.`

**You should see:** `pH 7.20  sensor ok  doses this hour 1` and `>>> ACID pump on`, `>>> pumps off`.

**After every start the controller first waits one mixing time** (15 seconds in this lab). Why? Maybe the power went off just after a dose, and the liquid is still mixing. Without this rule, ten short power cuts would give ten doses.

> **বাংলা অনুবাদ**
>
> **বিপদ:** অ্যাসিড ও ক্ষার ত্বক ও চোখ পুড়িয়ে দেয়। এই ল্যাবে বোতলে **শুধু পানি** ব্যবহার করুন।
>
> সেন্সর ছাড়াই Lab 2.6 এর উপায় B এর মতো করে করতে পারেন। সিমুলেটরে `0 720` লিখলে pH ৭.২০ হবে এবং **অ্যাসিড** LED অল্প সময় জ্বলে ১৫ সেকেন্ড অপেক্ষা করবে। `0 600` দিলে শান্ত থাকবে। `0 480` দিলে **ক্ষার** LED জ্বলবে। এভাবে রেখে দিলে ১০টি ডোজের পর `LOCKED` দেখাবে।
>
> **প্রতিবার চালু হওয়ার পর কন্ট্রোলার আগে একবার মেশার সময়টুকু অপেক্ষা করে** (এই ল্যাবে ১৫ সেকেন্ড)। কারণ হয়তো ডোজ দেওয়ার ঠিক পরেই বিদ্যুৎ গিয়েছিল, তরল এখনও মিশছে। এই নিয়ম না থাকলে দশবার বিদ্যুৎ গেলে দশটি ডোজ পড়ে যেত।

## 4. Nutrients: what a cheap sensor can and cannot do

Plants need nitrogen (N), phosphorus (P) and potassium (K). Shops sell "NPK sensors" with RS-485 for about 8,500 to 11,800 taka.

**Be honest with farmers.** These sensors do not measure N, P and K directly. They mostly measure how well the soil conducts electricity, and calculate the rest. The seller DFRobot writes in its own manual that the values are only for reference. So use them to see **changes**, not to decide how much fertilizer to buy.

**The right way in Bangladesh:**

- Test the soil in a laboratory of the **Soil Resource Development Institute (SRDI)**. They also have mobile laboratories that visit upazilas for a small fee.
- Use the free app **Khamari** (খামারি) from the Bangladesh Agricultural Research Council. It gives fertilizer advice for your place and crop.
- Ask the Upazila Agriculture Officer.

Then your IoT system does what it can do well: water, pH, EC, temperature, and a good diary of the field.

> **বাংলা অনুবাদ**
>
> গাছের দরকার নাইট্রোজেন (N), ফসফরাস (P) ও পটাশিয়াম (K)। বাজারে প্রায় ৮,৫০০ থেকে ১১,৮০০ টাকায় "NPK সেন্সর" পাওয়া যায়।
>
> **কৃষকের সাথে সৎ থাকুন।** এই সেন্সর সরাসরি N, P, K মাপে না। মূলত মাটির বিদ্যুৎ পরিবাহিতা মেপে বাকিটা হিসাব করে। বিক্রেতা DFRobot নিজেই ম্যানুয়ালে লিখেছে যে মানগুলো শুধু ধারণা পাওয়ার জন্য। তাই এটি দিয়ে **পরিবর্তন** দেখুন, কিন্তু কত সার কিনবেন তা ঠিক করবেন না।
>
> **বাংলাদেশে সঠিক উপায়:**
> - **মৃত্তিকা সম্পদ উন্নয়ন ইনস্টিটিউট (SRDI)** এর ল্যাবে মাটি পরীক্ষা করান। তাদের ভ্রাম্যমাণ ল্যাবও আছে, যা অল্প ফিতে উপজেলায় গিয়ে মাটি পরীক্ষা করে।
> - বাংলাদেশ কৃষি গবেষণা কাউন্সিলের বিনামূল্যের অ্যাপ **খামারি** ব্যবহার করুন।
> - উপজেলা কৃষি কর্মকর্তার পরামর্শ নিন।
>
> আর আপনার IoT সিস্টেম যা ভালো পারে তাই করবে: পানি, pH, EC, তাপমাত্রা এবং জমির নিখুঁত ডায়েরি।

## 5. Fish and poultry: a good first business

A fish pond or a chicken house can lose everything in **one night**. So the owner understands the value of an alarm at once.

**Fish pond**

| Measure | Numbers to remember |
|---|---|
| Dissolved oxygen | 5 mg/L or more is good. Start the aerator **before** it falls to 3 mg/L. Under 2 mg/L fish die |
| Time of danger | **just before sunrise.** At night plants use oxygen and make none |
| Also | temperature, pH, and: does the aerator really run? |

An oxygen sensor needs cleaning and calibration again and again. Sell this work as a service. A cheaper first step: measure the **current of the aerator motor** and send an alarm when the power goes off.

**Chicken house**

| Measure | Numbers to remember |
|---|---|
| Temperature | about 32 °C on the floor for the first day of a chick, then lower every week. Follow the guide of the breed |
| Humidity | 50 to 70% |
| Ammonia gas | always under 25 ppm. Lower is better |
| Also | power failure alarm, fan and heater control, water flow |

> **বাংলা অনুবাদ**
>
> মাছের পুকুর বা মুরগির ঘরে **এক রাতেই** সব শেষ হয়ে যেতে পারে। তাই মালিক অ্যালার্মের মূল্য সাথে সাথে বোঝেন।
>
> **মাছের পুকুর**
> - দ্রবীভূত অক্সিজেন ৫ mg/L বা বেশি ভালো। ৩ mg/L এ নামার **আগেই** এয়ারেটর চালু করুন। ২ mg/L এর নিচে মাছ মারা যায়।
> - বিপদের সময়: **সূর্য ওঠার ঠিক আগে**। রাতে উদ্ভিদ অক্সিজেন নেয়, কিন্তু তৈরি করে না।
> - অক্সিজেন সেন্সর বারবার পরিষ্কার ও ক্যালিব্রেট করতে হয়। এই কাজটি সার্ভিস হিসেবে বিক্রি করুন। সস্তায় শুরু করতে চাইলে **এয়ারেটর মোটরের কারেন্ট** মাপুন এবং বিদ্যুৎ গেলে অ্যালার্ম দিন।
>
> **মুরগির ঘর**
> - বাচ্চার প্রথম দিনে মেঝের তাপমাত্রা প্রায় ৩২ ডিগ্রি, তারপর প্রতি সপ্তাহে কমাতে হয়। জাতের গাইড অনুসরণ করুন।
> - আর্দ্রতা ৫০ থেকে ৭০%।
> - অ্যামোনিয়া গ্যাস সবসময় ২৫ ppm এর নিচে, যত কম তত ভালো।
> - বিদ্যুৎ চলে যাওয়ার অ্যালার্ম, ফ্যান ও হিটার নিয়ন্ত্রণ, পানির প্রবাহ।

## 6. Cattle: health and tracking

| Idea | Sensor | Note |
|---|---|---|
| Is the cow eating and walking normally? | movement sensor (MPU6050) on the collar | the anomaly method from Week 5 |
| Fever | temperature | A cow has about 38 to 39 °C inside the body. A sensor on the skin shows less. Use it only to see changes |
| Where is she? | GPS and LoRa collar | the geofence from Week 8 |
| Heat stress | air temperature and humidity | start fans and water spray |
| Milk per cow | flow meter or scale, with an RFID ear tag | compare every day |

**Be kind to animals.** The collar must be light, waterproof and without sharp edges. The strap must open when it gets stuck. Look at the skin every week. Ask a veterinary doctor before you sell anything for animal health.

> **বাংলা অনুবাদ**
>
> - **খাওয়া ও হাঁটা স্বাভাবিক কি না:** গলার বেল্টে নড়াচড়ার সেন্সর এবং Week 5 এর anomaly পদ্ধতি।
> - **জ্বর:** গরুর শরীরের ভিতরের তাপমাত্রা প্রায় ৩৮ থেকে ৩৯ ডিগ্রি। চামড়ার ওপরের সেন্সর কম দেখায়, তাই শুধু পরিবর্তন দেখতে ব্যবহার করুন।
> - **কোথায় আছে:** GPS ও LoRa বেল্ট, Week 8 এর জিওফেন্স।
> - **গরমের কষ্ট:** বাতাসের তাপমাত্রা ও আর্দ্রতা মেপে ফ্যান ও পানির স্প্রে চালানো।
> - **প্রতি গরুর দুধ:** RFID কানের ট্যাগসহ ফ্লো মিটার বা দাঁড়িপাল্লা।
>
> **পশুর প্রতি সদয় হোন।** বেল্ট হালকা, পানিরোধী ও ধারহীন হতে হবে এবং আটকে গেলে যেন খুলে যায়। প্রতি সপ্তাহে চামড়া দেখুন। পশুর স্বাস্থ্যের কোনো পণ্য বিক্রির আগে পশু চিকিৎসকের পরামর্শ নিন।

## 7. Does it pay? An honest calculation

**Example A: one small field.** A 1.5 kW pump runs 6 hours a day for 120 days:

- Energy: 1.5 × 6 × 120 = 1,080 units (kWh)
- Cost: 1,080 × 6.04 taka = 6,523 taka per season
- Smart control saves 30%: **about 1,960 taka per season**

If your system costs 15,000 taka, the electricity alone needs more than 7 seasons to pay it back. A farmer will say no, and that is the right answer!

**Example B: one fish pond.** The fish are worth 300,000 taka. The aerator stops at 3 at night, and nobody knows. An alarm system for 12,000 taka that saves the fish **one time** has paid for itself 25 times.

**What we learn:**
1. Do not sell where the saving is small. Sell where the **loss** is big.
2. Good first customers: fish farms, poultry houses, greenhouses, pump owners with many fields, cold stores.
3. Always calculate **before** you make an offer. If it does not pay, say it. That farmer will recommend you to others.

(The prices are examples from 2026. Use the customer's own bill. Irrigation electricity was 6.04 taka per unit after June 2026.)

> **বাংলা অনুবাদ**
>
> **উদাহরণ ক: একটি ছোট জমি।** ১.৫ কিলোওয়াট পাম্প ১২০ দিন, দিনে ৬ ঘণ্টা চলে। বিদ্যুৎ ১,০৮০ ইউনিট, খরচ ৬,৫২৩ টাকা। ৩০% বাঁচলে মৌসুমে **প্রায় ১,৯৬০ টাকা**। আপনার সিস্টেমের দাম ১৫,০০০ টাকা হলে শুধু বিদ্যুৎ বাঁচিয়ে দাম উঠতে ৭ মৌসুমের বেশি লাগবে। কৃষক না বলবেন, আর তিনি ঠিকই বলবেন!
>
> **উদাহরণ খ: একটি মাছের পুকুর।** মাছের দাম ৩,০০,০০০ টাকা। রাত ৩টায় এয়ারেটর বন্ধ হয়ে গেল, কেউ জানে না। ১২,০০০ টাকার একটি অ্যালার্ম সিস্টেম **একবার** মাছ বাঁচালেই ২৫ গুণ দাম উঠে আসে।
>
> **যা শিখলাম:**  
> ১. যেখানে সাশ্রয় কম সেখানে বিক্রি করবেন না। যেখানে **ক্ষতির ঝুঁকি** বড় সেখানে করুন।  
> ২. প্রথম গ্রাহক হিসেবে ভালো: মাছের খামার, মুরগির খামার, গ্রিনহাউস, অনেক জমির পাম্প মালিক, কোল্ড স্টোরেজ।  
> ৩. অফার দেওয়ার **আগে** হিসাব করুন। লাভ না হলে সরাসরি বলুন। সেই কৃষকই অন্যদের কাছে আপনার নাম বলবেন।
>
> (দামগুলো ২০২৬ সালের উদাহরণ। গ্রাহকের নিজের বিল দেখে হিসাব করুন।)

## Quiz

1. 10 mm of rain fell on 1 decimal of land. How many liters?
2. The internet is off. Should the irrigation controller stop working?
3. Why does the pH controller wait after every dose?
4. When is the oxygen in a pond lowest?
5. A customer wants to save 2,000 taka per year with a system for 20,000 taka. What do you tell this customer?

<details>
<summary>Answers (উত্তর)</summary>

1. 40.47 × 10 = about 405 liters. (প্রায় ৪০৫ লিটার।)
2. No. It works with the soil sensor. (না। মাটির সেন্সর দিয়ে কাজ চালিয়ে যাবে।)
3. The liquid must mix. Without waiting it adds too much. (মিশতে সময় লাগে, না হলে বেশি পড়ে যায়।)
4. Just before sunrise. (সূর্য ওঠার ঠিক আগে।)
5. The truth: it needs 10 years to pay back. Look for a bigger problem to solve. (সত্যি কথা: টাকা উঠতে ১০ বছর লাগবে। আরও বড় কোনো সমস্যা খুঁজুন।)
</details>

**Next:** [Week 7: Smart factory](../week-07-smart-factory/README.md)
