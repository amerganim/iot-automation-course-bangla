# Week 1, Class 1: What is IoT? Boards, sensors and signals

[Back to Week 1](README.md) · Next: [Class 2](class-2.md)

**Today you will learn:**
- what IoT is, and what automation is
- which pins of the ESP32-S3 you can use
- how to do two jobs at the same time
- how to read digital, 0–10 V and 4–20 mA signals

## 1. What is IoT?

IoT means **Internet of Things**. A "thing" is a real object: a pump, a freezer, a sewing machine, a fish pond. We add a sensor, a small computer and a network. Now the thing can send information. Sometimes it can also take orders.

**Example.** A cold room keeps vaccines at 2 to 8 °C. A sensor checks the temperature every minute. The power goes off at night. After 5 minutes your phone gets a message. You save the vaccines.

A sensor alone is not IoT. IoT must give something **useful** to a person.

> **বাংলা অনুবাদ**
>
> IoT মানে **Internet of Things**। এখানে "Thing" হলো বাস্তব কোনো জিনিস: পাম্প, ফ্রিজার, সেলাই মেশিন, মাছের পুকুর। এর সাথে আমরা একটি সেন্সর, একটি ছোট কম্পিউটার এবং নেটওয়ার্ক যোগ করি। তখন জিনিসটি তথ্য পাঠাতে পারে, কখনো কখনো নির্দেশও নিতে পারে।
>
> **উদাহরণ।** একটি কোল্ড রুমে টিকা রাখা হয় ২ থেকে ৮ ডিগ্রি তাপমাত্রায়। সেন্সর প্রতি মিনিটে তাপমাত্রা দেখে। রাতে বিদ্যুৎ চলে গেল। ৫ মিনিট পর আপনার ফোনে মেসেজ এল। আপনি টিকাগুলো বাঁচাতে পারলেন।
>
> শুধু সেন্সর থাকলেই IoT হয় না। IoT থেকে মানুষের **কাজে লাগে** এমন কিছু পাওয়া চাই।

## 2. The parts of an IoT system

```mermaid
flowchart TD
    S[Sensor] --> E[Device: ESP32-S3]
    E --> N[Network: Wi-Fi, LoRa, 4G]
    N --> C[Server or cloud]
    C --> D[Dashboard and alerts]
    D -->|order| E
    E --> A[Actuator: pump, fan, light]
```

| Part | Question it answers | Example |
|---|---|---|
| Sensor | What happens now? | Soil moisture sensor |
| Device | What does the signal mean? | ESP32-S3 |
| Network | How does the data travel? | Wi-Fi, LoRa, 4G |
| Server | Where do we keep the data? | InfluxDB, ThingSpeak |
| Dashboard | What must a person know? | Grafana, a phone message |
| Actuator | What must change in the real world? | Water pump |

Every project in this course has these six parts. When something does not work, check them one by one, from the sensor to the dashboard.

> **বাংলা অনুবাদ**
>
> একটি IoT সিস্টেমের ছয়টি অংশ:
>
> - **সেন্সর:** এখন কী ঘটছে তা মাপে। যেমন মাটির আর্দ্রতা সেন্সর।
> - **ডিভাইস:** সিগন্যালের অর্থ বের করে। যেমন ESP32-S3।
> - **নেটওয়ার্ক:** ডেটা বহন করে। যেমন Wi-Fi, LoRa, 4G।
> - **সার্ভার:** ডেটা জমা রাখে।
> - **ড্যাশবোর্ড:** মানুষকে দরকারি তথ্য দেখায় বা সতর্ক করে।
> - **অ্যাকচুয়েটর:** বাস্তবে কাজ করে। যেমন পানির পাম্প।
>
> এই কোর্সের প্রতিটি প্রজেক্টে এই ছয়টি অংশ আছে। কিছু কাজ না করলে সেন্সর থেকে ড্যাশবোর্ড পর্যন্ত একটি একটি করে পরীক্ষা করুন।

## 3. Automation, IoT and Industrial IoT

- **Automation:** a machine works without a person. Example: the pump stops when the tank is full. No internet is needed.
- **IoT:** the machine also sends data and takes orders through a network.
- **Industrial IoT (IIoT):** IoT in a factory. It must be stronger, safer and more exact.

**A very important rule:** the safety and the control must work **without internet**. The internet is for seeing, planning and improving. If the internet stops, the pump must still stop when the tank is full.

> **বাংলা অনুবাদ**
>
> - **অটোমেশন:** মানুষ ছাড়াই মেশিন কাজ করে। যেমন ট্যাংক ভরলে পাম্প বন্ধ হয়ে যায়। এর জন্য ইন্টারনেট লাগে না।
> - **IoT:** মেশিনটি নেটওয়ার্ক দিয়ে ডেটা পাঠায় এবং নির্দেশও নেয়।
> - **ইন্ডাস্ট্রিয়াল IoT (IIoT):** কারখানার IoT। এটি আরও মজবুত, নিরাপদ ও নির্ভুল হতে হয়।
>
> **খুব গুরুত্বপূর্ণ নিয়ম:** নিরাপত্তা ও নিয়ন্ত্রণের কাজ **ইন্টারনেট ছাড়াও** চলতে হবে। ইন্টারনেট শুধু দেখা, পরিকল্পনা ও উন্নতির জন্য। ইন্টারনেট বন্ধ থাকলেও ট্যাংক ভরলে পাম্প বন্ধ হতেই হবে।

## 4. The ESP32-S3 and its pins

The ESP32-S3 is a small computer with Wi-Fi and Bluetooth. It is cheap and strong. It works with **3.3 V**.

In this course every pin has a fixed job. So you can join labs together later.

| GPIO | Job in this course | GPIO | Job in this course |
|---|---|---|---|
| 4 | analog 1 (0–10 V, soil) | 14 | RST for radio or RFID |
| 5 | analog 2 (4–20 mA) | 15 | LED |
| 6 | button, DHT22 or DS18B20 | 16 | RS-485 direction |
| 7 | counter, flow meter | 17, 18 | serial TX, RX |
| 8, 9 | I2C: SDA, SCL | 21 | LoRa DIO0 |
| 10 to 13 | SPI: CS, MOSI, SCK, MISO | 39 | buzzer |
| 41, 42 | relay 1, relay 2 | 47 | tank switch, reject button |

**Do not use these pins:** 0, 3, 45, 46 (used at start), 19, 20 (USB), 26 to 37 (memory), 43, 44 (USB serial).

**Never put a relay on GPIO 40.** At every start the chip itself makes this pin HIGH, before your program runs. A pump could start alone.

> **বাংলা অনুবাদ**
>
> ESP32-S3 একটি ছোট কম্পিউটার, যার ভিতরেই Wi-Fi ও Bluetooth আছে। দাম কম, কিন্তু শক্তিশালী। এটি **৩.৩ ভোল্টে** চলে।
>
> এই কোর্সে প্রতিটি পিনের কাজ নির্দিষ্ট করা আছে। তাই পরে কয়েকটি ল্যাব একসাথে জোড়া দিতে পারবেন। উপরের টেবিলটি খাতায় লিখে রাখুন।
>
> **যে পিনগুলো ব্যবহার করবেন না:** 0, 3, 45, 46 (চালু হওয়ার সময় লাগে), 19, 20 (USB), 26 থেকে 37 (মেমরি), 43, 44 (USB সিরিয়াল)।
>
> **GPIO 40 এ কখনো রিলে লাগাবেন না।** প্রতিবার চালু হওয়ার সময়, আপনার প্রোগ্রাম শুরু হওয়ার আগেই, চিপ নিজে এই পিনকে HIGH করে দেয়। তখন পাম্প একা একাই চালু হতে পারে।

## 5. Do two jobs at the same time

`delay(1000)` stops the whole program for 1 second. In that second the board cannot read a button or stop a pump. This is dangerous in automation.

A better way: look at the clock. `millis()` tells how many milliseconds have passed since the start.

```cpp
if (millis() - lastBlink >= 500) {   // did 500 ms pass?
  lastBlink = millis();
  // do the job here
}
```

Think about cooking. You do not stand in front of the rice for 20 minutes. You look at the clock and cut vegetables too.

> **বাংলা অনুবাদ**
>
> `delay(1000)` পুরো প্রোগ্রামকে ১ সেকেন্ড থামিয়ে রাখে। এই সময়ে বোর্ড বাটন পড়তে বা পাম্প বন্ধ করতে পারে না। অটোমেশনে এটি বিপজ্জনক।
>
> ভালো উপায় হলো ঘড়ি দেখা। `millis()` বলে দেয় শুরু থেকে কত মিলিসেকেন্ড পার হয়েছে। নির্দিষ্ট সময় পার হলে কাজটি করি, না হলে অন্য কাজ করি।
>
> রান্নার কথা ভাবুন। আপনি ২০ মিনিট ভাতের হাঁড়ির সামনে দাঁড়িয়ে থাকেন না। ঘড়ি দেখেন, আর এর মধ্যে সবজিও কাটেন।

### Lab 1.1: Blink without delay

Use the same LED wiring as Lab 0.1. Upload [w01_lab1_blink_without_delay.ino](code/w01_lab1_blink_without_delay/w01_lab1_blink_without_delay.ino).

**You should see:** the LED blinks every half second. At the same time the Serial Monitor prints `Running for 2 seconds`, `Running for 4 seconds` and so on.

**New signs in the program,** for example `!ledOn` or `? HIGH : LOW`? Look at [How to read a program](../reference/read-code.md).

> **বাংলা:** LED জ্বলা-নেভা করবে এবং একই সাথে Serial Monitor এ প্রতি ২ সেকেন্ডে সময় দেখাবে। অর্থাৎ বোর্ড একসাথে দুটি কাজ করছে। প্রোগ্রামে নতুন চিহ্ন (যেমন `!ledOn`) দেখলে [প্রোগ্রাম পড়ার পাতাটি](../reference/read-code.md) দেখুন।

## 6. Digital signals: only ON or OFF

A digital signal has two states: HIGH or LOW. Examples: a button, a door switch, a float switch in a tank, a machine running signal.

**Pull-up.** A wire that touches nothing gives random values. So we use `INPUT_PULLUP`. A small resistor inside the chip holds the pin at HIGH. When you press the button, the pin goes to GND and becomes LOW. So **pressed = LOW**.

**Debounce.** A button shakes for some milliseconds. One press can look like 5 presses. The program waits until the signal is stable for 30 ms.

**In a factory** the sensor signal is often 24 V. It will destroy the ESP32. We use an **optocoupler** between them. You will learn this in Week 7.

> **বাংলা অনুবাদ**
>
> ডিজিটাল সিগন্যালের দুটি অবস্থা: HIGH অথবা LOW। যেমন বাটন, দরজার সুইচ, ট্যাংকের ফ্লোট সুইচ, মেশিন চালু থাকার সিগন্যাল।
>
> **পুল-আপ।** খোলা তার এলোমেলো মান দেয়। তাই আমরা `INPUT_PULLUP` ব্যবহার করি। চিপের ভিতরের একটি রেজিস্টর পিনকে HIGH ধরে রাখে। বাটন চাপলে পিন GND এর সাথে যুক্ত হয়ে LOW হয়। অর্থাৎ **চাপলে LOW**।
>
> **ডিবাউন্স।** বাটন চাপলে কয়েক মিলিসেকেন্ড কাঁপে। তাই একবার চাপলেও ৫ বার মনে হতে পারে। প্রোগ্রাম ৩০ মিলিসেকেন্ড সিগন্যাল স্থির থাকার জন্য অপেক্ষা করে।
>
> **কারখানায়** সেন্সরের সিগন্যাল প্রায়ই ২৪ ভোল্ট হয়। সরাসরি দিলে ESP32 নষ্ট হয়ে যাবে। মাঝখানে **অপটোকাপলার** ব্যবহার করতে হয়। এটি Week 7 এ শিখবেন।

### Lab 1.2: Button counter

![Wiring for the button and LED](images/button-led.svg)

Upload [w01_lab2_digital_input.ino](code/w01_lab2_digital_input/w01_lab2_digital_input.ino). Press the button.

**You should see:** `Press number 1`, `Press number 2`. The LED changes with every press.

**The button is always ON, or never ON?** A button has four legs, and two and two are joined inside. Use two legs in **opposite corners**. This is always right.

**Try it:** change `DEBOUNCE_TIME` to 0. Press many times. Does it sometimes count too much?

> **বাংলা:** প্রতিবার চাপলে সংখ্যা ১ করে বাড়বে এবং LED এর অবস্থা বদলাবে। বোতামের চারটি পা, ভিতরে দুটি দুটি করে জোড়া। সবসময় চাপা দেখালে বা কখনো না দেখালে **কোনাকুনি** দুটি পা ব্যবহার করুন, এটি সবসময় ঠিক। এরপর `DEBOUNCE_TIME` এর মান 0 করে দেখুন, মাঝে মাঝে বেশি গণনা হয় কি না।

## 7. Analog signals: 0–10 V

An analog signal can have any value. Example: a pressure sensor for 0 to 100 bar gives 0 V at 0 bar, 5 V at 50 bar and 10 V at 100 bar.

The **ADC** in the ESP32-S3 changes voltage into a number. But it can read only up to about **3.1 V**. So we must make 10 V smaller. We use two resistors. This is a **voltage divider**.

![Voltage divider for a 0-10 V sensor](images/divider-0-10v.svg)

Pin voltage = sensor voltage × R2 ÷ (R1 + R2)

At 10 V: 10 × 10 ÷ (27 + 10) = **2.70 V**. This is safe.

> **বাংলা অনুবাদ**
>
> অ্যানালগ সিগন্যালের মান যেকোনো কিছু হতে পারে। যেমন ০ থেকে ১০০ বারের একটি প্রেশার সেন্সর ০ বারে ০ ভোল্ট, ৫০ বারে ৫ ভোল্ট এবং ১০০ বারে ১০ ভোল্ট দেয়।
>
> ESP32-S3 এর ভিতরের **ADC** ভোল্টেজকে সংখ্যায় রূপান্তর করে। কিন্তু এটি প্রায় **৩.১ ভোল্ট** পর্যন্তই পড়তে পারে। তাই ১০ ভোল্টকে ছোট করতে হয়। এর জন্য দুটি রেজিস্টর ব্যবহার করি। একে **ভোল্টেজ ডিভাইডার** বলে।
>
> পিনের ভোল্টেজ = সেন্সরের ভোল্টেজ × R2 ÷ (R1 + R2)। ১০ ভোল্টে পিনে আসে ১০ × ১০ ÷ ৩৭ = **২.৭০ ভোল্ট**। এটি নিরাপদ।

### Lab 1.3: Read a 0–10 V signal

No industrial sensor? Use a potentiometer. It gives 0 to 3.3 V directly to the pin.

![Potentiometer as a fake sensor](images/potentiometer.svg)

Upload [w01_lab3_analog_0_10v.ino](code/w01_lab3_analog_0_10v/w01_lab3_analog_0_10v.ino). Turn the potentiometer slowly.

**You should see:** `Pin: 1.351 V   Sensor: 5.00 V   Pressure: 50.0 bar`. The numbers change when you turn it.

At the end of the turn you see more than 100 bar. This is normal. The potentiometer gives 3.3 V, but a real sensor gives only 2.7 V after the divider.

The program reads 32 times and takes the average. This makes the value calm.

> **বাংলা:** আসল সেন্সর না থাকলে পটেনশিওমিটার ব্যবহার করুন। ধীরে ঘোরালে ভোল্টেজ ও প্রেশারের মান বদলাবে। শেষ মাথায় ১০০ বারের বেশি দেখাবে, এটি স্বাভাবিক। কারণ পটেনশিওমিটার ৩.৩ ভোল্ট দেয়, আর আসল সেন্সর ডিভাইডারের পরে দেয় ২.৭ ভোল্ট। প্রোগ্রামটি ৩২ বার পড়ে গড় নেয়, তাই মান কম লাফায়।

## 8. Analog signals: 4–20 mA

Most professional sensors use current, not voltage. **4 mA means the lowest value. 20 mA means the highest value.**

Why is this better?

1. **Long cable is no problem.** A long wire makes voltage smaller. But current is the same everywhere in the wire.
2. **It finds a broken wire.** A good sensor never gives less than 4 mA. If you read 0 mA, the wire is broken. With 0–10 V you cannot see the difference between "0 bar" and "broken wire".

The ESP32 cannot read current. So we send the current through a **120 Ω** resistor. Ohm's law: V = I × R.

- 4 mA × 120 Ω = 0.48 V
- 20 mA × 120 Ω = 2.40 V

![Wiring for a 4-20 mA sensor](images/current-4-20ma.svg)

**The formula for the value:**

value = lowest + (mA − 4) ÷ 16 × (highest − lowest)

Example: sensor range 0 to 100 °C, you read 8 mA. (8 − 4) ÷ 16 × 100 = **25 °C**.

> **বাংলা অনুবাদ**
>
> বেশিরভাগ পেশাদার সেন্সর ভোল্টেজ নয়, কারেন্ট ব্যবহার করে। **৪ mA মানে সর্বনিম্ন মান, ২০ mA মানে সর্বোচ্চ মান।**
>
> এটি কেন ভালো?
>
> ১. **লম্বা তারে সমস্যা হয় না।** লম্বা তারে ভোল্টেজ কমে যায়, কিন্তু কারেন্ট তারের সব জায়গায় একই থাকে।  
> ২. **তার কাটা গেলে বোঝা যায়।** ভালো সেন্সর কখনো ৪ mA এর কম দেয় না। ০ mA পেলে বুঝবেন তার কাটা। ০–১০ ভোল্টে "০ বার" আর "তার কাটা" এর পার্থক্য বোঝা যায় না।
>
> ESP32 কারেন্ট পড়তে পারে না। তাই কারেন্টটি **১২০ ওহম** রেজিস্টরের মধ্য দিয়ে পাঠাই। ৪ mA তে ০.৪৮ ভোল্ট, আর ২০ mA তে ২.৪০ ভোল্ট পাওয়া যায়।
>
> **সূত্র:** মান = সর্বনিম্ন + (mA − ৪) ÷ ১৬ × (সর্বোচ্চ − সর্বনিম্ন)। উদাহরণ: ০ থেকে ১০০ ডিগ্রির সেন্সরে ৮ mA পেলে তাপমাত্রা = (৮ − ৪) ÷ ১৬ × ১০০ = **২৫ ডিগ্রি**।

### Lab 1.4: Read a 4–20 mA signal

Practice with the potentiometer, but use **GPIO 5** for the middle leg. Upload [w01_lab4_current_4_20ma.ino](code/w01_lab4_current_4_20ma/w01_lab4_current_4_20ma.ino).

**You should see:**

```text
Current: 12.00 mA   Temperature: 50.0 C
Current: 1.20 mA   FAULT: wire is broken or sensor has no power
```

Turn the potentiometer to the lowest side. You see the first FAULT message. Turn it to the highest side. You see `FAULT: short circuit or bad sensor`. This is a professional habit: **the program must know when the sensor is broken.**

> **বাংলা:** পটেনশিওমিটারের মাঝের পা এবার **GPIO 5** এ লাগান। একদম কমিয়ে দিলে "তার কাটা" এর FAULT আসবে, আর একদম বাড়িয়ে দিলে "শর্ট সার্কিট" এর FAULT আসবে। এটি পেশাদার অভ্যাস: **সেন্সর নষ্ট হলে প্রোগ্রামকে তা বুঝতে হবে।**

## 9. Which signal for which job?

| Signal | Good for | Cable length | Example |
|---|---|---|---|
| Digital ON/OFF | simple states | medium | float switch, proximity sensor |
| 0–10 V | short distance, inside a panel | short | position, speed order for a motor drive |
| 4–20 mA | long distance, noisy factory | long, hundreds of meters | pressure, level, flow |
| Pulse | counting | medium | flow meter, energy meter, encoder |
| RS-485 (Modbus) | many sensors on one cable | up to about 1200 m | energy meter, pH sensor |
| Ethernet | much data, fast machines | 100 m per cable | PLC, camera |

> **বাংলা অনুবাদ**
>
> - **ডিজিটাল ON/OFF:** সহজ অবস্থা বোঝাতে। যেমন ফ্লোট সুইচ।
> - **০–১০ ভোল্ট:** কম দূরত্বে, প্যানেলের ভিতরে।
> - **৪–২০ mA:** লম্বা তার ও বেশি নয়েজের কারখানায়। যেমন প্রেশার, লেভেল, ফ্লো।
> - **পালস:** গণনার জন্য। যেমন ফ্লো মিটার, এনার্জি মিটার।
> - **RS-485 (Modbus):** এক তারে অনেক সেন্সর, প্রায় ১২০০ মিটার পর্যন্ত।
> - **ইথারনেট:** বেশি ডেটা ও দ্রুত মেশিনের জন্য। এক ক্যাবলে ১০০ মিটার পর্যন্ত।

## Quiz

1. Name the six parts of an IoT system.
2. Why is `delay()` bad in automation?
3. You use `INPUT_PULLUP`. The button is pressed. What do you read?
4. A 0–10 V sensor gives 6 V. R1 = 27k, R2 = 10k. What is the voltage at the pin?
5. You read 0.5 mA from a 4–20 mA sensor. What does it mean?

<details>
<summary>Answers (উত্তর)</summary>

1. Sensor, device, network, server, dashboard, actuator. (সেন্সর, ডিভাইস, নেটওয়ার্ক, সার্ভার, ড্যাশবোর্ড, অ্যাকচুয়েটর।)
2. The board can do nothing else in that time. (এই সময়ে বোর্ড অন্য কোনো কাজ করতে পারে না।)
3. LOW.
4. 6 × 10 ÷ 37 = 1.62 V. (১.৬২ ভোল্ট।)
5. The wire is broken or the sensor has no power. (তার কাটা, অথবা সেন্সরে পাওয়ার নেই।)
</details>

**Next:** [Class 2: Digital sensors, HTTP, MQTT and actuators](class-2.md)
