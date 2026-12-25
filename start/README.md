# Before you start: safety, software and equipment

[Course home](../README.md)

## Safety

1. Work only with **24 V DC or less**. A licensed electrician does all 220 V work.
2. Turn off the power before you change a wire.
3. Never connect 5 V, 12 V or 24 V to an ESP32 pin. A pin can take only 3.3 V.
4. A battery can start a fire. Always use a fuse. Never join plus and minus.
5. In a factory, never touch a machine alone. Ask the responsible engineer first.
6. Give your board power from only **one** place: the USB cable **or** the pin `5V`, never both together. The board or the PC can break. (Both USB ports of the board at the same PC are OK.)

> **বাংলা অনুবাদ**
>
> ১. শুধু **২৪ ভোল্ট DC বা তার কম** ভোল্টেজে কাজ করুন। ২২০ ভোল্টের সব কাজ করবেন লাইসেন্সধারী ইলেকট্রিশিয়ান।  
> ২. তার বদলানোর আগে পাওয়ার বন্ধ করুন।  
> ৩. ESP32 এর পিনে কখনো ৫, ১২ বা ২৪ ভোল্ট দেবেন না। পিন শুধু ৩.৩ ভোল্ট নিতে পারে।  
> ৪. ব্যাটারি থেকে আগুন লাগতে পারে। সবসময় ফিউজ ব্যবহার করুন। প্লাস ও মাইনাস কখনো একসাথে লাগাবেন না।  
> ৫. কারখানায় একা কোনো মেশিনে হাত দেবেন না। আগে দায়িত্বপ্রাপ্ত ইঞ্জিনিয়ারের অনুমতি নিন।  
> ৬. বোর্ডে পাওয়ার দিন শুধু **এক জায়গা** থেকে: USB ক্যাবল **অথবা** `5V` পিন, কখনো দুটি একসাথে নয়। বোর্ড বা পিসি নষ্ট হতে পারে। (বোর্ডের দুটি USB পোর্ট একসাথে একই পিসিতে লাগানো যায়।)

## Software

1. Install **Arduino IDE 2** from [arduino.cc](https://www.arduino.cc/en/software).
2. Open **File > Preferences**. In "Additional boards manager URLs" write:
   `https://espressif.github.io/arduino-esp32/package_esp32_index.json`
3. Open **Tools > Board > Boards Manager**. Search `esp32`. Install **esp32 by Espressif Systems** (3.3.13 or newer).
4. No port in the list? Install the driver for the USB chip on your board (often CH343 or CP210x).

> **বাংলা অনুবাদ**
>
> ১. Arduino IDE 2 ইনস্টল করুন।  
> ২. **File > Preferences** এ গিয়ে উপরের লিংকটি বসান।  
> ৩. **Boards Manager** এ `esp32` লিখে খুঁজে **esp32 by Espressif Systems** ইনস্টল করুন।  
> ৪. পোর্ট না দেখালে বোর্ডের USB চিপের ড্রাইভার (সাধারণত CH343 বা CP210x) ইনস্টল করুন।

**You need only this for the first week.** Install the other programs when their week comes:

| Program | What you do with it | From week | Cost |
|---|---|---|---|
| [Arduino IDE 2](https://www.arduino.cc/en/software) | write programs and send them to the board | 0 | free |
| [Wokwi](https://wokwi.com) | try a circuit in the browser, without parts | 0 | free |
| [MQTTX](https://mqttx.app) (PC) or an MQTT app (phone) | see and send MQTT messages | 1 | free |
| [Python](https://www.python.org/downloads/) | run the tools of this course, make reports | 2 | free |
| [Docker Desktop](https://www.docker.com/products/docker-desktop/) | run your own server | 3 | free for learning and small companies |
| [Edge Impulse](https://edgeimpulse.com) | bigger AI models | 5 | free plan |
| [CODESYS](https://www.codesys.com) or [OpenPLC](https://autonomylogic.com) | practice PLC programs without a PLC | 7 | free |
| [Git](https://git-scm.com) and a GitHub account | keep and show your work | 13, better earlier | free |
| [KiCad](https://www.kicad.org) | draw circuits and circuit boards | after the course | free |

**Your PC:** Windows, Mac or Linux with 8 GB memory. For the server of Week 3 better 16 GB.

> **বাংলা অনুবাদ**
>
> **প্রথম সপ্তাহে শুধু Arduino IDE লাগবে।** বাকিগুলো তাদের সপ্তাহ এলে ইনস্টল করুন:
> - **Wokwi:** যন্ত্রাংশ ছাড়াই ব্রাউজারে সার্কিট পরীক্ষা।
> - **MQTTX বা ফোনের MQTT অ্যাপ (Week 1):** মেসেজ দেখা ও পাঠানো।
> - **Python (Week 2):** কোর্সের টুল চালানো ও রিপোর্ট বানানো।
> - **Docker Desktop (Week 3):** নিজের সার্ভার চালানো।
> - **Edge Impulse (Week 5):** বড় AI মডেল।
> - **CODESYS বা OpenPLC (Week 7):** PLC ছাড়াই PLC প্রোগ্রাম অনুশীলন।
> - **Git ও GitHub:** নিজের কাজ রাখা ও দেখানো।
> - **KiCad:** সার্কিট ও সার্কিট বোর্ড আঁকা।
>
> সবগুলোরই শেখার জন্য বিনামূল্যের ভার্সন আছে। পিসিতে ৮ GB মেমরি দরকার, সার্ভারের জন্য ১৬ GB হলে ভালো।

## Equipment

Buy only the set for the next weeks. Do not buy everything on the first day. Prices are from shop pages in Bangladesh in December 2026. They change often, so compare two or three shops.

> **বাংলা:** শুধু সামনের সপ্তাহগুলোর সেট কিনুন, একদিনে সব নয়। দামগুলো ডিসেম্বর ২০২৬ এর দোকানের পাতা থেকে নেওয়া। দাম প্রায়ই বদলায়, তাই দুই-তিনটি দোকান মিলিয়ে দেখুন।

### Set 1: Weeks 0 and 1 (you need this)

| Part | Pieces | About (BDT) |
|---|---|---|
| ESP32-S3 board with two USB ports and 8 MB flash or more (for example N16R8) | 1 | 940 to 1,760 |
| USB **data** cable for this board | 1 | 160 |
| Breadboard with 830 points | 1 | 140 |
| Jumper wires, male-male **and** male-female | 20 of each | 140 to 185 |
| LEDs, push buttons, resistors (220 Ω, 10 kΩ, 27 kΩ, 120 Ω 1%) | 3 to 5 of each | about 100 to 150 |
| Potentiometer 10 kΩ | 1 | 20 to 45 |
| DHT22 temperature and humidity sensor | 1 | 160 to 330 |
| Digital multimeter | 1 | 640 to 1,080 |
| **Sum** | | **about 2,300 to 3,850** |
| Very helpful: a second breadboard, because the ESP32 board is wide ([picture](../week-00-basics/class-1.md#7-the-breadboard)) | 1 | 140 |

**With Set 1 alone you can do 37 of the 45 labs.** In some of them an LED takes the place of a relay or pump, and the potentiometer takes the place of a sensor. Only eight labs need more parts: 2.3, 2.4, 5.2, 5.3, 8.1, 8.4, 9.1 and 9.3.

> **বাংলা:** **সেট ১ (অবশ্যই লাগবে):** দুই USB পোর্টের ESP32-S3 বোর্ড, USB **ডেটা** ক্যাবল, ৮৩০ পয়েন্টের ব্রেডবোর্ড, জাম্পার তার (male-male ও male-female), LED, বোতাম, রেজিস্টর, ১০ কিলোওহম পটেনশিওমিটার, DHT22, ডিজিটাল মাল্টিমিটার। মোট প্রায় ২,৩০০ থেকে ৩,৮৫০ টাকা। দ্বিতীয় একটি ব্রেডবোর্ড থাকলে খুব সুবিধা, কারণ ESP32 বোর্ডটি চওড়া। **শুধু এই সেট দিয়েই ৪৫টি ল্যাবের ৩৭টি করা যায়।** কিছু ল্যাবে রিলে বা পাম্পের বদলে LED, আর সেন্সরের বদলে পটেনশিওমিটার ব্যবহার করবেন। শুধু আটটি ল্যাবে বাড়তি যন্ত্রাংশ লাগে: 2.3, 2.4, 5.2, 5.3, 8.1, 8.4, 9.1 ও 9.3।

### Set 2: Weeks 2 to 5

| Part | Pieces | About (BDT) |
|---|---|---|
| RS-485 module for 3.3 V | 1 | 450 to 700 |
| Relay module 5 V that works with a 3.3 V signal | 1 | 55 to 120 |
| Buzzer, **active** type for 3 to 5 V | 1 | 15 |
| MPU6050 vibration sensor | 1 | 200 to 375 |
| Small 5 V fan (USB) | 1 | ask your shop |
| **Sum** | | **about 700 to 1,200 and the fan** |
| Only for Lab 2.3: a second ESP32 board | 1 | 940 to 1,760 |
| Only for Lab 2.4: LoRa SX1278 (Ra-02) with antenna | 2 | 730 to 1,290 each |

> **বাংলা:** **সেট ২:** RS-485 মডিউল (৩.৩ ভোল্ট), ৩.৩ ভোল্টের সিগন্যালে চলে এমন রিলে মডিউল, **active** ধরনের বাজার (buzzer), MPU6050 ও ছোট USB ফ্যান, প্রায় ৭০০ থেকে ১,২০০ টাকা ও ফ্যানের দাম। দ্বিতীয় ESP32 শুধু Lab 2.3 এ, আর দুটি LoRa মডিউল শুধু Lab 2.4 এ লাগে। এগুলো না কিনলেও কোর্স শেষ করা যায়।

### Set 3: Weeks 6 to 9

| Part | Pieces | About (BDT) |
|---|---|---|
| Capacitive soil sensor | 1 | 270 to 430 |
| Small water pump for 5 V (often sold as "3 to 6 V") | 1 | 120 to 250 |
| Float switch | 1 | 110 to 150 |
| RC522 RFID reader with cards | 1 | 180 to 215 |
| DS18B20 temperature sensor | 1 | 95 to 210 |
| Resistors 4.7 kΩ and 20 kΩ | 2 of each | about 40 |
| NEO-6M GPS module | 1 | 400 to 590 |
| INA219 current sensor | 1 | 160 |
| PZEM-004T v3 energy meter with clamp | 1 | about 1,750 |
| **Sum** | | **about 3,100 to 3,800** |
| Only for Lab 9.3: small 12 V lamp or fan, and a 9 V or 12 V DC adapter (or a 12 V battery **with fuse**) | 1 | ask your shop |
| For the final project "irrigation": flow meter YF-S201 | 1 | 350 to 500 |
| Only for real pH measurements: pH sensor with module | 1 | about 2,650 |

> **বাংলা:** **সেট ৩:** মাটির সেন্সর, ছোট পাম্প, ফ্লোট সুইচ, RC522, DS18B20, GPS, INA219 ও PZEM-004T এনার্জি মিটার, মোট প্রায় ৩,১০০ থেকে ৩,৮০০ টাকা। Lab 9.3 এর জন্য আরও লাগবে ১২ ভোল্টের ছোট বাতি বা ফ্যান এবং ৯ বা ১২ ভোল্টের অ্যাডাপ্টার (অথবা **ফিউজসহ** ব্যাটারি)। সবগুলো একসাথে কিনবেন না: যে বিষয়ে কাজ করতে চান (খামার, কারখানা, গাড়ি বা বিদ্যুৎ) সেটির যন্ত্রাংশ আগে কিনুন।

### Set 4: for people who want to work in factories

| Part | About (BDT) |
|---|---|
| 24 V DC power supply, 1 to 2 A, closed type | 985 to 1,380 |
| Inductive proximity sensor for 24 V | 620 |
| Optocoupler module (or optocoupler and resistors), 24 V relay | 30 to 50 each for single parts |
| USB to RS-485 converter for your PC | up to 1,850 |
| Later: a small used PLC | 8,000 to 24,500 for a new Delta PLC. A used one often costs less |

> **বাংলা:** **সেট ৪ (কারখানায় কাজ করতে চাইলে):** ২৪ ভোল্টের বন্ধ ধরনের পাওয়ার সাপ্লাই, ইন্ডাক্টিভ সেন্সর, অপটোকাপলার, ২৪ ভোল্ট রিলে, পিসির জন্য USB থেকে RS-485 কনভার্টার। পরে একটি ছোট পুরনো PLC।

### Tools for your hands

| Tool | When | About (BDT) |
|---|---|---|
| Small screwdrivers | Week 0 | 35 to 570 |
| Wire cutter with stripper | Week 1 | 260 to 440 |
| Soldering iron with stand and solder ([how to solder](../reference/soldering.md)) | when a module has loose pins, often in Week 2 to 5 | from 380, a good one about 1,250 |
| Crimping tool and ferrules, labels, cable ties | Week 10 | ask your shop |
| Safety shoes, glasses | Week 16 | ask your shop |

**How to buy:** (1) Read the complete name on the page: 3.3 V or 5 V? With antenna? With **soldered** pins? (2) A buzzer must be the **active** type. A passive one only clicks with our programs. (3) Ask for the relay module: "Does it work with an ESP32?" The signal of the ESP32 is only 3.3 V. (4) Buy cheap parts two times, because one will die. (5) Test everything on the first day, then you can still give it back.

> **বাংলা:** **হাতের যন্ত্রপাতি:** ছোট স্ক্রু ড্রাইভার, তার কাটা ও ছেলার প্লায়ার্স, সোল্ডারিং আয়রন ([ঝালাই শেখার পাতা](../reference/soldering.md)), পরে ক্রিম্পিং টুল, লেবেল ও ক্যাবল টাই, কারখানার জন্য সেফটি জুতা ও চশমা।
>
> **কেনার নিয়ম:** ১) পুরো নাম পড়ুন: ৩.৩ ভোল্ট নাকি ৫ ভোল্ট? অ্যান্টেনা আছে? পিন ঝালাই করা? ২) বাজার (buzzer) অবশ্যই **active** ধরনের কিনুন, passive হলে আমাদের প্রোগ্রামে শুধু টিক শব্দ হবে। ৩) রিলে মডিউল কেনার সময় জিজ্ঞেস করুন, "এটি কি ESP32 এর সাথে চলে?" ESP32 এর সিগন্যাল মাত্র ৩.৩ ভোল্ট। ৪) সস্তা যন্ত্রাংশ দুটি করে কিনুন, একটি নষ্ট হবেই। ৫) প্রথম দিনই সব পরীক্ষা করুন, তাহলে ফেরত দেওয়া যাবে।

**Next:** [Week 0: electricity and programming](../week-00-basics/README.md)
