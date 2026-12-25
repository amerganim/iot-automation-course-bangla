# Week 2, Class 2: LoRa, batteries, RS-485 and Modbus

[Back to Week 2](README.md) · Before: [Class 1](class-1.md)

**Today you will learn:**
- how LoRa sends small data very far
- how to calculate battery life
- how RS-485 and Modbus connect industrial machines
- how to choose a network for a real project

## 1. LoRa: small data, long distance

LoRa means **Long Range**. It sends slowly, so the receiver can hear a very weak signal. A small message can go some kilometers in open land.

**Spreading Factor (SF)** changes speed and distance:

| Setting | Time for one small message (9 letters) | Distance |
|---|---|---|
| SF7 | about 0.04 second | short |
| SF9 | about 0.14 second | medium |
| SF12 | about 1 second | longest |

SF12 goes far, but the radio talks about 24 times longer than SF7. The battery empties faster, and other devices must wait. So use the smallest SF that works.

**LoRa and LoRaWAN are different.** LoRa is only the radio. LoRaWAN is a full network system with gateways, security and rules for thousands of devices. In this lab we use simple LoRa. For a big professional project, use LoRaWAN.

**Two important rules:**
1. Connect the **antenna** before you give power. Without it, the radio can be damaged.
2. Radio bands are controlled by law. In Bangladesh, ask **BTRC** which band and power you may use before you install LoRa for a customer.

> **বাংলা অনুবাদ**
>
> LoRa মানে **Long Range** বা লম্বা দূরত্ব। এটি ধীরে পাঠায়, তাই রিসিভার খুব দুর্বল সিগন্যালও শুনতে পায়। খোলা মাঠে ছোট একটি মেসেজ কয়েক কিলোমিটার যেতে পারে।
>
> **স্প্রেডিং ফ্যাক্টর (SF)** গতি ও দূরত্ব ঠিক করে। SF7 দ্রুত কিন্তু কম দূরে যায়। SF12 সবচেয়ে দূরে যায়, কিন্তু SF7 এর চেয়ে প্রায় ২৪ গুণ বেশি সময় ধরে কথা বলে। এতে ব্যাটারি দ্রুত শেষ হয় এবং অন্য ডিভাইসকে অপেক্ষা করতে হয়। তাই যে সবচেয়ে ছোট SF এ কাজ হয়, সেটিই ব্যবহার করুন।
>
> **LoRa আর LoRaWAN এক নয়।** LoRa শুধু রেডিও। LoRaWAN হলো গেটওয়ে, নিরাপত্তা ও হাজার ডিভাইসের নিয়মসহ সম্পূর্ণ নেটওয়ার্ক। এই ল্যাবে সাধারণ LoRa ব্যবহার করছি। বড় পেশাদার প্রজেক্টে LoRaWAN ব্যবহার করুন।
>
> **দুটি গুরুত্বপূর্ণ নিয়ম:**  
> ১. পাওয়ার দেওয়ার আগে **অ্যান্টেনা** লাগান, না হলে রেডিও নষ্ট হতে পারে।  
> ২. রেডিও ব্যান্ড আইন দিয়ে নিয়ন্ত্রিত। গ্রাহকের কাছে LoRa বসানোর আগে কোন ব্যান্ড ও কত পাওয়ার ব্যবহার করা যাবে তা **BTRC** থেকে জেনে নিন।

### Lab 2.4: LoRa sender and receiver

![Wiring for LoRa](images/lora.svg)

1. Install the library `LoRa` by Sandeep Mistry.
2. Upload [the sender](code/w02_lab4_lora_sender/w02_lab4_lora_sender.ino) to board 1 and [the receiver](code/w02_lab4_lora_receiver/w02_lab4_lora_receiver.ino) to board 2.

**You should see on the receiver:** `Node 1  message 5  soil 45.3 %  RSSI -61 dBm  SNR 9.5 dB`

3. Change the Spreading Factor to 12 in **both** programs. Look at the time in the sender. It becomes much longer.

> **বাংলা:** দুটি বোর্ডে একই সংযোগ দিন। একটিতে sender, অন্যটিতে receiver আপলোড করুন। এরপর **দুটি** প্রোগ্রামেই Spreading Factor 12 করে দেখুন, পাঠাতে কত বেশি সময় লাগে।

## 2. Deep sleep and battery life

An ESP32-S3 with Wi-Fi uses about 100 mA. A 2600 mAh battery is empty in one day. But a soil sensor works only 5 seconds every 15 minutes. The rest of the time it can sleep.

**How to calculate:**

average current = (awake time × awake current + sleep time × sleep current) ÷ total time

**Example.** Awake 5 s at 100 mA. Sleep 895 s at 0.1 mA. Total 900 s.

(5 × 100 + 895 × 0.1) ÷ 900 = **0.65 mA**

Usable battery: 2600 mAh × 80% = 2080 mAh. 2080 ÷ 0.65 = 3,200 hours = about **4 months**.

Without sleep: 2080 ÷ 100 = 21 hours.

**Be careful:** cheap boards have an LED and a USB chip. They use some mA also in sleep. For a real battery product, choose a board made for low power, and measure it.

> **বাংলা অনুবাদ**
>
> Wi-Fi চালু থাকলে ESP32-S3 প্রায় ১০০ mA নেয়। ২৬০০ mAh ব্যাটারি একদিনেই শেষ। কিন্তু মাটির সেন্সরের কাজ ১৫ মিনিটে মাত্র ৫ সেকেন্ড। বাকি সময় সে ঘুমাতে পারে।
>
> **হিসাব:** গড় কারেন্ট = (জাগার সময় × জাগার কারেন্ট + ঘুমের সময় × ঘুমের কারেন্ট) ÷ মোট সময়।
>
> **উদাহরণ:** ৫ সেকেন্ড ১০০ mA, ৮৯৫ সেকেন্ড ০.১ mA। গড় = **০.৬৫ mA**। ব্যবহারযোগ্য ব্যাটারি ২৬০০ × ৮০% = ২০৮০ mAh। তাই চলবে ৩,২০০ ঘণ্টা বা প্রায় **৪ মাস**। ঘুম না দিলে চলত মাত্র ২১ ঘণ্টা।
>
> **সাবধান:** সস্তা বোর্ডে LED ও USB চিপ থাকে, যা ঘুমের সময়ও কয়েক mA খায়। আসল ব্যাটারিচালিত পণ্যের জন্য কম বিদ্যুতের বোর্ড বেছে নিন এবং নিজে মেপে দেখুন।

### Lab 2.5: Sleep and wake up

Upload [w02_lab5_deep_sleep.ino](code/w02_lab5_deep_sleep/w02_lab5_deep_sleep.ino).

**You should see:** `Wake number 1`, then 30 seconds of silence, then `Wake number 2`.

After deep sleep the program starts from `setup()` again. Normal variables are lost. Only `RTC_DATA_ATTR` variables stay.

> **বাংলা:** ৩০ সেকেন্ড পর পর বোর্ড জাগবে এবং সংখ্যা বাড়বে। ডিপ স্লিপের পর প্রোগ্রাম আবার `setup()` থেকে শুরু হয়। সাধারণ চলকের মান মুছে যায়, শুধু `RTC_DATA_ATTR` দেওয়া চলকের মান থাকে।

## 3. RS-485: the strong cable of industry

Factories have big motors. Motors make electrical noise. A normal signal wire picks up this noise and gives wrong data.

RS-485 uses **two wires, A and B**. The signal on B is the opposite of A. The receiver looks only at the **difference**. Noise comes to both wires together, so the difference stays the same. The noise disappears.

![RS-485 bus](images/rs485-bus.svg)

**Rules for a good RS-485 cable:**

1. Use a **twisted pair** cable for A and B.
2. Connect devices in **one line**, one after another. Not like a star.
3. Put a **120 Ω** resistor at both ends of a long cable.
4. The cable can be up to about 1200 m at low speed.
5. A normal bus can have 32 devices.
6. Keep it away from motor power cables.

**No answer from the device?** Change A and B. Some companies use the names in the opposite way. This does not damage anything.

> **বাংলা অনুবাদ**
>
> কারখানায় বড় বড় মোটর থাকে। মোটর থেকে বৈদ্যুতিক নয়েজ তৈরি হয়। সাধারণ তারে এই নয়েজ ঢুকে ভুল ডেটা দেয়।
>
> RS-485 এ **দুটি তার: A ও B**। B এর সিগন্যাল A এর উল্টো। রিসিভার শুধু দুটির **পার্থক্য** দেখে। নয়েজ দুই তারে একসাথে আসে, তাই পার্থক্য একই থাকে এবং নয়েজ বাতিল হয়ে যায়।
>
> **ভালো RS-485 তারের নিয়ম:**  
> ১. A ও B এর জন্য **পাকানো জোড়া (twisted pair)** তার ব্যবহার করুন।  
> ২. ডিভাইসগুলো **এক লাইনে** একটির পর একটি যুক্ত করুন, তারার মতো নয়।  
> ৩. লম্বা তারের দুই মাথায় **১২০ ওহম** রেজিস্টর দিন।  
> ৪. কম গতিতে তার প্রায় ১২০০ মিটার পর্যন্ত হতে পারে।  
> ৫. সাধারণত এক লাইনে ৩২টি ডিভাইস থাকতে পারে।  
> ৬. মোটরের পাওয়ার ক্যাবল থেকে দূরে রাখুন।
>
> **উত্তর না এলে** A ও B অদলবদল করে দেখুন। কিছু কোম্পানি নাম দুটি উল্টোভাবে লেখে। এতে কিছু নষ্ট হয় না।

## 4. Modbus RTU: ask and answer

RS-485 is only the cable. **Modbus** is the language on the cable. It is old, simple and free. Most energy meters, motor drives, PLCs and industrial sensors understand it.

- One **master** asks (ESP32 or PLC).
- Many **slaves** answer (sensors). Every slave has its own number: the **slave ID**, 1 to 247.
- A slave never talks first.
- Every value is in a numbered box: a **register**. One register keeps a number from 0 to 65,535.

| Function code | Job |
|---|---|
| 03 | read holding registers (most used) |
| 04 | read input registers |
| 06 | write one register |
| 16 | write many registers |
| 01, 05 | read or write ON/OFF (coil) |

**A real conversation.** The master asks slave 1 for 2 registers from address 0:

```text
Question: 01 03 00 00 00 02 C4 0B
Answer:   01 03 04 02 8A 00 FE 5B E1
```

Read the answer: `01` slave 1, `03` function, `04` four bytes come, `02 8A` = 650, `00 FE` = 254, and `5B E1` is the **CRC**, a check number. If one bit is wrong, the CRC does not match, and the message is thrown away.

650 and 254 look strange. The manual tells the **scale**: pH × 100 and temperature × 10. So pH = **6.50** and temperature = **25.4 °C**.

> **বাংলা অনুবাদ**
>
> RS-485 শুধু তার। সেই তারে যে ভাষায় কথা হয় তা হলো **Modbus**। এটি পুরনো, সহজ ও বিনামূল্যের। বেশিরভাগ এনার্জি মিটার, মোটর ড্রাইভ, PLC ও শিল্পকারখানার সেন্সর এটি বোঝে।
>
> - একজন **মাস্টার** প্রশ্ন করে (ESP32 বা PLC)।
> - অনেক **স্লেভ** উত্তর দেয় (সেন্সর)। প্রতিটির আলাদা নম্বর থাকে: **স্লেভ আইডি**, ১ থেকে ২৪৭।
> - স্লেভ কখনো নিজে থেকে কথা বলে না।
> - প্রতিটি মান একটি নম্বর দেওয়া বাক্সে থাকে, একে **রেজিস্টার** বলে। এক রেজিস্টারে ০ থেকে ৬৫,৫৩৫ পর্যন্ত সংখ্যা রাখা যায়।
>
> **ফাংশন কোড:** 03 মানে হোল্ডিং রেজিস্টার পড়া (সবচেয়ে বেশি ব্যবহৃত), 04 মানে ইনপুট রেজিস্টার পড়া, 06 মানে একটি রেজিস্টারে লেখা, 16 মানে অনেকগুলোতে লেখা, আর 01 ও 05 মানে ON/OFF পড়া বা লেখা।
>
> **আসল কথোপকথন:** উত্তরে `02 8A` মানে ৬৫০ এবং `00 FE` মানে ২৫৪। শেষের `5B E1` হলো **CRC**, অর্থাৎ যাচাই করার সংখ্যা। একটি বিটও ভুল হলে CRC মেলে না, আর মেসেজটি বাতিল হয়।
>
> ম্যানুয়ালে **স্কেল** লেখা থাকে: pH × ১০০ এবং তাপমাত্রা × ১০। তাই pH = **৬.৫০** এবং তাপমাত্রা = **২৫.৪ ডিগ্রি**।

### Lab 2.6: Read a Modbus sensor

Install the library `ModbusMaster` by Doc Walker. Open [w02_lab6_modbus_master.ino](code/w02_lab6_modbus_master/w02_lab6_modbus_master.ino).

**Way B: no sensor, your PC is the sensor (start here)**

1. In the program change `#define USB_PRACTICE 0` to `1`.
2. Choose **Tools > USB CDC On Boot > Enabled**.
3. Connect **both** USB ports of the board to the PC. You see two COM ports. Pull out one cable to learn which is which.
4. Upload the program. Then close the Serial Monitor.
5. In a terminal, go to the course folder. Install the package and start the fake sensor on the **COM/UART** port. Change `COM5` to your number:

```powershell
python -m pip install pyserial
```

```powershell
python tools/modbus_slave_sim.py --port COM5
```

6. In Arduino IDE, choose the **other** port (USB). Open the Serial Monitor.

**You should see:** `pH: 6.50   Temperature: 25.4 C   (raw: 650, 254)`

7. Type `0 520` in the terminal. The board shows `pH: 5.20`. The terminal shows the real Modbus bytes. Find `01 03 00 00 00 02 c4 0b`.

**Way A: a real sensor**

![Wiring for RS-485](images/rs485.svg)

Keep `USB_PRACTICE 0`. Use a module for **3.3 V**. A 5 V MAX485 module sends 5 V into the ESP32 pin and can damage it. Some modules change direction automatically. They have only TX and RX, and you do not need GPIO 16.

| Error on the screen | What to do |
|---|---|
| `0xE2 no answer` | Check power, A and B, slave ID and baud rate |
| `0xE3 broken message` | Baud rate or parity is wrong, or there is much noise |
| `0x02 wrong register address` | Read the manual again. Try the address minus 1 |

> **বাংলা অনুবাদ**
>
> **উপায় B: সেন্সর ছাড়া (এটি দিয়ে শুরু করুন)।** `USB_PRACTICE` এর মান 1 করুন। **USB CDC On Boot** চালু (Enabled) করুন। বোর্ডের **দুটি** USB পোর্টই পিসিতে লাগান। আপলোড করে Serial Monitor বন্ধ করুন। এরপর টার্মিনালে নকল সেন্সরটি **COM/UART** পোর্টে চালু করুন, আর Arduino IDE তে **অন্য** পোর্টের Serial Monitor খুলুন।
>
> **ফলাফল:** `pH: 6.50   Temperature: 25.4 C` দেখাবে। টার্মিনালে `0 520` লিখলে pH হবে ৫.২০।
>
> **উপায় A: আসল সেন্সর।** `USB_PRACTICE 0` রাখুন এবং **৩.৩ ভোল্টের** RS-485 মডিউল ব্যবহার করুন। ৫ ভোল্টের MAX485 মডিউল ESP32 এর পিনে ৫ ভোল্ট পাঠায়, এতে পিন নষ্ট হতে পারে।
>
> **সমস্যা হলে:** `0xE2` মানে উত্তর নেই, তাই পাওয়ার, A/B, স্লেভ আইডি ও বড রেট দেখুন। `0xE3` মানে মেসেজ ভাঙা, তাই বড রেট বা নয়েজ দেখুন। `0x02` মানে রেজিস্টারের ঠিকানা ভুল, ম্যানুয়াল আবার দেখুন এবং ঠিকানা থেকে ১ কমিয়ে চেষ্টা করুন।

## 5. How to read a sensor manual

Every Modbus device has a **register map** in its manual. Find these 7 things and write them on paper:

1. Slave ID (often 1)
2. Baud rate (often 9600)
3. Parity and stop bits (often 8N1)
4. Function code (03 or 04)
5. Register address. Some manuals write `40001`. This is address **0** in your program.
6. Type: 16 bit, 32 bit or float. A 32 bit value uses **two** registers.
7. Scale and unit (×10, ×100, volts, amps)

If you can do this, you can read thousands of industrial devices. Customers pay for this skill.

> **বাংলা অনুবাদ**
>
> প্রতিটি Modbus ডিভাইসের ম্যানুয়ালে একটি **রেজিস্টার ম্যাপ** থাকে। এই ৭টি তথ্য খুঁজে কাগজে লিখুন:
>
> ১. স্লেভ আইডি (প্রায়ই ১)  
> ২. বড রেট (প্রায়ই ৯৬০০)  
> ৩. প্যারিটি ও স্টপ বিট (প্রায়ই 8N1)  
> ৪. ফাংশন কোড (03 বা 04)  
> ৫. রেজিস্টারের ঠিকানা। কিছু ম্যানুয়ালে `40001` লেখা থাকে, প্রোগ্রামে সেটি ঠিকানা **০**।  
> ৬. ধরন: ১৬ বিট, ৩২ বিট, নাকি float। ৩২ বিটের মান **দুটি** রেজিস্টারে থাকে।  
> ৭. স্কেল ও একক (×১০, ×১০০, ভোল্ট, অ্যাম্পিয়ার)
>
> এটি পারলে আপনি হাজার হাজার শিল্পকারখানার ডিভাইস পড়তে পারবেন। এই দক্ষতার জন্য গ্রাহক টাকা দেয়।

## 6. Choose a network for a real project

Ask these questions: How far? How much data? How often? Is there electricity? Who pays the monthly cost?

| Project | Good choice | Why |
|---|---|---|
| 20 machines in one factory hall | RS-485 to a gateway, then Ethernet or Wi-Fi | noise, power is everywhere, cable is safe |
| Soil sensors in 4 far fields | LoRa and battery, one gateway in the house | far, small data, no electricity |
| Truck with frozen fish | 4G with GPS, save data when there is no signal | it moves |
| Greenhouse near the house | Wi-Fi or ESP-NOW | short distance, cheap |

**Rule:** if you can use a cable, use a cable. Radio is for places where a cable is too expensive or not possible.

> **বাংলা অনুবাদ**
>
> প্রশ্ন করুন: কত দূরে? কত ডেটা? কতক্ষণ পর পর? বিদ্যুৎ আছে? মাসিক খরচ কে দেবে?
>
> - **এক হলে ২০টি মেশিন:** RS-485 দিয়ে গেটওয়ে, তারপর ইথারনেট বা Wi-Fi। কারণ নয়েজ বেশি, আর তার নিরাপদ।
> - **দূরের ৪টি জমিতে মাটির সেন্সর:** ব্যাটারি ও LoRa, বাড়িতে একটি গেটওয়ে। কারণ দূরত্ব বেশি, ডেটা কম, বিদ্যুৎ নেই।
> - **হিমায়িত মাছের ট্রাক:** GPS সহ 4G, আর সিগন্যাল না থাকলে ডেটা জমা রাখা। কারণ এটি চলমান।
> - **বাড়ির কাছের গ্রিনহাউস:** Wi-Fi বা ESP-NOW। কারণ দূরত্ব কম ও খরচ কম।
>
> **নিয়ম:** তার ব্যবহার করা গেলে তারই ব্যবহার করুন। যেখানে তার টানা খুব দামি বা অসম্ভব, সেখানে রেডিও ব্যবহার করুন।

## Quiz

1. What happens when you use SF12 and not SF7?
2. A device is awake 1% of the time with 100 mA. In sleep it uses almost nothing. What is the average current?
3. Why does RS-485 use two wires, A and B?
4. The manual says register `40003`. Which address do you write in the program?
5. A register shows 2305. The scale is ×10 and the unit is volt. What is the voltage?

<details>
<summary>Answers (উত্তর)</summary>

1. It goes farther, but it is much slower and uses more battery. (বেশি দূরে যায়, কিন্তু অনেক ধীর ও বেশি ব্যাটারি লাগে।)
2. About 1 mA. (প্রায় ১ mA।)
3. The receiver looks at the difference, so noise disappears. (রিসিভার পার্থক্য দেখে, তাই নয়েজ বাতিল হয়।)
4. Address 2. (ঠিকানা ২।)
5. 230.5 V. (২৩০.৫ ভোল্ট।)
</details>

**Next:** [Week 3: Cloud and dashboards](../week-03-cloud-and-dashboards/README.md)
