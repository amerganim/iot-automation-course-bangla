# Week 10, Class 1: From prototype to product

[Back to Week 10](README.md) · Next: [Class 2](class-2.md)

**Today you will learn:**
- what is different between a prototype and a product
- how to use the professional template of this course
- how to test like a product company
- how to build a box that lives for years

## 1. Prototype or product?

| | Prototype | Product |
|---|---|---|
| Wires | breadboard | screw terminals, soldered board |
| Wi-Fi password | in the code | set with a phone, in flash |
| Internet off | data is lost | data waits in flash |
| Program hangs | you press reset | it restarts itself |
| New version | USB cable | over the internet, and it can go back |
| Something breaks | nobody knows | an alert comes |
| Box | none | closed, labeled, right IP rating |
| Documents | in your head | on paper, for other people |

A prototype answers: "Is it possible?" A product answers: "Can the customer **trust** it?"

**A rule of thumb for the price:** the prototype is only about 20% of the work. The way to a product is the other 80%. Nobody measured this exactly, but it protects you from offers that are too cheap.

> **বাংলা অনুবাদ**
>
> - **তার:** প্রোটোটাইপে ব্রেডবোর্ড, পণ্যে স্ক্রু টার্মিনাল ও ঝালাই করা বোর্ড।
> - **Wi-Fi পাসওয়ার্ড:** প্রোটোটাইপে কোডের ভিতরে, পণ্যে ফোন দিয়ে সেট করা হয়।
> - **ইন্টারনেট না থাকলে:** প্রোটোটাইপে ডেটা হারায়, পণ্যে ফ্ল্যাশে অপেক্ষা করে।
> - **প্রোগ্রাম আটকে গেলে:** প্রোটোটাইপে আপনি রিসেট চাপেন, পণ্য নিজেই রিস্টার্ট হয়।
> - **নতুন ভার্সন:** প্রোটোটাইপে USB তার, পণ্যে ইন্টারনেট দিয়ে, দরকারে আগেরটিতে ফিরতেও পারে।
> - **বাক্স ও কাগজপত্র:** পণ্যে বন্ধ, লেবেল দেওয়া বাক্স এবং অন্যদের জন্য লেখা নির্দেশনা থাকে।
>
> প্রোটোটাইপ উত্তর দেয়: "এটি কি সম্ভব?" পণ্য উত্তর দেয়: "গ্রাহক কি এর ওপর **ভরসা** করতে পারেন?"
>
> **দাম ঠিক করার মোটামুটি নিয়ম:** প্রোটোটাইপ কাজের মাত্র ২০% এর মতো, পণ্য বানাতে লাগে বাকি ৮০%। কেউ এটি নিখুঁতভাবে মাপেনি, কিন্তু নিয়মটি আপনাকে খুব কম দামের অফার থেকে বাঁচাবে।

## 2. The professional template

You do not write everything new for every customer. A professional has a **template**. In ours, you change only one file: [my_project.h](code/w10_pro_firmware/my_project.h).

```mermaid
flowchart TD
    P[my_project.h<br>YOUR rules] --> Q[offline_queue.h<br>saves in flash]
    Q --> M[Main loop<br>sends by MQTT]
    P --> C[Control task<br>10 times per second]
    W[Watchdog] -.-> M
    W -.-> C
```

The control task also works without internet. The watchdog looks at both. If one of them hangs, the board restarts.

| File | Job | Learned in |
|---|---|---|
| `my_project.h` | your sensors, rules and orders | you write it |
| `config.h` | version, pins, setup password | Week 4 |
| `settings.h` | Wi-Fi and server settings in flash | Lab 4.4 |
| `setup_portal.h` | web page for the phone | new |
| `offline_queue.h` | keeps data until the server has it | Lab 8.2 |
| `ota_update.h` | update with SHA-256 check | Lab 4.3 |

You see: you already know most parts! This week you put them together.

> **বাংলা অনুবাদ**
>
> প্রতিটি গ্রাহকের জন্য সবকিছু নতুন করে লিখবেন না। পেশাদারের একটি **টেমপ্লেট** থাকে। আমাদের টেমপ্লেটে শুধু একটি ফাইল বদলাতে হয়: `my_project.h`।
>
> কন্ট্রোল টাস্ক ইন্টারনেট ছাড়াও কাজ করে। ওয়াচডগ দুটি অংশেই নজর রাখে। কোনোটি আটকে গেলে বোর্ড রিস্টার্ট হয়।
>
> - `my_project.h`: আপনার সেন্সর, নিয়ম ও নির্দেশ।
> - `config.h`: ভার্সন, পিন, সেটআপের পাসওয়ার্ড।
> - `settings.h`: ফ্ল্যাশে রাখা Wi-Fi ও সার্ভারের সেটিংস (Lab 4.4)।
> - `setup_portal.h`: ফোনের জন্য ওয়েব পেজ।
> - `offline_queue.h`: সার্ভার না পাওয়া পর্যন্ত ডেটা রাখে (Lab 8.2)।
> - `ota_update.h`: SHA-256 যাচাইসহ আপডেট (Lab 4.3)।
>
> দেখলেন তো, বেশিরভাগ অংশ আপনি আগেই শিখেছেন! এই সপ্তাহে শুধু একসাথে জোড়া দেবেন।

### Lab 10.1: Set up a device with your phone

1. Connect: LED (220 Ω) to **GPIO 15**, button between **GPIO 6** and GND, relay module to **GPIO 41**.
2. In [config.h](code/w10_pro_firmware/config.h) change `SETUP_PASSWORD`. Use 8 letters or more.
3. In the Arduino IDE choose **Tools > Flash Size** (8 MB or 16 MB, see your board) and **Tools > Partition Scheme > 8M with spiffs (3MB APP/1.5MB SPIFFS)**.
4. Upload [w10_pro_firmware.ino](code/w10_pro_firmware/w10_pro_firmware.ino). The LED blinks fast. The device waits for you.
5. On your phone connect to the Wi-Fi `IoT-Setup-xxxx` with your setup password. The phone may say "no internet". Stay connected.
6. Open `http://192.168.4.1`. Fill in the form. For the server from Week 3:

| Field | Value |
|---|---|
| MQTT server | the IP address of your PC |
| MQTT port | `1883` (the course server has no TLS. A real server: `8883`) |
| MQTT user, password | from your `settings.env` |
| Site name, device name | `farm1`, `pro01` |

7. Press **Save**. The device restarts and connects. The LED stays on.

**You should see** in the Serial Monitor: `Version 1.0.0. Restart reason: normal restart`, then `Connecting to the server... OK`. In Grafana open **IoT Course - Device health**. Your device is there.

To change the settings later: hold the button on GPIO 6 and press RST.

> **বাংলা অনুবাদ**
>
> ১. LED → GPIO 15, বোতাম → GPIO 6 ও GND, রিলে → GPIO 41।  
> ২. `config.h` এ `SETUP_PASSWORD` বদলান (৮ অক্ষর বা বেশি)।  
> ৩. Flash Size এবং Partition Scheme ঠিক করুন।  
> ৪. আপলোড করুন। LED দ্রুত মিটমিট করবে, মানে ডিভাইস সেটআপের অপেক্ষায় আছে।  
> ৫. ফোনে `IoT-Setup-xxxx` Wi-Fi তে যুক্ত হোন। ফোন "ইন্টারনেট নেই" বললেও যুক্ত থাকুন।  
> ৬. ব্রাউজারে `http://192.168.4.1` খুলে ফরম পূরণ করুন। কোর্সের সার্ভারের জন্য পোর্ট `1883`, আসল সার্ভারের জন্য `8883`।  
> ৭. **Save** চাপুন। ডিভাইস রিস্টার্ট হয়ে সার্ভারে যুক্ত হবে। Grafana তে **IoT Course - Device health** খুলে দেখুন।
>
> পরে সেটিংস বদলাতে: GPIO 6 এর বোতাম চেপে ধরে RST চাপুন।

## 3. Your project in one file

`my_project.h` has only four functions:

| Function | When | What you write |
|---|---|---|
| `startProject()` | one time, at the very beginning | outputs to the **safe** state |
| `runControl()` | 10 times per second, also without internet | your rules. Never a long `delay()` |
| `readValues()` | before every message | your measurements |
| `handleCommand()` | when an order comes | check the value, then do it |

### Lab 10.2: Build your own product

Make a temperature alarm for a server room:

1. Open `my_project.h`. Add your sensor from Lab 1.5.
2. In `runControl()`: read the sensor every 2 seconds (use `millis()`). Over 30 °C: relay ON (fan). Under 27 °C: relay OFF.
3. In `readValues()`: send the real temperature.
4. In `handleCommand()`: accept `{"limit": 28}`. Allow only values from 20 to 40.
5. Upload. Then change the limit from MQTTX: publish to `iot/farm1/pro01/cmd`.

Do you need a complete example? Look at the final project: [capstone_smart_irrigation](../week-12-15-capstone/example-smart-irrigation/firmware/capstone_smart_irrigation/my_project.h). It is the same template, only with another `my_project.h`.

> **বাংলা অনুবাদ**
>
> `my_project.h` এ মাত্র চারটি ফাংশন:
> - `startProject()`: একদম শুরুতে একবার চলে। আউটপুটকে **নিরাপদ** অবস্থায় রাখুন।
> - `runControl()`: সেকেন্ডে ১০ বার চলে, ইন্টারনেট ছাড়াও। এখানে আপনার নিয়ম লিখুন, লম্বা `delay()` দেবেন না।
> - `readValues()`: প্রতিটি মেসেজের আগে চলে। এখানে মাপগুলো দিন।
> - `handleCommand()`: নির্দেশ এলে চলে। আগে মান যাচাই করুন, তারপর কাজ করুন।
>
> **ল্যাব:** সার্ভার রুমের তাপমাত্রা অ্যালার্ম বানান। ৩০ ডিগ্রির বেশি হলে ফ্যান চালু, ২৭ এর নিচে বন্ধ। সীমা MQTT দিয়ে বদলানো যাবে, তবে শুধু ২০ থেকে ৪০ এর মধ্যে। সম্পূর্ণ উদাহরণ দেখতে ফাইনাল প্রজেক্টের `my_project.h` খুলুন।

### Lab 10.3: The torture test

Now try to **break** your device. If you do not do it, the customer will.

| # | Do this | A good device does this |
|---|---|---|
| 1 | Pull out the power 10 times, quickly | always starts again, relay is OFF at the start |
| 2 | Turn off the Wi-Fi router for 10 minutes | control still works. Later all old data arrives |
| 3 | Stop the MQTT broker for 10 minutes | the same. `waiting` in the health report goes up and comes back to 0 |
| 4 | Change the Wi-Fi password of the router | hold the button, set the new password with the phone |
| 5 | Send nonsense: `hello`, `{"limit": 9999}`, an empty message | ignores it, does not crash |
| 6 | Pull out the sensor while it runs | reports a fault and goes to the safe state |
| 7 | Write `if (command["hang"] == 1) while (true) {}` into `handleCommand()` and upload. Then send `{"hang": 1}` | the program hangs. After 60 seconds the watchdog restarts it. The health report says `watchdog`. Remove the line after the test |
| 8 | Let it run for 7 days | `free_memory` does not go down day by day |

Write the date and the result of every test in a table. This paper is your **test report**. Customers love it.

> **বাংলা অনুবাদ**
>
> এবার নিজের ডিভাইসটি **ভাঙার** চেষ্টা করুন। আপনি না করলে গ্রাহক করবেন।  
> ১. দ্রুত ১০ বার পাওয়ার খুলুন ও লাগান: প্রতিবার চালু হবে, শুরুতে রিলে OFF থাকবে।  
> ২. ১০ মিনিট রাউটার বন্ধ রাখুন: নিয়ন্ত্রণ চলবে, পরে সব পুরনো ডেটা পৌঁছাবে।  
> ৩. ১০ মিনিট MQTT ব্রোকার বন্ধ রাখুন: একই ফল।  
> ৪. রাউটারের পাসওয়ার্ড বদলান: বোতাম চেপে ফোন দিয়ে নতুন পাসওয়ার্ড দিন।  
> ৫. আজেবাজে মেসেজ পাঠান: উপেক্ষা করবে, ক্র্যাশ করবে না।  
> ৬. চলার সময় সেন্সর খুলে ফেলুন: সমস্যা জানাবে ও নিরাপদ অবস্থায় যাবে।  
> ৭. `handleCommand()` এ `if (command["hang"] == 1) while (true) {}` লিখে আপলোড করুন, তারপর `{"hang": 1}` পাঠান: প্রোগ্রাম আটকে যাবে, ৬০ সেকেন্ড পর ওয়াচডগ রিস্টার্ট করবে এবং health report এ `watchdog` দেখাবে। পরীক্ষার পর লাইনটি মুছে ফেলুন।  
> ৮. ৭ দিন চালিয়ে রাখুন: `free_memory` দিন দিন কমবে না।
>
> প্রতিটি পরীক্ষার তারিখ ও ফল টেবিলে লিখুন। এই কাগজটিই আপনার **টেস্ট রিপোর্ট**, গ্রাহক এটি খুব পছন্দ করেন।

## 4. Electronics that live long

| Danger | Protection |
|---|---|
| Bad power, voltage peaks | industrial 24 V supply on a DIN rail, then a good DC-DC converter to 5 V |
| Short circuit | a **fuse** for every group |
| Relay and motor noise | diode at DC coils, RC snubber at AC coils, signal cable away from power cable |
| Long sensor cable | RS-485 or 4–20 mA, shielded cable, shield connected at **one** end |
| 24 V at an analog input by mistake | an input module with isolation, for example "8 × 4–20 mA to RS-485 Modbus". You read it like in Lab 2.6 |
| Water and dust | the right box and cable glands |
| Heat | no direct sun, space around the supply, measure the temperature inside |
| Loose wires | screw or spring terminals with **ferrules** on the wire ends |
| Lightning at outside cables | surge protection, good earth |

For 1 to 10 pieces use modules on a DIN rail. For more than about 20 pieces think about your own circuit board (PCB). KiCad is free, and a PCB factory sends you boards for little money. First read the [hardware guide of Espressif](https://docs.espressif.com/projects/esp-hardware-design-guidelines/en/latest/esp32s3/schematic-checklist.html): it tells which pins are not quiet at the start.

> **বাংলা অনুবাদ**
>
> - **খারাপ বিদ্যুৎ:** DIN রেলে শিল্পমানের ২৪ ভোল্ট সাপ্লাই, তারপর ভালো DC-DC কনভার্টার দিয়ে ৫ ভোল্ট।
> - **শর্ট সার্কিট:** প্রতিটি গ্রুপে একটি **ফিউজ**।
> - **রিলে ও মোটরের নয়েজ:** DC কয়েলে ডায়োড, AC কয়েলে RC স্নাবার, সিগন্যালের তার পাওয়ার ক্যাবল থেকে দূরে।
> - **লম্বা সেন্সর তার:** RS-485 বা 4–20 mA, শিল্ডেড ক্যাবল, শিল্ড শুধু **এক** মাথায় যুক্ত।
> - **ভুলে অ্যানালগ ইনপুটে ২৪ ভোল্ট:** আইসোলেশনসহ ইনপুট মডিউল নিন, যেমন "৮টি 4–20 mA থেকে RS-485 Modbus"। এটি Lab 2.6 এর মতোই পড়বেন।
> - **পানি ও ধুলা:** সঠিক বাক্স ও ক্যাবল গ্ল্যান্ড।
> - **তাপ:** সরাসরি রোদে নয়, ভিতরের তাপমাত্রা মাপুন।
> - **ঢিলা তার:** তারের মাথায় **ফেরুল** দিয়ে স্ক্রু বা স্প্রিং টার্মিনাল।
> - **বজ্রপাত:** বাইরের তারে সার্জ প্রোটেকশন ও ভালো আর্থিং।
>
> ১ থেকে ১০টি বানাতে DIN রেলে মডিউল ব্যবহার করুন। প্রায় ২০টির বেশি হলে নিজের সার্কিট বোর্ড (PCB) বানানোর কথা ভাবুন। KiCad বিনামূল্যের। আগে Espressif এর হার্ডওয়্যার গাইড পড়ুন: চালু হওয়ার সময় কোন পিন শান্ত থাকে না, তা সেখানে লেখা আছে।

## 5. The box and the panel

**IP rating** has two digits. The first is for dust, the second for water:

| Rating | Meaning | Use |
|---|---|---|
| IP20 | no water protection | inside a closed panel |
| IP54 | some dust, splashing water | factory hall |
| IP65 | dust tight, water jets | outside, washing area |
| IP67 | dust tight, 30 minutes under 1 m of water | may stand in water |

**Ten rules for a clean panel:**

1. 220 V on one side, low voltage on the other side.
2. Every wire has a number. The same number is in the drawing.
3. Different colors: for example brown, black, grey = phases, blue = neutral, green-yellow = earth only.
4. Main switch with a lock.
5. 20 to 30% free space for the future.
6. Cables come from below, with glands. Water runs down, not in.
7. Door and metal plate are connected to earth.
8. The drawing is **inside the door**.
9. A label outside: danger sign, voltage, your phone number.
10. Take photos before you close it. In two years you will be happy.

A **licensed electrician** builds and tests the 220 V and 400 V part. You work together. This is normal in every good company.

> **বাংলা অনুবাদ**
>
> **IP রেটিং** এর প্রথম সংখ্যা ধুলার জন্য, দ্বিতীয়টি পানির জন্য। IP20 শুধু বন্ধ প্যানেলের ভিতরে, IP54 কারখানার হলে, IP65 বাইরে ও ধোয়ার জায়গায়, IP67 পানিতে ডুবে যাওয়ার আশঙ্কা থাকলে।
>
> **পরিষ্কার প্যানেলের দশ নিয়ম:**  
> ১. এক পাশে ২২০ ভোল্ট, অন্য পাশে কম ভোল্ট।  
> ২. প্রতিটি তারে নম্বর, ড্রয়িং এও একই নম্বর।  
> ৩. আলাদা রঙ, সবুজ-হলুদ শুধু আর্থিং এর জন্য।  
> ৪. তালা দেওয়া যায় এমন মেইন সুইচ।  
> ৫. ভবিষ্যতের জন্য ২০ থেকে ৩০% খালি জায়গা।  
> ৬. তার নিচ থেকে গ্ল্যান্ড দিয়ে ঢুকবে।  
> ৭. দরজা ও ধাতব প্লেট আর্থিং এর সাথে যুক্ত।  
> ৮. ড্রয়িং **দরজার ভিতরে** থাকবে।  
> ৯. বাইরে লেবেল: বিপদ চিহ্ন, ভোল্টেজ, আপনার ফোন নম্বর।  
> ১০. বন্ধ করার আগে ছবি তুলুন।
>
> ২২০ ও ৪০০ ভোল্টের অংশ **লাইসেন্সধারী ইলেকট্রিশিয়ান** বানাবেন ও পরীক্ষা করবেন। আপনারা একসাথে কাজ করবেন, সব ভালো কোম্পানিতেই এমন হয়।

## Quiz

1. Which file do you change for a new customer?
2. Why does the control run in its own task?
3. The health report says `restart_reason: low voltage` every night at 8. What do you check?
4. You install a box next to a washing area. Which IP rating?
5. Where must the drawing of the panel be?

<details>
<summary>Answers (উত্তর)</summary>

1. `my_project.h`.
2. So it also works when the network is slow or off. (যাতে নেটওয়ার্ক ধীর বা বন্ধ থাকলেও নিয়ন্ত্রণ চলে।)
3. The power supply. Maybe a big load starts at 8 and the voltage drops. (পাওয়ার সাপ্লাই। হয়তো ৮টায় বড় কোনো লোড চালু হয় আর ভোল্টেজ কমে যায়।)
4. IP65 or better. (IP65 বা ভালো।)
5. Inside the door. (দরজার ভিতরে।)
</details>

**Next:** [Class 2: From 1 device to 100](class-2.md)
