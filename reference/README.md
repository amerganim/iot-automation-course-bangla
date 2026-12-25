# Reference: pins, formulas, program patterns, commands and sources

[Course home](../README.md)

- [It does not work! Find the mistake step by step](troubleshooting.md)
- [How to read a program: all signs, and one program line by line](read-code.md)
- [Solder your first pins](soldering.md)
- [Word list English and Bangla](word-list.md)
- [Server guide](../server/README.md)
- On this page: [pins](#pins-of-the-esp32-s3-in-this-course) · [formulas](#formulas) · [program patterns](#six-program-patterns) · [MQTT](#mqtt-topics) · [Modbus](#modbus) · [commands](#commands) · [sources](#where-the-numbers-come-from)

> **বাংলা:** দ্রুত দেখার পাতা: পিন, সূত্র, প্রোগ্রামের ছয়টি নিয়ম, কমান্ড ও তথ্যের উৎস। ছাপিয়ে টেবিলের পাশে রাখুন। কিছু কাজ না করলে [সমস্যা সমাধানের পাতা](troubleshooting.md), প্রোগ্রামের চিহ্নের জন্য [প্রোগ্রাম পড়ার পাতা](read-code.md), আর শব্দের অর্থের জন্য [শব্দতালিকা](word-list.md) দেখুন।

## Pins of the ESP32-S3 in this course

| GPIO | Used for |
|---|---|
| 4 / 5 | analog input 1 / analog input 2 (4–20 mA) |
| 6 / 7 / 47 | button or sensor / counter, flow meter / third input |
| 8 / 9 | I2C: SDA / SCL |
| 10 / 11 / 12 / 13 / 14 | SPI: CS / MOSI / SCK / MISO / RST |
| 15 | LED |
| 16 / 17 / 18 | RS-485: direction / TX / RX |
| 21 | LoRa DIO0 |
| 39 | buzzer |
| 41 / 42 | relay 1 / relay 2 |

Do not use: 0, 3, 45, 46 (start of the board), 19, 20 (USB), 26 to 37 (memory), 43, 44 (serial port). **No relay on GPIO 40:** the chip makes this pin HIGH at every start.

> **বাংলা:** এই কোর্সে কোন পিন কী কাজে লাগে। ০, ৩, ৪৫, ৪৬, ১৯, ২০, ২৬ থেকে ৩৭, ৪৩ ও ৪৪ ব্যবহার করবেন না। **GPIO 40 এ রিলে নয়:** প্রতিবার চালু হওয়ার সময় চিপ নিজেই এটিকে HIGH করে দেয়।

## Formulas

| What | Formula | Example |
|---|---|---|
| Ohm's law | V = I × R | 20 mA × 120 Ω = 2.4 V |
| Voltage divider | V × R2 ÷ (R1 + R2) | 5 V, 10 kΩ, 20 kΩ to GND → 3.3 V |
| Power | W = V × A | 12 V × 2 A = 24 W |
| Energy | kWh = kW × hours | 0.5 kW × 10 h = 5 kWh |
| 4–20 mA | value = low + (mA − 4) ÷ 16 × (high − low) | 8 mA, 0 to 100 °C → 25 °C |
| Battery life | hours = mAh ÷ mA | 2,000 ÷ 0.5 = 4,000 h |
| OEE | availability × performance × quality | 0.90 × 0.80 × 0.98 = 71% |
| Fan or pump with VFD | power goes with speed³ | 80% speed → 51% power |
| Payback | cost ÷ (saving − support) per month | 30,000 ÷ 4,000 = 7.5 months |

> **বাংলা:** সবচেয়ে বেশি ব্যবহৃত সূত্র ও উদাহরণ। প্রতিটি সূত্র একবার নিজের সংখ্যা দিয়ে হিসাব করে দেখুন।

## Six program patterns

These small pieces are in almost every program of this course. The complete sketch is [patterns.ino](code/patterns/patterns.ino).

**1. Safe start.** These are the first two lines of `setup()`. The order is important: the ESP32 ignores `digitalWrite` **before** `pinMode`. Then a relay that turns on with LOW starts the pump after every power cut.

```cpp
pinMode(PUMP_PIN, OUTPUT);
digitalWrite(PUMP_PIN, PUMP_OFF);
```

**2. A job every 2 seconds, without `delay()`.** The program stays free for other work.

```cpp
if (now - lastSend >= 2000) {
  lastSend = now;
```

**3. Trust a button only after 30 ms.** One press is one press.

```cpp
if (reading != lastReading) {
  lastReading = reading;
  lastChange = now;
}
if (now - lastChange >= 30 && reading != trusted) {
```

**4. Two limits.** The pump does not switch on and off all the time.

```cpp
if (soil < 35) return true;      // dry: start
if (soil > 60) return false;     // wet: stop
return pumpOn;                   // in the middle: stay as you are
```

**5. Never believe a broken sensor.** Under 3.6 mA the wire is broken.

```cpp
float mA = analogReadMilliVolts(PRESSURE_PIN) / 120.0;
if (mA < 3.6 || mA > 21.0) return false;   // broken wire or short circuit
bar = (mA - 4) / 16 * 10;                  // the sensor goes from 0 to 10 bar
```

**6. An average makes a jumping value quiet.**

```cpp
long sum = 0;
for (int i = 0; i < 50; i++) sum += analogReadMilliVolts(pin);
return sum / 50.0;
```

> **বাংলা অনুবাদ**
>
> এই ছোট অংশগুলো কোর্সের প্রায় সব প্রোগ্রামে আছে:  
> ১. **নিরাপদ শুরু:** এই দুটি লাইন `setup()` এর একদম প্রথমে থাকবে। আগে `pinMode`, তারপর সাথে সাথে OFF। `pinMode` এর **আগে** লেখা `digitalWrite` ESP32 মানে না। তখন LOW এ চালু হওয়া রিলে প্রতিবার বিদ্যুৎ এলে পাম্প চালু করে দেয়।  
> ২. **`delay()` ছাড়া ২ সেকেন্ড পর পর কাজ:** প্রোগ্রাম অন্য কাজের জন্য মুক্ত থাকে।  
> ৩. **বোতামকে ৩০ ms পরে বিশ্বাস করুন:** এক চাপ মানে এক চাপ।  
> ৪. **দুটি সীমা:** পাম্প বারবার অন-অফ হয় না।  
> ৫. **নষ্ট সেন্সরকে কখনো বিশ্বাস করবেন না:** ৩.৬ mA এর কম মানে তার ছেঁড়া।  
> ৬. **গড়:** লাফানো মানকে শান্ত করে।

## MQTT topics

`iot/<site>/<device>/` + `telemetry` (live values), `history` (values with time), `status` (online or offline), `state` (outputs), `cmd` (orders), `alert`, `health`.

> **বাংলা:** টপিকের নিয়ম: সাইট, ডিভাইস, তারপর মেসেজের ধরন। নির্দেশ পাঠাতে `cmd`, মান দেখতে `telemetry`।

## Modbus

| Function | What it does |
|---|---|
| 01 / 02 | read outputs (coils) / read digital inputs |
| 03 / 04 | read holding registers / read input registers |
| 05 / 06 | write one output / write one register |
| 15 / 16 | write many outputs / write many registers |

Normal settings: 9600 baud, 8 data bits, no parity, 1 stop bit (8N1). Every device needs its own address from 1 to 247. The numbers of the errors are in [troubleshooting](troubleshooting.md#9-modbus).

> **বাংলা:** ০৩ ও ০৪ দিয়ে রেজিস্টার পড়া, ০৬ দিয়ে একটি রেজিস্টার লেখা, ০৫ দিয়ে একটি আউটপুট চালানো। সাধারণ সেটিং ৯৬০০ বড, 8N1। প্রতিটি ডিভাইসের আলাদা ঠিকানা (১ থেকে ২৪৭) লাগে।

## Commands

**Server** (in the folder `server`):

| You want to | Command |
|---|---|
| start | `docker compose --env-file settings.env up -d` |
| see what runs | `docker compose --env-file settings.env ps` |
| read the messages of one program | `docker compose --env-file settings.env logs --tail 50 telegraf` |
| stop, the data stays | `docker compose --env-file settings.env down` |

**Tools** (in the main folder of the course):

| You want to | Command |
|---|---|
| fake devices for the server | `python tools/device_simulator.py --password YOUR_PASSWORD` |
| a fake Modbus sensor | `python tools/modbus_slave_sim.py --port COM5` |
| read a Modbus TCP device | `python tools/modbus_tcp_read.py 192.168.0.120` |
| compare before and after | `python tools/before_after.py --demo` |
| find the IP address of your PC | `ipconfig` |

**Git** (in your project folder): `git add .` then `git commit -m "What I changed"` then `git push`. The first time: see [Week 13](../week-12-15-capstone/week-13-build.md).

> **বাংলা:** সার্ভার চালু, দেখা ও বন্ধ করার কমান্ড `server` ফোল্ডারে চালান। টুলগুলো কোর্সের মূল ফোল্ডারে চালান। Git এ তিনটি ধাপ: `add`, `commit`, `push`।

## Where the numbers come from

Facts change. Numbers were checked in December 2026. Prices are from Bangladeshi shop pages.

| Topic | Source |
|---|---|
| GPIO 40 is HIGH at the start | [Espressif hardware guide](https://docs.espressif.com/projects/esp-hardware-design-guidelines/en/latest/esp32s3/schematic-checklist.html#io-pad-status-after-chip-initialization-in-the-usb-otg-download-boot-mode) (there GPIO 40 has the name MTDO) |
| No 5 V at the pin `5V` | [Arduino forum](https://forum.arduino.cc/t/chinese-esp32-s3-5v-pin-warning/1192758), [notes about the board](https://github.com/deepcoder/YD-ESP32-23) |
| One power source at a time | [Espressif board guide](https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32s3/esp32-s3-devkitc-1/user_guide_v1.1.html#power-supply-options) |
| Energy meter PZEM-004T with 3.3 V | [drawing of the circuit](https://github.com/TheHWcave/Peacefair-PZEM-004T-), [the library](https://github.com/mandulaj/PZEM-004T-v30), [Tasmota](https://tasmota.github.io/docs/PZEM-0XX/) |
| Resistors for the flow meter YF-S201 | [divider](https://www.tinkered.ai/components/yf-s201-water-flow-sensor), [4.7 kΩ to 5 V](https://github.com/KRISUUUU/smart-water-filter-pro/blob/main/docs/hardware_esphome.md) |
| Input module for 4–20 mA (example) | [Waveshare](https://www.waveshare.com/wiki/Modbus_RTU_Analog_Input_8CH) |
| Bad copies of soil sensors | [atomic14](https://www.atomic14.com/esp32/sensors/capacitive-soil/) |
| Electricity prices | [TBS](https://www.tbsnews.net/bangladesh/energy/retail-power-tariff-hiked-tk152-amid-subsidy-cuts-1453181) |
| Net metering | [pv magazine 2025](https://www.pv-magazine.com/2025/09/10/bangladesh-revises-net-metering-rules-to-expand-solar/), [2026](https://www.pv-magazine.com/2026/09/02/bangladesh-introduces-0-086-kwh-tariff-for-net-metered-rooftop-solar/) |
| Compressed air leaks | [Compressed Air Challenge](https://www.compressedairchallenge.org/data/sites/1/media/library/factsheets2026/fact-sheet-7-compressed-air-system-leaks_updated2026.pdf) |
| CO₂ of electricity | [Our World in Data](https://ourworldindata.org/grapher/carbon-intensity-electricity?tab=line&country=~BGD) |
| Rice with less water (AWD) | [Rice Today](https://ricetoday.irri.org/?p=32436) |
| OEE in garments | [Apparel Resources](https://apparelresources.com/business-news/manufacturing/performance-measurement-tools-2-operations-quality/) |
| Personal data law | [official text](http://bdlaws.minlaw.gov.bd/act-1692.html), [BD Advocacy](https://bdadvocacy.com/guides/personal-data-protection-act-2026-compliance-bangladesh/) |
| E-waste rules | [Enviliance](https://enviliance.com/regions/south-asia/bd/report_2900) |
| EU Cyber Resilience Act | [European Commission](https://digital-strategy.ec.europa.eu/en/policies/cra-reporting) |
| Company, tax, licences | the list at the end of [Make it legal](../business/legal.md) |

> **বাংলা:** তথ্য বদলায়। সংখ্যাগুলো ডিসেম্বর ২০২৬ এ দেখা হয়েছে। বড় সিদ্ধান্তের আগে উৎসটি আবার খুলে দেখুন।
