# Week 5, Class 1: Find problems early

[Back to Week 5](README.md) · Next: [Class 2](class-2.md)

**Today you will learn:**
- what AI, ML and AIoT mean
- when a simple rule is better than AI
- how a device learns what is normal
- how to collect good vibration data

## 1. AI, ML and AIoT

| Word | Meaning | Example |
|---|---|---|
| **AI** | A computer does work that needs thinking | A phone knows your face |
| **ML** | One way to make AI. The computer learns from examples | 1000 photos of sick leaves |
| **AIoT** | ML and IoT together | A pump says: "I will break soon" |

Think about a mother. She hears one small cough and knows that her child is sick. Nobody gave her a rule. She learned from many days. Machine learning is the same: **many examples, then a good guess**.

A guess is not the truth. The model can be wrong. We always plan for this.

> **বাংলা অনুবাদ**
>
> - **AI:** কম্পিউটার এমন কাজ করে যাতে চিন্তা লাগে। যেমন ফোন আপনার মুখ চিনতে পারে।
> - **ML:** AI বানানোর একটি উপায়। কম্পিউটার উদাহরণ দেখে শেখে। যেমন রোগাক্রান্ত পাতার ১০০০টি ছবি।
> - **AIoT:** ML ও IoT একসাথে। যেমন পাম্প নিজেই বলে, "আমি শিগগির নষ্ট হব।"
>
> একজন মায়ের কথা ভাবুন। সন্তানের একটি ছোট কাশি শুনেই তিনি বোঝেন সে অসুস্থ। কেউ তাকে নিয়ম শিখিয়ে দেয়নি, অনেক দিনের অভিজ্ঞতা থেকে শিখেছেন। মেশিন লার্নিংও তাই: **অনেক উদাহরণ, তারপর একটি ভালো অনুমান**।
>
> অনুমান মানে নিশ্চিত সত্য নয়। মডেল ভুল করতে পারে। আমরা সবসময় সেটি মাথায় রেখে পরিকল্পনা করি।

## 2. Rule or machine learning?

Many people want to use AI for everything. A professional starts with the simplest thing that works.

| Question | Use |
|---|---|
| Is the water tank empty? | A rule: `if (tank == empty)` |
| Is the fridge warmer than 8 °C? | A rule with a limit |
| Does this motor sound strange? | Anomaly detection |
| Is this leaf sick, and which sickness? | Machine learning with photos |

**Choose a rule when** you can write the limit on paper. It is easy to test, easy to explain, and it needs no data.

**Choose machine learning when** you can see the problem, but you cannot write the rule.

> **বাংলা অনুবাদ**
>
> অনেকে সব কাজে AI ব্যবহার করতে চান। একজন পেশাদার আগে সবচেয়ে সহজ সমাধানটি দিয়ে শুরু করেন।
>
> - ট্যাংক কি খালি? → একটি সাধারণ নিয়ম।
> - ফ্রিজ কি ৮ ডিগ্রির বেশি গরম? → সীমা দেওয়া একটি নিয়ম।
> - মোটরের শব্দ কি অস্বাভাবিক? → অস্বাভাবিকতা শনাক্ত করা (anomaly detection)।
> - পাতাটি কি রোগাক্রান্ত, কোন রোগ? → ছবি দিয়ে মেশিন লার্নিং।
>
> **নিয়ম বেছে নিন** যখন সীমাটি কাগজে লিখতে পারেন। এটি পরীক্ষা করা ও বোঝানো সহজ, ডেটাও লাগে না।
>
> **মেশিন লার্নিং বেছে নিন** যখন সমস্যাটি দেখতে পান, কিন্তু নিয়মটি লিখতে পারেন না।

## 3. Three ways to take care of a machine

| Way | What people do | Problem |
|---|---|---|
| **Reactive** | Repair after it breaks | The whole line stops. Very expensive |
| **Preventive** | Change parts every 6 months | You throw away good parts |
| **Predictive** | Measure, and repair just before it breaks | You need sensors and knowledge |

**Example.** One dyeing machine stops for 5 hours. One hour without production costs the factory 40,000 taka. The loss is 200,000 taka. A sensor system for 25,000 taka that prevents **one** such stop has paid for itself many times.

This is how you explain AIoT to a factory owner. Do not talk about AI. Talk about **hours and taka**.

> **বাংলা অনুবাদ**
>
> - **Reactive:** নষ্ট হওয়ার পরে ঠিক করা। পুরো লাইন বন্ধ হয়ে যায়, খরচ অনেক।
> - **Preventive:** প্রতি ৬ মাসে যন্ত্রাংশ বদলানো। এতে ভালো যন্ত্রাংশও ফেলে দেওয়া হয়।
> - **Predictive:** মেপে দেখা এবং নষ্ট হওয়ার ঠিক আগে ঠিক করা। এর জন্য সেন্সর ও জ্ঞান লাগে।
>
> **উদাহরণ:** একটি ডাইং মেশিন ৫ ঘণ্টা বন্ধ। প্রতি ঘণ্টায় ক্ষতি ৪০,০০০ টাকা হলে মোট ক্ষতি ২,০০,০০০ টাকা। ২৫,০০০ টাকার একটি সেন্সর সিস্টেম যদি এমন **একটি** ঘটনাও ঠেকায়, তাহলে তার দাম বহুগুণে উঠে আসে।
>
> কারখানার মালিককে AIoT এভাবেই বোঝাতে হয়। AI নিয়ে কথা বলবেন না। **ঘণ্টা ও টাকা** নিয়ে কথা বলুন।

(These numbers are an example. Ask every customer for the real cost of one stopped hour.)

> **বাংলা:** এই সংখ্যাগুলো শুধু উদাহরণ। প্রতিটি গ্রাহকের কাছ থেকে এক ঘণ্টা বন্ধ থাকার আসল খরচ জেনে নিন।

## 4. Teach a device what is normal

You have 50 motors. One is normal at 50 °C, another at 70 °C. You cannot write 50 different limits by hand. So the device learns its own normal value.

It uses three numbers:

| Number | Question | Example |
|---|---|---|
| **mean** | What is the normal value? | 50.1 °C |
| **spread** | How much does it normally move? | 0.6 °C |
| **score** | How strange is the new value? | (62.2 − 50.1) ÷ 0.6 = 20 |

- Score 0 to 3: normal.
- Score higher than 4, three times one after another: **alarm**.

Why three times? One strange value can be electrical noise. Three in a row is a real change.

Why does the device not learn from strange values? If it learns them, the problem becomes "normal", and the alarm stops.

> **বাংলা অনুবাদ**
>
> আপনার ৫০টি মোটর আছে। একটির স্বাভাবিক তাপমাত্রা ৫০ ডিগ্রি, আরেকটির ৭০ ডিগ্রি। হাতে ৫০টি আলাদা সীমা লেখা সম্ভব নয়। তাই ডিভাইস নিজেই তার স্বাভাবিক মান শিখে নেয়।
>
> সে তিনটি সংখ্যা ব্যবহার করে:
> - **mean:** স্বাভাবিক মান কত? যেমন ৫০.১ ডিগ্রি।
> - **spread:** সাধারণত কতটা ওঠানামা করে? যেমন ০.৬ ডিগ্রি।
> - **score:** নতুন মান কতটা অস্বাভাবিক? যেমন (৬২.২ − ৫০.১) ÷ ০.৬ = ২০।
>
> স্কোর ০ থেকে ৩ হলে স্বাভাবিক। পরপর তিনবার ৪ এর বেশি হলে **অ্যালার্ম**।
>
> **তিনবার কেন?** একটি অদ্ভুত মান বৈদ্যুতিক নয়েজ হতে পারে। পরপর তিনটি মানে সত্যিই কিছু বদলেছে।
>
> **অদ্ভুত মান থেকে সে শেখে না কেন?** শিখলে সমস্যাটাই "স্বাভাবিক" হয়ে যাবে, আর অ্যালার্ম থেমে যাবে।

### Lab 5.1: The device learns normal

No wiring is needed. Upload [w05_lab1_anomaly_detector.ino](code/w05_lab1_anomaly_detector/w05_lab1_anomaly_detector.ino). The brain is in the file [anomaly.h](code/w05_lab1_anomaly_detector/anomaly.h).

1. Wait 30 seconds. The device is learning.
2. Type `x` and press Enter. The practice motor becomes 12 °C hotter for 10 seconds.

**You should see** something like this (your numbers will be a little different):

```text
value 49.55  normal 50.04  spread 0.59  score 0.8  learning
value 49.66  normal 50.04  spread 0.59  score 0.6  ok
value 62.23  normal 50.08  spread 0.57  score 21.5  ok
value 62.63  normal 50.08  spread 0.57  score 22.2  ok
value 62.23  normal 50.08  spread 0.57  score 21.5  ALARM
>>> Send one message to the engineer <<<
```

**Know the limit of this method.** If the motor becomes hotter very slowly, only 0.01 °C with every reading, the device **does not see it**. It learns the slow change as normal. We tested this: the motor went from 50 °C to 87 °C and no alarm came. So professionals always use two protections together:

1. anomaly detection for fast changes
2. a fixed limit for slow changes, for example "never more than 80 °C"

> **বাংলা অনুবাদ**
>
> কোনো তার লাগবে না। ৩০ সেকেন্ড অপেক্ষা করুন, ডিভাইস শিখছে। তারপর `x` লিখে Enter চাপুন। অনুশীলনের মোটরটি ১০ সেকেন্ডের জন্য ১২ ডিগ্রি বেশি গরম হবে। তৃতীয় অদ্ভুত রিডিং এ অ্যালার্ম আসবে।
>
> **এই পদ্ধতির সীমা জানুন।** মোটর যদি খুব ধীরে গরম হয়, প্রতি রিডিং এ মাত্র ০.০১ ডিগ্রি, তাহলে ডিভাইস **তা ধরতে পারে না**। ধীর পরিবর্তনকে সে স্বাভাবিক বলে শিখে নেয়। আমরা পরীক্ষা করে দেখেছি: মোটর ৫০ থেকে ৮৭ ডিগ্রি হয়েছে, কিন্তু কোনো অ্যালার্ম আসেনি। তাই পেশাদাররা দুটি সুরক্ষা একসাথে রাখেন:  
> ১. দ্রুত পরিবর্তনের জন্য anomaly detection  
> ২. ধীর পরিবর্তনের জন্য নির্দিষ্ট সীমা, যেমন "কখনোই ৮০ ডিগ্রির বেশি নয়"

## 5. Vibration: the voice of a machine

A good motor vibrates a little. A bad motor vibrates in a different way:

| Problem | What you feel |
|---|---|
| Something is not balanced (broken fan blade) | strong, regular shaking |
| Loose screw on the base | strong and wild shaking |
| Bad bearing | small, short, hard hits |
| Shaft is not straight | shaking along the shaft |

The sensor gives 200 values every second for 3 directions. That is 600 numbers. We make **5 useful numbers** from them. These are called **features**:

- **rms x, y, z**: the strength of the vibration in each direction
- **peak**: the biggest hit
- **crest** = peak ÷ rms. A high value means short, hard hits

> **বাংলা অনুবাদ**
>
> ভালো মোটর অল্প কাঁপে। খারাপ মোটর অন্যভাবে কাঁপে:
>
> - **ভারসাম্য নেই** (ফ্যানের পাখা ভাঙা): জোরে ও নিয়মিত কাঁপুনি।
> - **নিচের স্ক্রু ঢিলা:** জোরে ও এলোমেলো কাঁপুনি।
> - **বেয়ারিং খারাপ:** ছোট ছোট শক্ত ধাক্কা।
> - **শ্যাফট সোজা নয়:** শ্যাফট বরাবর কাঁপুনি।
>
> সেন্সর তিন দিকে প্রতি সেকেন্ডে ২০০টি করে মান দেয়, মোট ৬০০টি সংখ্যা। আমরা তা থেকে **৫টি কাজের সংখ্যা** বানাই। এগুলোকে **ফিচার** বলে:
> - **rms x, y, z:** তিন দিকে কম্পনের জোর।
> - **peak:** সবচেয়ে বড় ধাক্কা।
> - **crest** = peak ÷ rms। বেশি হলে বুঝবেন ছোট কিন্তু শক্ত ধাক্কা আছে।

### Lab 5.2: Collect vibration data

![Wiring for MPU6050](images/mpu6050.svg)

1. Install the library `Adafruit MPU6050` with all its dependencies.
2. Connect VCC to 3V3, GND to GND, SDA to GPIO 8, SCL to GPIO 9.
3. Fix the sensor **hard** on the fan body with a cable tie or strong tape. A loose sensor measures itself, not the fan.
4. Upload [w05_lab2_vibration_logger.ino](code/w05_lab2_vibration_logger/w05_lab2_vibration_logger.ino).
5. The fan runs normally. Type `0`. Collect 100 lines (100 seconds). Type `s` to stop.
6. Turn off the fan. Put a small piece of tape on **one** blade. Now it is not balanced. Turn it on. Type `1`. Collect 100 lines.
7. Copy all lines from the Serial Monitor to a file `my_data.csv`.

**You should see lines like this:** `0.2481,0.1688,0.0901,1.0288,3.284,0`

**Safety:** use only a small USB or 12 V DC fan. Turn it off before you touch the blades.

> **বাংলা অনুবাদ**
>
> ১. `Adafruit MPU6050` লাইব্রেরি ইনস্টল করুন।  
> ২. VCC → 3V3, GND → GND, SDA → GPIO 8, SCL → GPIO 9।  
> ৩. সেন্সরটি ফ্যানের গায়ে **শক্ত করে** লাগান। ঢিলা থাকলে সেন্সর ফ্যানের নয়, নিজের কম্পন মাপবে।  
> ৪. কোড আপলোড করুন।  
> ৫. ফ্যান স্বাভাবিক চলছে। `0` লিখে ১০০ লাইন নিন। `s` লিখে থামান।  
> ৬. ফ্যান বন্ধ করে **একটি** পাখায় ছোট টেপ লাগান। এখন ভারসাম্য নেই। ফ্যান চালিয়ে `1` লিখে ১০০ লাইন নিন।  
> ৭. সব লাইন কপি করে `my_data.csv` ফাইলে রাখুন।
>
> **নিরাপত্তা:** শুধু ছোট USB বা ১২ ভোল্ট DC ফ্যান ব্যবহার করুন। পাখায় হাত দেওয়ার আগে বন্ধ করুন।

**An honest word about this sensor.** The MPU6050 is cheap and good for learning. With 200 readings per second it sees shaking up to about 100 times per second. A bad bearing often makes much faster hits, some thousand times per second. For a real factory motor use an industrial vibration sensor, for example with 4–20 mA or RS-485 output. The method stays the same.

> **বাংলা:** MPU6050 সস্তা এবং শেখার জন্য ভালো। সেকেন্ডে ২০০টি রিডিং নিলে এটি সেকেন্ডে প্রায় ১০০ বার পর্যন্ত কাঁপুনি দেখতে পায়। খারাপ বেয়ারিং এর ধাক্কা অনেক সময় সেকেন্ডে কয়েক হাজার বার হয়। তাই আসল কারখানার মোটরে শিল্পমানের কম্পন সেন্সর ব্যবহার করুন, যেমন 4–20 mA বা RS-485 আউটপুটসহ। পদ্ধতি একই থাকে।

## 6. Good data is more important than a clever model

"Garbage in, garbage out." If the examples are bad, the model is bad.

1. **Enough:** at least 100 lines for each label.
2. **Balanced:** about the same number of 0 and 1.
3. **Different situations:** day and night, slow and fast, empty and full. Otherwise the model only knows one situation.
4. **Correct labels:** one wrong label teaches a wrong lesson.
5. **Same position:** the sensor must be in the same place for training and for real use.
6. **Write a note:** date, machine, speed, who collected it. In 6 months you will need it.

**The biggest problem in real factories:** there is much normal data, but almost no data of broken machines. Then you start with **anomaly detection** (part 4). It needs only normal data.

> **বাংলা অনুবাদ**
>
> "আবর্জনা দিলে আবর্জনাই পাবেন।" উদাহরণ খারাপ হলে মডেলও খারাপ হবে।
>
> ১. **যথেষ্ট:** প্রতিটি লেবেলের জন্য কমপক্ষে ১০০ লাইন।  
> ২. **সমান:** 0 ও 1 প্রায় সমান সংখ্যায়।  
> ৩. **নানা অবস্থা:** দিন ও রাত, ধীর ও দ্রুত, খালি ও ভরা।  
> ৪. **সঠিক লেবেল:** একটি ভুল লেবেল ভুল শিক্ষা দেয়।  
> ৫. **একই জায়গা:** ট্রেনিং ও আসল ব্যবহারে সেন্সর একই জায়গায় থাকবে।  
> ৬. **নোট লিখুন:** তারিখ, মেশিন, গতি, কে সংগ্রহ করেছে।
>
> **আসল কারখানার সবচেয়ে বড় সমস্যা:** স্বাভাবিক ডেটা অনেক, কিন্তু নষ্ট মেশিনের ডেটা প্রায় নেই। তখন **anomaly detection** (৪ নম্বর অংশ) দিয়ে শুরু করুন। এতে শুধু স্বাভাবিক ডেটাই যথেষ্ট।

## Quiz

1. You want to stop a pump when the tank is empty. Rule or machine learning?
2. The normal value is 20, the spread is 2, the new value is 30. What is the score?
3. Why does the detector wait for three strange values?
4. A motor becomes 1 °C hotter every week. Which protection finds this?
5. Why must the sensor be fixed very hard?

<details>
<summary>Answers (উত্তর)</summary>

1. A rule. (সাধারণ নিয়ম।)
2. (30 − 20) ÷ 2 = 5. (৫।)
3. One strange value can be noise. (একটি অদ্ভুত মান নয়েজ হতে পারে।)
4. A fixed limit. Anomaly detection learns slow changes as normal. (নির্দিষ্ট সীমা। কারণ anomaly detection ধীর পরিবর্তনকে স্বাভাবিক বলে শিখে নেয়।)
5. A loose sensor measures its own shaking. (ঢিলা সেন্সর নিজের কাঁপুনি মাপে।)
</details>

**Next:** [Class 2: Train a model and run it on the ESP32](class-2.md)
