# Reference: pins, formulas, commands and sources

[Course home](../README.md) · [Word list English and Bangla](word-list.md) · [Server guide](../server/README.md)

> **বাংলা:** দ্রুত দেখার পাতা: পিন, সূত্র, কমান্ড ও তথ্যের উৎস। ছাপিয়ে টেবিলের পাশে রাখুন। শব্দের অর্থের জন্য [শব্দতালিকা](word-list.md) দেখুন।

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
| 40 / 41 | relay 1 / relay 2 |
| 42 | buzzer |

Do not use: 0, 3, 45, 46 (start of the board), 19, 20 (USB), 26 to 37 (memory), 43, 44 (serial port).

> **বাংলা:** এই কোর্সে কোন পিন কী কাজে লাগে। ০, ৩, ৪৫, ৪৬, ১৯, ২০, ২৬ থেকে ৩৭, ৪৩ ও ৪৪ ব্যবহার করবেন না।

## Formulas

| What | Formula | Example |
|---|---|---|
| Ohm's law | V = I × R | 20 mA × 120 Ω = 2.4 V |
| Power | W = V × A | 12 V × 2 A = 24 W |
| Energy | kWh = kW × hours | 0.5 kW × 10 h = 5 kWh |
| 4–20 mA | value = low + (mA − 4) ÷ 16 × (high − low) | 8 mA, 0 to 100 °C → 25 °C |
| Battery life | hours = mAh ÷ mA | 2,000 ÷ 0.5 = 4,000 h |
| OEE | availability × performance × quality | 0.90 × 0.80 × 0.98 = 71% |
| Fan or pump with VFD | power goes with speed³ | 80% speed → 51% power |
| Payback | cost ÷ (saving − support) per month | 30,000 ÷ 4,000 = 7.5 months |

> **বাংলা:** সবচেয়ে বেশি ব্যবহৃত সূত্র ও উদাহরণ। প্রতিটি সূত্র একবার নিজের সংখ্যা দিয়ে হিসাব করে দেখুন।

## MQTT topics

`iot/<site>/<device>/` + `telemetry` (live values), `history` (values with time), `status` (online or offline), `state` (outputs), `cmd` (orders), `alert`, `health`.

> **বাংলা:** টপিকের নিয়ম: সাইট, ডিভাইস, তারপর মেসেজের ধরন। নির্দেশ পাঠাতে `cmd`, মান দেখতে `telemetry`।

## Where the numbers come from

Facts change. Numbers were checked in December 2026. Prices are from Bangladeshi shop pages.

| Topic | Source |
|---|---|
| Electricity prices | [TBS](https://www.tbsnews.net/bangladesh/energy/retail-power-tariff-hiked-tk152-amid-subsidy-cuts-1453181) |
| Net metering | [pv magazine 2025](https://www.pv-magazine.com/2025/09/10/bangladesh-revises-net-metering-rules-to-expand-solar/), [2026](https://www.pv-magazine.com/2026/09/02/bangladesh-introduces-0-086-kwh-tariff-for-net-metered-rooftop-solar/) |
| Compressed air leaks | [Compressed Air Challenge](https://www.compressedairchallenge.org/data/sites/1/media/library/factsheets2026/fact-sheet-7-compressed-air-system-leaks_updated2026.pdf) |
| CO₂ of electricity | [Our World in Data](https://ourworldindata.org/grapher/carbon-intensity-electricity?tab=line&country=~BGD) |
| Rice with less water (AWD) | [Rice Today](https://ricetoday.irri.org/?p=32436) |
| OEE in garments | [Apparel Resources](https://apparelresources.com/business-news/manufacturing/performance-measurement-tools-2-operations-quality/) |
| Personal data law | [BD Advocacy](https://bdadvocacy.com/guides/personal-data-protection-act-2026-compliance-bangladesh/) |
| E-waste rules | [Enviliance](https://enviliance.com/regions/south-asia/bd/report_2900) |
| EU Cyber Resilience Act | [European Commission](https://digital-strategy.ec.europa.eu/en/policies/cra-reporting) |
| Company, tax, licences | the list at the end of [Make it legal](../business/legal.md) |

> **বাংলা:** তথ্য বদলায়। সংখ্যাগুলো ডিসেম্বর ২০২৬ এ দেখা হয়েছে। বড় সিদ্ধান্তের আগে উৎসটি আবার খুলে দেখুন।
