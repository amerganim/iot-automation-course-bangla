# Week 8, Class 1: Tracking, sewing lines and worker safety

[Back to Week 8](README.md) · Next: [Class 2](class-2.md)

**Today you will learn:**
- how to know where every bundle is
- how to measure a sewing line like an industrial engineer
- how to call for help in one second
- how IoT can protect workers, and what it must never do

## 1. Where is my product?

Three ways to give a thing a name that a machine can read:

| | Barcode | QR code | RFID |
|---|---|---|---|
| Price per label | almost nothing | almost nothing | HF card about 20 to 50 taka, UHF label less in big numbers |
| Must see it? | yes, one by one | yes, one by one | no. Many at one time (UHF) |
| Wash or dirt | bad | bad | special tags survive washing |
| Reader | phone or scanner | every phone | RC522 is cheap, UHF is expensive |

**Three kinds of RFID:**

| Kind | Distance | Example |
|---|---|---|
| LF, 125 to 134 kHz | some centimeters | ear tags of animals |
| HF, 13.56 MHz | 2 to 5 cm | our RC522, ID cards |
| UHF, 860 to 960 MHz | some meters | 200 shirts in one closed carton |

UHF readers are radio devices. For Bangladesh the list of the organization GS1 shows the band 925 to 927 MHz. Ask **BTRC** before you import or install them.

**A security warning.** The number of a cheap RFID card can be copied in one minute. It is good for bundles. **Do not** use only this number to open a door or to pay money.

> **বাংলা অনুবাদ**
>
> কোনো জিনিসকে এমন নাম দেওয়ার তিনটি উপায়, যা মেশিন পড়তে পারে:
> - **বারকোড ও QR কোড:** লেবেল প্রায় বিনামূল্যে, কিন্তু একটি একটি করে চোখের সামনে ধরে পড়তে হয়। ধোয়া বা ময়লায় নষ্ট হয়। QR যেকোনো ফোন পড়তে পারে।
> - **RFID:** না দেখেও পড়া যায়, UHF হলে একসাথে অনেকগুলো। ধোয়া সহ্য করে এমন বিশেষ ট্যাগও আছে।
>
> **তিন ধরনের RFID:** LF (কয়েক সেমি, পশুর কানের ট্যাগ), HF ১৩.৫৬ MHz (২ থেকে ৫ সেমি, আমাদের RC522), UHF (কয়েক মিটার, এক কার্টনে ২০০ শার্ট একসাথে)।
>
> UHF রিডার একটি রেডিও যন্ত্র। GS1 সংস্থার তালিকায় বাংলাদেশের জন্য ৯২৫ থেকে ৯২৭ MHz ব্যান্ড দেওয়া আছে। আমদানি বা বসানোর আগে **BTRC** থেকে জেনে নিন।
>
> **নিরাপত্তা সতর্কতা:** সস্তা RFID কার্ডের নম্বর এক মিনিটেই নকল করা যায়। বান্ডেলের জন্য এটি ভালো। কিন্তু শুধু এই নম্বর দিয়ে দরজা খোলা বা টাকা লেনদেন করবেন **না**।

### Lab 8.1: Follow a bundle

![Wiring for the RFID reader](images/rfid.svg)

1. Install the library `MFRC522`.
2. Connect the module like the picture. **3.3 V only.** 5 V damages it.
3. Upload [w08_lab1_rfid_tracking.ino](code/w08_lab1_rfid_tracking/w08_lab1_rfid_tracking.ino). Touch a card.

**You should see** `Ready. Touch a card.` and then a line like this:

```json
{"station":"sewing-line-3","bundle":"93A41C2F","count":1}
```

4. Touch the same card again at once. Nothing happens for 3 seconds. This is on purpose: one bundle must not be counted two times.
5. **Next step:** put this message into Lab 3.1 and send it with MQTT to `iot/factory1/line3/telemetry`.

| Problem | What to do |
|---|---|
| `RFID reader not found` | Check SDA (GPIO 10), SCK (12), MOSI (11), MISO (13) and 3.3 V. Many modules come with loose pins: [solder them](../reference/soldering.md) |
| Reads only sometimes | Keep metal away. Metal under the card kills the signal |

> **বাংলা অনুবাদ**
>
> ১. `MFRC522` লাইব্রেরি ইনস্টল করুন।  
> ২. ছবি দেখে সংযোগ দিন। **শুধু ৩.৩ ভোল্ট**, ৫ ভোল্টে মডিউল নষ্ট হবে।  
> ৩. আপলোড করে কার্ড ছোঁয়ান। স্টেশন, বান্ডেল নম্বর ও গণনা দেখাবে।  
> ৪. একই কার্ড সাথে সাথে আবার ছোঁয়ালে ৩ সেকেন্ড কিছু হবে না। ইচ্ছা করেই এমন করা, যাতে একই বান্ডেল দুবার গোনা না হয়।  
> ৫. **পরের ধাপ:** Lab 3.1 এর সাথে মিলিয়ে MQTT দিয়ে সার্ভারে পাঠান।
>
> সমস্যা হলে তার ও ৩.৩ ভোল্ট দেখুন, পিনগুলো ঝালাই করা কি না দেখুন, আর কার্ডের নিচে ধাতু রাখবেন না।

## 2. The way of a shirt

**Fabric store → Cutting → Bundles with cards → Sewing lines → Quality check → Iron and pack → Shipping**

A shirt with a mistake goes back from the quality check to the sewing line.

The time problem is **between** the steps. The sewing of one shirt takes some minutes. But the bundle often waits for hours or days in a basket. This waiting material is called **WIP** (work in progress).

If you read the card at the end of every step, the server knows:
- where every order is **now**
- how long bundles wait, and where
- if the order can ship on time

You do not need a reader at every machine. Start with **3 points**: after cutting, after sewing, after packing. This already answers most questions of a merchandiser.

> **বাংলা অনুবাদ**
>
> শার্টের পথ: কাপড়ের গুদাম → কাটিং → কার্ডসহ বান্ডেল → সেলাই লাইন → মান পরীক্ষা → ইস্ত্রি ও প্যাক → শিপমেন্ট। ভুল থাকলে শার্টটি মান পরীক্ষা থেকে আবার সেলাই লাইনে ফিরে যায়।
>
> সময়ের সমস্যা ধাপগুলোর **মাঝখানে**। একটি শার্ট সেলাইয়ে কয়েক মিনিট লাগে, কিন্তু বান্ডেল ঝুড়িতে ঘণ্টার পর ঘণ্টা, কখনো কয়েক দিন পড়ে থাকে। এই অপেক্ষমাণ মালকে **WIP** বলে।
>
> প্রতিটি ধাপের শেষে কার্ড পড়লে সার্ভার জানে: প্রতিটি অর্ডার **এখন** কোথায়, বান্ডেল কোথায় কতক্ষণ আটকে থাকে, এবং অর্ডার সময়মতো যাবে কি না।
>
> প্রতিটি মেশিনে রিডার লাগবে না। **৩টি জায়গা** দিয়ে শুরু করুন: কাটিং, সেলাই ও প্যাকিং এর পরে। তাতেই একজন মার্চেন্ডাইজারের বেশিরভাগ প্রশ্নের উত্তর পাওয়া যায়।

## 3. The numbers of a sewing line

Learn these four numbers. Then you can talk to an industrial engineer (IE).

**SMV** (Standard Minute Value): the normal time for one piece. For example a polo shirt = 15 minutes.

**Line efficiency** = produced minutes ÷ available minutes

*Example:* 30 workers work 480 minutes = 14,400 available minutes. SMV is 12 minutes. They made 720 pieces = 8,640 produced minutes. Efficiency = 8,640 ÷ 14,400 = **60%**.

**DHU** (Defects per Hundred Units) = defects ÷ checked pieces × 100

*Example:* 500 pieces checked, 40 defects. DHU = **8**. A lower number is better.

**Line balancing.** The slowest step decides the speed of the line:

| Step | Seconds per piece |
|---|---|
| Collar | 40 |
| Shoulder | 45 |
| **Sleeve** | **70** |
| Side seam | 42 |

Every 70 seconds one shirt comes out: 3,600 ÷ 70 = **51 per hour**. Give the sleeve step two workers. It now needs 35 seconds. The slowest step is the shoulder with 45 seconds: 3,600 ÷ 45 = **80 per hour**. One more worker, but 57% more shirts!

**What can IoT do?** Count pieces at the end of **every step** automatically. Then the screen shows the bottleneck live, and not on the next day.

> **বাংলা অনুবাদ**
>
> এই চারটি সংখ্যা শিখলে ইন্ডাস্ট্রিয়াল ইঞ্জিনিয়ারের (IE) সাথে কথা বলতে পারবেন।
>
> **SMV:** একটি পিস বানাতে আদর্শ সময়, যেমন একটি পোলো শার্ট = ১৫ মিনিট।
>
> **লাইন দক্ষতা** = উৎপাদিত মিনিট ÷ মোট মিনিট। উদাহরণ: ৩০ জন × ৪৮০ মিনিট = ১৪,৪০০। SMV ১২, পিস ৭২০, উৎপাদিত মিনিট ৮,৬৪০। দক্ষতা **৬০%**।
>
> **DHU** = ত্রুটি ÷ পরীক্ষিত পিস × ১০০। উদাহরণ: ৫০০ পিসে ৪০ ত্রুটি হলে DHU = **৮**। যত কম তত ভালো।
>
> **লাইন ব্যালান্সিং:** সবচেয়ে ধীর ধাপই লাইনের গতি ঠিক করে। হাতা লাগাতে ৭০ সেকেন্ড লাগে, তাই ঘণ্টায় **৫১টি** শার্ট। হাতার কাজে দুইজন দিলে ৩৫ সেকেন্ড হবে। তখন সবচেয়ে ধীর ধাপ কাঁধ, ৪৫ সেকেন্ড, ঘণ্টায় **৮০টি**। মাত্র একজন বেশি লোক, কিন্তু ৫৭% বেশি শার্ট!
>
> **IoT কী করতে পারে?** **প্রতিটি ধাপের** শেষে নিজে নিজে পিস গুনতে পারে। তখন পর্দায় বটলনেক সাথে সাথে দেখা যায়, পরের দিন নয়।

## 4. Textile machines: weaving, knitting, dyeing

| Machine | What to measure | Why |
|---|---|---|
| Loom, knitting machine | running or stopped, speed, number of stops | many short stops are the hidden loss |
| Dyeing machine | temperature curve, water, steam, time | the wrong curve gives the wrong color, and the batch must be done again |
| Stenter (drying) | temperature, speed, gas | the biggest energy user |
| Spinning room | temperature and humidity | dry air breaks the yarn |
| Boiler | pressure, fuel, water | cost and safety |

**The best first project in a dyeing factory:** save the real temperature curve of every batch, and put it over the recipe curve. The dyeing master sees at once why batch 214 was wrong. No control, no risk, only watching.

> **বাংলা অনুবাদ**
>
> - **তাঁত ও নিটিং মেশিন:** চলছে না থেমে আছে, গতি, কতবার থামে। অনেক ছোট ছোট থামাই লুকানো ক্ষতি।
> - **ডাইং মেশিন:** তাপমাত্রার রেখা, পানি, বাষ্প, সময়। রেখা ভুল হলে রঙ ভুল হয়, পুরো ব্যাচ আবার করতে হয়।
> - **স্টেন্টার (শুকানো):** তাপমাত্রা, গতি, গ্যাস। সবচেয়ে বেশি জ্বালানি এখানেই লাগে।
> - **স্পিনিং রুম:** তাপমাত্রা ও আর্দ্রতা। শুকনো বাতাসে সুতা ছিঁড়ে যায়।
> - **বয়লার:** চাপ, জ্বালানি, পানি। খরচ ও নিরাপত্তা দুটোর জন্যই।
>
> **ডাইং কারখানায় সবচেয়ে ভালো প্রথম প্রজেক্ট:** প্রতিটি ব্যাচের আসল তাপমাত্রার রেখা জমা রেখে রেসিপির রেখার ওপর বসিয়ে দেখানো। ডাইং মাস্টার সাথে সাথে বুঝবেন ২১৪ নম্বর ব্যাচ কেন খারাপ হলো। কোনো নিয়ন্ত্রণ নেই, ঝুঁকিও নেই, শুধু দেখা।

## 5. Andon: help in one second

A needle breaks. The operator raises a hand. The supervisor is far away and does not see it. Eight minutes are gone, and 30 people further down the line have less work.

**Andon** is a Japanese idea. The operator presses a button. A light turns on, and the mechanic gets a message. We measure two times:
- how long until somebody **comes**
- how long until it is **solved**

The most important rule: **nobody gets punished for pressing the button.** If people are afraid, the button is dead.

### Lab 8.3: Build an andon

1. Connect three buttons to GND: machine **GPIO 6**, material **GPIO 7**, solved **GPIO 47**. LED (220 Ω) on **GPIO 15**, active buzzer on **GPIO 39** (plus) and GND.
2. Upload [w08_lab3_andon.ino](code/w08_lab3_andon/w08_lab3_andon.ino).
3. Press "machine". Wait 20 seconds. Press "solved".

**You should see:**

```text
Andon is ready.
{"line":"line-3","event":"call","problem":"machine"}
{"line":"line-3","event":"solved","problem":"machine","seconds":20}
Today: 1 problems, 20 seconds of waiting
```

4. **Make it better:** send the "call" message with MQTT, and let Node-RED write it to the mechanic's Telegram.

After one month you have a list: which problem, which line, how many minutes. This list is worth more than the hardware.

> **বাংলা অনুবাদ**
>
> সুই ভেঙে গেল। অপারেটর হাত তুললেন, কিন্তু সুপারভাইজার দূরে, দেখতে পাননি। আট মিনিট নষ্ট হলো, পিছনের ৩০ জনের কাজও কমে গেল।
>
> **অ্যান্ডন** একটি জাপানি ধারণা। অপারেটর বোতাম চাপেন, বাতি জ্বলে, মেকানিক মেসেজ পান। আমরা দুটি সময় মাপি: কেউ **আসতে** কত সময় লাগল, আর **সমাধান** হতে কত সময় লাগল।
>
> সবচেয়ে জরুরি নিয়ম: **বোতাম চাপার জন্য কাউকে শাস্তি দেওয়া যাবে না।** মানুষ ভয় পেলে বোতামটি আর কেউ চাপবে না।
>
> **ল্যাব:** তিনটি বোতাম: মেশিন GPIO 6, মাল GPIO 7, সমাধান GPIO 47। LED GPIO 15 এ, active বাজার (buzzer) GPIO 39 (প্লাস) ও GND তে। "মেশিন" চেপে ২০ সেকেন্ড পর "সমাধান" চাপুন। মোট অপেক্ষার সময় দেখাবে।
>
> এক মাস পর আপনার হাতে একটি তালিকা থাকবে: কোন সমস্যা, কোন লাইন, কত মিনিট। এই তালিকার দাম হার্ডওয়্যারের চেয়েও বেশি।

## 6. Worker safety and dignity

| Danger | IoT can help | Limit |
|---|---|---|
| Heat | show temperature and humidity on every floor, start fans | |
| Noise | sound level in weaving halls. Above 85 dB for a whole shift, ears need protection | |
| Dust, gas | warn early | cheap MQ sensors are only for learning. For life safety buy **certified** gas detectors |
| Fire | show that pumps, doors and alarm panel are ready | the fire alarm itself must be a **certified** system. Your ESP32 only watches it |
| Blocked exit door | door and light sensors | |
| Working alone | help button | |

**What IoT must never do:** count toilet breaks, listen to people, or watch single workers in secret. Measure **places and machines**. If you really need data about people, go back to the four questions in [Week 4, Class 2](../week-04-security/class-2.md#6-privacy-and-law).

> **বাংলা অনুবাদ**
>
> - **গরম:** প্রতি তলার তাপমাত্রা ও আর্দ্রতা দেখানো, ফ্যান চালানো।
> - **শব্দ:** উইভিং হলে শব্দের মাত্রা। পুরো শিফট ৮৫ dB এর বেশি হলে কানের সুরক্ষা লাগে।
> - **ধুলা ও গ্যাস:** আগেভাগে সতর্ক করা। সস্তা MQ সেন্সর শুধু শেখার জন্য। জীবন রক্ষার জন্য **সার্টিফাইড** গ্যাস ডিটেক্টর কিনুন।
> - **আগুন:** পাম্প, দরজা ও অ্যালার্ম প্যানেল প্রস্তুত কি না তা দেখানো। আসল ফায়ার অ্যালার্ম অবশ্যই **সার্টিফাইড** সিস্টেম হতে হবে, আপনার ESP32 শুধু সেটি দেখবে।
> - **বন্ধ বের হওয়ার পথ:** দরজা ও আলোর সেন্সর।
>
> **IoT কখনোই যা করবে না:** টয়লেট বিরতি গোনা, মানুষের কথা শোনা, বা গোপনে কোনো শ্রমিকের ওপর নজর রাখা। **জায়গা ও মেশিন** মাপুন। মানুষের তথ্য সত্যিই দরকার হলে Week 4 এর চারটি প্রশ্নে ফিরে যান।

## Quiz

1. You want to count 200 shirts in a closed carton. Barcode, HF or UHF?
2. Why does our program ignore the same card for 3 seconds?
3. 20 workers, 480 minutes, SMV 8, 960 pieces. What is the efficiency?
4. Which step decides the speed of a line?
5. May your ESP32 be the fire alarm of a factory?

<details>
<summary>Answers (উত্তর)</summary>

1. UHF RFID.
2. So one bundle is not counted two times. (যাতে একই বান্ডেল দুবার গোনা না হয়।)
3. 960 × 8 = 7,680. 20 × 480 = 9,600. 7,680 ÷ 9,600 = 80%. (৮০%।)
4. The slowest one, the bottleneck. (সবচেয়ে ধীর ধাপ, অর্থাৎ বটলনেক।)
5. No. It must be a certified system. (না। সার্টিফাইড সিস্টেম লাগবে।)
</details>

**Next:** [Class 2: Cold chain, trucks and warehouse](class-2.md)
