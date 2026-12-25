# It does not work! Find the mistake step by step

[Reference](README.md) · [Course home](../README.md) · [Server problems](../server/README.md#problems-and-answers)

Everybody has problems, also after 20 years. A professional is not a person without mistakes. A professional finds mistakes **with a method**.

> **বাংলা:** সমস্যা সবারই হয়, ২০ বছরের অভিজ্ঞতার পরেও। পেশাদার মানে ভুলহীন মানুষ নয়। পেশাদার ভুল খুঁজে বের করেন **নিয়ম মেনে**।

**Go to:** [The method](#1-the-method) · [Upload](#2-arduino-ide-and-upload) · [Board](#3-the-board) · [Sensors](#4-sensors-and-signals) · [Relay and pump](#5-relay-pump-and-motor) · [Wi-Fi](#6-wi-fi) · [MQTT](#7-mqtt) · [HTTP](#8-http) · [Modbus](#9-modbus) · [Server](#10-server-and-dashboard) · [Ask for help](#11-ask-for-help-in-the-right-way)

## 1. The method

Every system in this course is a chain:

**Power → Sensor → Board → Network → Broker → Database → Dashboard**

> **বাংলা:** এই কোর্সের প্রতিটি সিস্টেম একটি শিকল: পাওয়ার → সেন্সর → বোর্ড → নেটওয়ার্ক → ব্রোকার → ডেটাবেস → ড্যাশবোর্ড।

1. **Read the message.** The first error is the important one.
2. **Ask: what did I change last?** Go back one step. Does it work again?
3. **Measure the power first.** Very often it is only a loose wire, a weak supply or a missing GND.
4. **Cut the chain in the middle.** Dashboard is empty? Look at the middle first: does the message arrive at the broker? You see it in MQTTX. Yes: the mistake comes **after** the broker. No: it comes **before** the broker.
5. **Change only one thing, then test.** With three changes at once you learn nothing.
6. **Use a good part for comparison.** Another cable, another sensor, the example program of the lab.
7. **Write it down.** The same mistake comes back in six months.

> **বাংলা অনুবাদ**
>
> ১. **মেসেজটি পড়ুন।** প্রথম ভুলটিই আসল।  
> ২. **শেষে কী বদলেছি?** এক ধাপ পেছনে যান। আবার কাজ করছে?  
> ৩. **আগে পাওয়ার মাপুন।** খুব প্রায়ই কারণটি শুধু ঢিলা তার, দুর্বল সাপ্লাই বা GND না থাকা।  
> ৪. **শিকলটি মাঝখানে ভাগ করুন।** ড্যাশবোর্ড খালি? আগে মাঝখানে দেখুন: ব্রোকারে মেসেজ আসে? MQTTX এ দেখা যায়। এলে ভুল ব্রোকারের **পরে**, না এলে ব্রোকারের **আগে**।  
> ৫. **একবারে একটি জিনিস বদলে পরীক্ষা করুন।** তিনটি একসাথে বদলালে কিছুই শেখা যায় না।  
> ৬. **ভালো একটি অংশ দিয়ে মেলান:** অন্য ক্যাবল, অন্য সেন্সর, ল্যাবের উদাহরণ প্রোগ্রাম।  
> ৭. **লিখে রাখুন।** ছয় মাস পরে একই ভুল আবার আসবে।

## 2. Arduino IDE and upload

| You see | Reason | Do this |
|---|---|---|
| No port in the list | charging cable, or no driver | use a **data** cable. Install the driver (CH343 or CP210x) |
| `Failed to connect to ESP32-S3` | the board is not in upload mode | hold BOOT, press RST one time, release BOOT, upload again |
| `Access is denied` or `port is busy` | another program uses the port | close the other Serial Monitor and the Modbus simulator |
| `PubSubClient.h: No such file or directory` | the library is missing | **Tools > Manage Libraries**, install the name from the lab |
| `secrets.h: No such file or directory` | you have only the example file | copy `secrets.example.h`, name the copy `secrets.h`, write your values |
| `... was not declared in this scope` | wrong spelling or wrong capital letter | compare letter by letter |
| `Sketch too big` | the program place is too small | **Tools > Partition Scheme**, choose one with **3MB APP** |
| Upload OK, but the Serial Monitor is empty | wrong port or wrong setting | cable in the **COM** port: set **USB CDC On Boot > Disabled**. Cable in the **USB** port: **Enabled** |
| Strange characters like `⸮⸮` | wrong speed | set the Serial Monitor to **115200** |

> **বাংলা অনুবাদ**
>
> - **পোর্ট নেই:** চার্জিং ক্যাবল নয়, **ডেটা** ক্যাবল নিন, ড্রাইভার ইনস্টল করুন।
> - **Failed to connect:** BOOT চেপে ধরুন, RST একবার চাপুন, BOOT ছাড়ুন, আবার আপলোড।
> - **পোর্ট ব্যস্ত:** অন্য Serial Monitor বা সিমুলেটর বন্ধ করুন।
> - **No such file (লাইব্রেরি):** Manage Libraries থেকে ইনস্টল করুন। **secrets.h নেই:** `secrets.example.h` কপি করে নাম দিন `secrets.h`, নিজের তথ্য লিখুন।
> - **not declared:** বানান বা বড়-ছোট হাতের অক্ষর ভুল।
> - **Sketch too big:** Partition Scheme এ **3MB APP** আছে এমন একটি বাছুন।
> - **Serial Monitor খালি:** COM পোর্টে ক্যাবল হলে USB CDC On Boot **Disabled**, USB পোর্টে হলে **Enabled**।
> - **অদ্ভুত অক্ষর:** গতি **115200** করুন।

## 3. The board

| You see | Reason | Do this |
|---|---|---|
| Restarts again and again, `Brownout detector` | the voltage falls | shorter and thicker USB cable, 5 V supply with 2 A, own supply for pump and relay |
| Restarts, `Guru Meditation Error` | a mistake in the program | look at your last change. Often a list with too few places, or a text that is not there |
| Restarts every few seconds, `watchdog` | a loop that never ends | no long `while` and no long `delay` in `loop()` |
| The board gets hot | short circuit | **unplug at once.** Then search for the wrong wire |
| It does not start when a sensor is connected | the wire is on a start pin | do not use GPIO 0, 3, 45, 46 |
| It works on the PC, but not with the charger | weak charger or bad cable | measure 5 V at the board while it works |

> **বাংলা অনুবাদ**
>
> - **Brownout:** ভোল্টেজ পড়ে যায়। ছোট ও মোটা ক্যাবল, ৫ ভোল্ট ২ অ্যাম্পিয়ার সাপ্লাই, পাম্প ও রিলের আলাদা সাপ্লাই দিন।
> - **Guru Meditation Error:** প্রোগ্রামের ভুল। শেষ পরিবর্তনটি দেখুন।
> - **watchdog:** কোনো লুপ শেষ হচ্ছে না। `loop()` এ লম্বা `while` বা `delay` রাখবেন না।
> - **বোর্ড গরম:** শর্ট সার্কিট। **সাথে সাথে প্লাগ খুলুন**, তারপর ভুল তার খুঁজুন।
> - **সেন্সর লাগালে চালু হয় না:** GPIO 0, 3, 45, 46 ব্যবহার করবেন না।
> - **পিসিতে চলে, চার্জারে চলে না:** চার্জার দুর্বল বা ক্যাবল খারাপ। চলার সময় বোর্ডে ৫ ভোল্ট মাপুন।

## 4. Sensors and signals

| You see | Reason | Do this |
|---|---|---|
| SHT31, MPU6050 or INA219 `not found` | SDA and SCL changed, no GND, or loose pins | SDA = 8, SCL = 9. Measure 3.3 V at the sensor. Loose pins: [solder them](soldering.md) |
| LoRa or RFID `not found` | one of the many wires is wrong, or the pins are not soldered | CS = 10 (the module calls it NSS or SDA), MOSI = 11, SCK = 12, MISO = 13, RST = 14. Only 3.3 V |
| `No data from the GPS module` | TX and RX changed | GPS TX to GPIO 18, GPS RX to GPIO 17 |
| GPS finds no satellites | you are inside a house | go outside and wait some minutes |
| `No answer from the meter` (Lab 9.1) | the 220 V side is off, RX and TX changed, or this meter needs 5 V | the electrician checks the 220 V side. Change the wires at GPIO 17 and 18. Then try 5 V with two resistors, see [Lab 9.1](../week-09-energy-management/class-1.md) |
| Address `0x45`, not `0x44` | another version of the sensor | change the address in the program |
| Analog value is always 4095 | more than 3.1 V at the pin | **unplug.** Check the voltage divider and its GND |
| Analog value is always 0 | no signal, or wrong pin | use GPIO 4 or 5. Measure at the pin |
| The soil value does not change, or only very slowly | a bad copy of the sensor. There are many | test it in the air and in a glass of water, see [Lab 6.1](../week-06-precision-agriculture/class-1.md). Then take another sensor |
| The value jumps | noise, long cable | common GND, shorter cable, average of 50 readings, not beside a motor cable |
| `FAULT: wire is broken` (4–20 mA) | no current | is 24 V at the sensor? Is plus on plus? |
| The button is always ON, or never ON | you use two legs that are joined inside | use two legs in opposite corners |
| The button counts 3 times | the contact shakes | 30 ms debounce, see [Lab 1.2](../week-01-iot-foundations/class-1.md) |
| Temperature is too high by 1 to 3 °C | the board warms the sensor | move the sensor away from the board |
| `SENSOR FAULT` (Lab 8.2) or DS18B20 shows −127 °C | no contact with the sensor | 4.7 kΩ between data and 3.3 V, check GND |
| DS18B20 shows 85 °C | you read too early | wait for the measurement (0.75 s) |

> **বাংলা অনুবাদ**
>
> - **SHT31, MPU6050 বা INA219 পাওয়া যায় না:** SDA = 8, SCL = 9, GND আছে কি না এবং সেন্সরে ৩.৩ ভোল্ট মাপুন। পিন আলাদা থাকলে [ঝালাই করুন](soldering.md)।
> - **LoRa বা RFID পাওয়া যায় না:** CS = 10 (মডিউলে লেখা থাকে NSS বা SDA), MOSI = 11, SCK = 12, MISO = 13, RST = 14 মেলান। শুধু ৩.৩ ভোল্ট, আর পিন ঝালাই করা কি না দেখুন।
> - **GPS এর ডেটা নেই:** GPS TX → GPIO 18, GPS RX → GPIO 17। স্যাটেলাইট না পেলে ঘরের বাইরে গিয়ে কয়েক মিনিট অপেক্ষা করুন।
> - **মিটার উত্তর দেয় না (Lab 9.1):** ২২০ ভোল্টের দিক ইলেকট্রিশিয়ান দেখবেন। আপনি GPIO 17 ও 18 এর তার দুটি বদলে দেখুন। তাতেও না হলে ৫ ভোল্ট ও দুটি রেজিস্টর দিয়ে চেষ্টা করুন, [Lab 9.1](../week-09-energy-management/class-1.md) দেখুন।
> - **সবসময় 4095:** পিনে ৩.১ ভোল্টের বেশি। **প্লাগ খুলুন**, ভোল্টেজ ডিভাইডার ও GND দেখুন।
> - **সবসময় 0:** সিগন্যাল নেই বা ভুল পিন। GPIO 4 বা 5 ব্যবহার করুন।
> - **মাটির মান বদলায় না, বা খুব ধীরে বদলায়:** সেন্সরটি খারাপ নকল, এমন অনেক আছে। বাতাসে ও এক গ্লাস পানিতে পরীক্ষা করুন ([Lab 6.1](../week-06-precision-agriculture/class-1.md)), তারপর অন্য সেন্সর নিন।
> - **মান লাফায়:** GND এক করুন, তার ছোট করুন, ৫০ বারের গড় নিন, মোটরের তার থেকে দূরে রাখুন।
> - **৪–২০ mA তে FAULT:** সেন্সরে ২৪ ভোল্ট আছে? প্লাস ঠিক জায়গায়?
> - **বোতাম সবসময় চাপা দেখায়, বা কখনো না:** ভিতরে জোড়া দুটি পা ব্যবহার করেছেন। কোনাকুনি দুটি পা ব্যবহার করুন।
> - **বোতাম ৩ বার গোনে:** ৩০ ms ডিবাউন্স দিন।
> - **তাপমাত্রা ১ থেকে ৩ ডিগ্রি বেশি:** বোর্ডের গরম লাগছে, সেন্সর দূরে সরান।
> - **`SENSOR FAULT` (Lab 8.2) বা DS18B20 −১২৭:** সংযোগ নেই, ডেটা ও ৩.৩ ভোল্টের মাঝে ৪.৭ কিলোওহম দিন। **৮৫:** খুব তাড়াতাড়ি পড়েছেন, ০.৭৫ সেকেন্ড অপেক্ষা করুন।

## 5. Relay, pump and motor

| You see | Reason | Do this |
|---|---|---|
| The relay does nothing, its lamp is dark | no 5 V. On many cheap boards the pin `5V` gives much less from USB | measure at VCC of the module: it must be more than 4.5 V. If not: an own 5 V supply for the module, and join both GNDs. Can you solder? Then close the two pads `IN-OUT` on the board |
| The relay is ON when it should be OFF | the module turns on with LOW | in the program change the two lines `RELAY_ON` and `RELAY_OFF` (or `PUMP_ON` and `PUMP_OFF`) |
| The pump starts for a moment after every power cut | OFF is written too late, or before `pinMode` | the first two lines of `setup()`: `pinMode`, then at once `digitalWrite` with OFF. See the [first pattern](README.md#six-program-patterns) |
| The relay clicks at every start or upload | it is on GPIO 40 (HIGH at every start), or the pin has no fixed voltage until the program runs | use GPIO 41 or 42. It still clicks? Put 10 kΩ from the pin to GND. If your module turns on with LOW: 10 kΩ from the pin to 3.3 V |
| The relay never goes OFF, its lamp stays on | the module wants a 5 V signal, the ESP32 gives 3.3 V | take a module that works with 3.3 V. Has it a jumper between `VCC` and `JD-VCC`? Take the jumper off, then `VCC` to 3.3 V and `JD-VCC` to 5 V |
| It clicks, but the pump does not run | the wire is on NC, or no pump supply | use COM and **NO**. Measure 12 V at the pump |
| `flow_fault` is 1, but the water runs (final project) | the board does not see the pulses of the flow meter | blow into the meter: `liters` must go up. If not: 4.7 kΩ between the yellow and the red wire, 5 V at the red wire, arrow in the direction of the water |
| The board restarts when the pump starts | the pump pulls the voltage down | own supply for the pump, diode at the pump, no common thin wires |
| The lamp goes off, but the pump still runs | the contact is welded, the load is too big | new relay. For a bigger load use a contactor |
| The buzzer only clicks | it is a **passive** buzzer | our programs need an **active** buzzer |
| A fan runs backwards | plus and minus changed (DC) | change the two wires. For a 3-phase motor: electrician |

**Relay contact with 220 V? Do not search for the mistake yourself.** Switch off, lock, and call the electrician.

> **বাংলা অনুবাদ**
>
> - **রিলে কিছুই করে না, বাতিও জ্বলে না:** ৫ ভোল্ট আসছে না। USB দিয়ে চললে অনেক সস্তা বোর্ডের `5V` পিনে অনেক কম ভোল্টেজ থাকে। মডিউলের VCC তে মাপুন, ৪.৫ ভোল্টের বেশি হতে হবে। না হলে মডিউলকে আলাদা ৫ ভোল্ট সাপ্লাই দিন এবং দুটি GND জুড়ে দিন। ঝালাই জানলে বোর্ডের `IN-OUT` লেখা দুটি প্যাড জুড়ে দিতে পারেন।
> - **রিলে উল্টো কাজ করে:** মডিউলটি LOW এ চালু হয়। প্রোগ্রামে `RELAY_ON` ও `RELAY_OFF` (বা `PUMP_ON` ও `PUMP_OFF`) এর মান অদলবদল করুন।
> - **বিদ্যুৎ এলেই পাম্প এক মুহূর্ত চালু হয়:** `setup()` এর প্রথম দুই লাইনে আগে `pinMode`, তারপর সাথে সাথে OFF দিয়ে `digitalWrite` লিখুন।
> - **প্রতিবার চালু বা আপলোডের সময় রিলে ক্লিক করে:** রিলে GPIO 40 এ আছে (চালু হওয়ার সময় এটি HIGH হয়), অথবা প্রোগ্রাম শুরু না হওয়া পর্যন্ত পিনে নির্দিষ্ট ভোল্টেজ থাকে না। GPIO 41 বা 42 ব্যবহার করুন। তবুও ক্লিক করলে পিন থেকে GND তে ১০ কিলোওহম দিন। মডিউল LOW এ চালু হলে ১০ কিলোওহম দিন পিন থেকে ৩.৩ ভোল্টে।
> - **রিলে কখনো বন্ধ হয় না, তার বাতিও জ্বলে থাকে:** মডিউলটি ৫ ভোল্টের সিগন্যাল চায়, ESP32 দেয় ৩.৩ ভোল্ট। ৩.৩ ভোল্টে চলে এমন মডিউল নিন। `VCC` ও `JD-VCC` এর মাঝে জাম্পার থাকলে সেটি খুলে `VCC` তে ৩.৩ ভোল্ট আর `JD-VCC` তে ৫ ভোল্ট দিন।
> - **ক্লিক করে, পাম্প চলে না:** COM ও **NO** ব্যবহার করুন, পাম্পে ১২ ভোল্ট মাপুন।
> - **পানি চলে, তবুও `flow_fault` 1 (শেষ প্রজেক্ট):** বোর্ড ফ্লো মিটারের পালস দেখছে না। মিটারে ফুঁ দিন, `liters` বাড়তে হবে। না বাড়লে দেখুন: হলুদ ও লাল তারের মাঝে ৪.৭ কিলোওহম, লাল তারে ৫ ভোল্ট, আর তীর পানির দিকে।
> - **পাম্প চালু হলে বোর্ড রিস্টার্ট:** পাম্পের আলাদা সাপ্লাই ও ডায়োড দিন।
> - **বাতি নিভে যায়, তবুও পাম্প চলে:** কন্টাক্ট জোড়া লেগে গেছে, লোড বেশি ছিল। নতুন রিলে, বড় লোডে কন্টাক্টর।
> - **বাজার (buzzer) শুধু টিক শব্দ করে:** এটি passive ধরনের। আমাদের প্রোগ্রামে **active** ধরনের লাগবে।
> - **ফ্যান উল্টো ঘোরে:** DC হলে দুই তার বদলান। ৩-ফেজ মোটর হলে ইলেকট্রিশিয়ান।
>
> **রিলেতে ২২০ ভোল্ট? নিজে ভুল খুঁজবেন না।** বন্ধ করে লক করুন এবং ইলেকট্রিশিয়ান ডাকুন।

## 6. Wi-Fi

| You see | Reason | Do this |
|---|---|---|
| Only dots `.....`, for ever | wrong name or password | capital letters count. No space at the end |
| Your network is not in the scan (Lab 2.1) | it is a 5 GHz network | the ESP32-S3 can only use **2.4 GHz**. Switch it on in the router |
| Connected at the table, not in the hall | weak signal | under −80 dBm is too weak. Move the router or the antenna |
| Connected, but no internet | login page of a hotel or office | such networks do not work for devices. Ask the IT person for an own network |
| Lost every night | the router restarts, or the power is off | normal. The program must repair it alone, see [Lab 2.2](../week-02-wireless-and-networks/class-1.md) |

> **বাংলা অনুবাদ**
>
> - **শুধু বিন্দু আসে:** নাম বা পাসওয়ার্ড ভুল। বড়-ছোট হাতের অক্ষর আলাদা, শেষে ফাঁকা জায়গা নয়।
> - **স্ক্যানে নেটওয়ার্ক নেই:** সেটি ৫ GHz। ESP32-S3 শুধু **২.৪ GHz** পারে, রাউটারে চালু করুন।
> - **টেবিলে চলে, হলে চলে না:** −৮০ dBm এর নিচে খুব দুর্বল। রাউটার বা অ্যান্টেনা সরান।
> - **যুক্ত, কিন্তু ইন্টারনেট নেই:** হোটেল বা অফিসের লগইন পাতা। IT এর লোকের কাছে আলাদা নেটওয়ার্ক চান।
> - **প্রতি রাতে কেটে যায়:** স্বাভাবিক। প্রোগ্রামকে নিজেই ঠিক করতে হবে (Lab 2.2)।

## 7. MQTT

The Serial Monitor shows `failed` and a number. The number tells you the reason:

| Number | Meaning | Do this |
|---|---|---|
| −2 | cannot reach the server | is the server running? Write the IP address of the PC, not `localhost`. Allow port 1883 in the [firewall](../server/README.md#step-6-connect-your-esp32) |
| −4 (Weeks 1 to 4), −1 (Week 8 and later) | no answer in time | weak Wi-Fi, or another program uses this port |
| 4 or 5 | user name or password is wrong | compare `secrets.h` with `settings.env` |

| You see | Reason | Do this |
|---|---|---|
| `Connecting... OK` comes again and again | **two devices with the same name** throw each other out | give every device its own name. Close the second copy |
| `NOT sent:` | the message is bigger than the buffer, or the connection is gone | `mqtt.setBufferSize(512)` or more |
| Connected, but no message in MQTTX | another topic | listen to `iot/#`. Compare every letter |
| The order does nothing | it is not good JSON | write `{"relay1": 1}` with straight quotes `"` |
| An old order comes again after a restart | it was sent as **retained** | send orders without "Retain". Delete it with an empty retained message |
| TLS fails, `certificate` in the text | wrong time or wrong certificate | first get the time from the internet (NTP), then connect |

> **বাংলা অনুবাদ**
>
> **`failed` এর পাশের সংখ্যাই কারণ বলে দেয়:**
> - **−2:** সার্ভারে পৌঁছানো যায় না। সার্ভার চলছে? `localhost` নয়, পিসির IP ঠিকানা লিখুন। ফায়ারওয়ালে 1883 পোর্ট খুলুন।
> - **−4 (Week 1 থেকে 4) বা −1 (Week 8 থেকে):** সময়মতো উত্তর নেই। Wi-Fi দুর্বল, অথবা অন্য প্রোগ্রাম এই পোর্ট ব্যবহার করছে।
> - **4 বা 5:** ইউজার বা পাসওয়ার্ড ভুল। `secrets.h` ও `settings.env` মেলান।
>
> **অন্য সমস্যা:** `Connecting... OK` বারবার এলে একই নামের **দুটি ডিভাইস** একে অন্যকে বের করে দিচ্ছে, প্রতিটির আলাদা নাম দিন। `NOT sent` হলে বাফার বাড়ান। MQTTX এ কিছু না এলে `iot/#` শুনুন। নির্দেশে কাজ না হলে JSON ঠিক আছে কি না দেখুন। রিস্টার্টের পর পুরনো নির্দেশ এলে সেটি **Retain** করে পাঠানো হয়েছিল। TLS ব্যর্থ হলে আগে ইন্টারনেট থেকে সময় নিন।

## 8. HTTP

| Code | Meaning | Do this |
|---|---|---|
| 200 | OK | nothing |
| 400 | the server does not understand you | check the address and the values |
| 401, 403 | the key is wrong | copy the API key again |
| 404 | this page does not exist | check the address |
| 429 | too many requests | wait longer between two messages |
| 500 and more | the server has a problem | try again later |
| −1 | no connection | Wi-Fi? Correct server name? |
| −11 | no answer in time | try again. Slow network |

ThingSpeak answers `0`? Then it did not save the value. With the free plan wait at least 15 seconds.

> **বাংলা অনুবাদ**
>
> ২০০ ঠিক আছে। ৪০০ ঠিকানা বা মান ভুল। ৪০১, ৪০৩ কী (API key) ভুল। ৪০৪ ঠিকানা নেই। ৪২৯ খুব ঘন ঘন পাঠাচ্ছেন। ৫০০ বা বেশি হলে সমস্যা সার্ভারের। −১ সংযোগ নেই। −১১ সময়মতো উত্তর আসেনি।
>
> ThingSpeak `0` উত্তর দিলে মানটি সংরক্ষণ হয়নি। ফ্রি প্ল্যানে কমপক্ষে ১৫ সেকেন্ড অপেক্ষা করুন।

## 9. Modbus

| Code | Meaning | Do this |
|---|---|---|
| `0xE2` | no answer | power, A and B changed, address, baud rate |
| `0xE3` | the message is broken (CRC) | parity, noise, 120 Ω at both ends |
| `0xE0` | another device answered | two devices with the same address |
| `0x01` | this function does not exist | try function 03 or 04, read the manual |
| `0x02` | this register does not exist | register minus 1. Some manuals start counting at 1 |
| `0x03` | wrong number of registers | read fewer registers at one time |

**The value is strange?** 65,535 or 65,534 is often a **negative** number (−1, −2). A very big jump can mean that the two halves of a 32-bit number are in the wrong order. 254 in place of 25.4 only needs ÷ 10.

**Nobody on the cable answers while you upload a program?** The direction pin has no fixed voltage in this time, so your module can block the whole cable. Put 10 kΩ from GPIO 16 to GND. In a factory always do this.

> **বাংলা অনুবাদ**
>
> - **0xE2:** উত্তর নেই: পাওয়ার, A ও B উল্টো, ঠিকানা, বড রেট।
> - **0xE3:** মেসেজ ভাঙা: প্যারিটি, গোলমাল, দুই মাথায় ১২০ ওহম।
> - **0xE0:** একই ঠিকানার দুটি ডিভাইস।
> - **0x01:** ফাংশন ০৩ বা ০৪ চেষ্টা করুন। **0x02:** রেজিস্টার নম্বর থেকে ১ বাদ দিন, কিছু ম্যানুয়াল ১ থেকে গোনে। **0x03:** একবারে কম রেজিস্টার পড়ুন।
>
> **মান অদ্ভুত?** ৬৫,৫৩৫ বা ৬৫,৫৩৪ প্রায়ই **ঋণাত্মক** সংখ্যা (−১, −২)। হঠাৎ অনেক বড় মান মানে ৩২-বিট সংখ্যার দুই অর্ধেক উল্টো ক্রমে থাকতে পারে। ২৫.৪ এর জায়গায় ২৫৪ হলে শুধু ১০ দিয়ে ভাগ করুন।
>
> **আপলোডের সময় ক্যাবলের কেউ উত্তর দেয় না?** তখন দিক বদলানোর পিনে নির্দিষ্ট ভোল্টেজ থাকে না, তাই আপনার মডিউল পুরো ক্যাবল আটকে রাখতে পারে। GPIO 16 থেকে GND তে ১০ কিলোওহম দিন। কারখানায় এটি সবসময় করবেন।

## 10. Server and dashboard

| You see | Reason | Do this |
|---|---|---|
| `Cannot connect to the Docker daemon` or `error during connect` | Docker Desktop is closed | open it and wait until the engine is running |
| `couldn't find env file` | `settings.env` is missing, or you are in the wrong folder | go to the `server` folder. Copy the example file |
| One program is not `running` | look into its messages | `docker compose --env-file settings.env logs --tail 50 telegraf` |
| Grafana says `No data` | wrong time, site or device | choose "Last 15 minutes". Choose your site and device at the top |
| The message is in MQTTX, but not in Grafana | the number is a text | send `28.4`, not `"28.4"`. Telegraf ignores texts |
| Every value is 6 hours wrong | world time (UTC) and Bangladesh time | send UTC. Grafana changes it to the time of your browser |
| No message on the phone | wrong bot token or chat ID | do [Lab 3.3](../week-03-cloud-and-dashboards/class-2.md) again, step by step |

More answers are in the [server guide](../server/README.md#problems-and-answers).

> **বাংলা অনুবাদ**
>
> - **Docker daemon:** Docker Desktop বন্ধ। খুলে ইঞ্জিন চালু হওয়া পর্যন্ত অপেক্ষা করুন।
> - **env file নেই:** `server` ফোল্ডারে যান, উদাহরণ ফাইলটি কপি করুন।
> - **No data:** "Last 15 minutes" দিন, ওপরে নিজের সাইট ও ডিভাইস বাছুন।
> - **MQTTX এ আসে, Grafana তে আসে না:** সংখ্যাটি লেখা হিসেবে যাচ্ছে। `"28.4"` নয়, `28.4` পাঠান।
> - **৬ ঘণ্টার পার্থক্য:** UTC সময় পাঠান, Grafana নিজেই ব্রাউজারের সময়ে বদলে নেয়।
> - **ফোনে মেসেজ আসে না:** বট টোকেন বা চ্যাট আইডি ভুল, Lab 3.3 আবার ধাপে ধাপে করুন।

## 11. Ask for help in the right way

You tried for one hour? Then ask. A good question gets an answer in minutes:

1. **What I want:** "The LED must go on when I press the button."
2. **What I see:** the exact text or a photo. Not "it does not work".
3. **What I tried:** "Another button, same result."
4. **My wiring:** a photo or a drawing with pin numbers.
5. **My program:** the complete code, but **without passwords and keys**.

Often you find the answer yourself while you write the question.

**Where:** your teacher and classmates, the [Arduino forum](https://forum.arduino.cc), the [ESP32 forum](https://esp32.com). An AI assistant is also fine. But check its answer with the manual, and never paste passwords or customer data.

> **বাংলা অনুবাদ**
>
> এক ঘণ্টা চেষ্টা করেছেন? এবার জিজ্ঞেস করুন। ভালো প্রশ্নের উত্তর কয়েক মিনিটেই পাওয়া যায়:  
> ১. **কী চাই:** "বোতাম চাপলে LED জ্বলবে।"  
> ২. **কী দেখছি:** হুবহু লেখা বা ছবি। শুধু "কাজ করে না" নয়।  
> ৩. **কী চেষ্টা করেছি:** "অন্য বোতামেও একই ফল।"  
> ৪. **তারের সংযোগ:** ছবি বা পিন নম্বরসহ আঁকা।  
> ৫. **প্রোগ্রাম:** পুরো কোড, তবে **পাসওয়ার্ড ও কী বাদ দিয়ে**।
>
> প্রশ্নটি লিখতে গিয়েই অনেক সময় নিজে উত্তর পেয়ে যাবেন।
>
> **কোথায়:** শিক্ষক ও সহপাঠী, Arduino ফোরাম, ESP32 ফোরাম। AI সহকারীকেও জিজ্ঞেস করতে পারেন, তবে উত্তর ম্যানুয়ালের সাথে মেলান এবং পাসওয়ার্ড বা গ্রাহকের তথ্য কখনো দেবেন না।
