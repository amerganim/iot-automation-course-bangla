# Week 1, Class 2: Digital sensors, HTTP, MQTT and actuators

[Back to Week 1](README.md) · Before: [Class 1](class-1.md)

**Today you will learn:**
- how small chips talk (I2C, SPI, UART, 1-Wire)
- how to send data with HTTP and with MQTT
- how to control real things (actuators and PWM)
- how to design an IoT solution with 5 questions

## 1. How small chips talk

Some sensors do not give a voltage. They send **numbers**. They already did the hard work inside. Two chips need the same "language" to talk.

| Language | Wires | How it works | Example |
|---|---|---|---|
| I2C | 2 (SDA, SCL) | Many sensors on 2 wires. Every sensor has an address | SHT31, MPU6050 |
| SPI | 4 | Very fast. Every chip has its own CS wire | LoRa, RFID, SD card |
| UART (serial) | 2 (TX, RX) | Two devices only. TX goes to RX | GPS, energy meter |
| 1-Wire | 1 | Slow and simple. Long cable is OK | DS18B20 |

The DHT22 uses its own simple one-wire language.

**I2C address:** think about a street. All houses are on one street. Every house has a number. The ESP32 calls the number `0x44`, and only the SHT31 answers.

> **বাংলা অনুবাদ**
>
> কিছু সেন্সর ভোল্টেজ দেয় না, সরাসরি **সংখ্যা** পাঠায়। কঠিন কাজটি সেন্সরের ভিতরেই হয়ে যায়। দুটি চিপের কথা বলতে একই "ভাষা" লাগে।
>
> - **I2C:** দুটি তারে (SDA, SCL) অনেক সেন্সর। প্রতিটির আলাদা ঠিকানা থাকে। যেমন SHT31।
> - **SPI:** ৪টি তার, খুব দ্রুত। প্রতিটি চিপের আলাদা CS তার লাগে। যেমন LoRa, RFID।
> - **UART (সিরিয়াল):** দুটি তার, মাত্র দুটি ডিভাইস। একটির TX অন্যটির RX এ যায়। যেমন GPS।
> - **1-Wire:** একটি ডেটা তার, ধীর কিন্তু সহজ, লম্বা তারেও চলে। যেমন DS18B20।
>
> **I2C ঠিকানা:** একটি রাস্তার কথা ভাবুন। সব বাড়ি একই রাস্তায়, কিন্তু প্রতিটির আলাদা নম্বর আছে। ESP32 যখন `0x44` নম্বরকে ডাকে, শুধু SHT31 উত্তর দেয়।

### Lab 1.5: Temperature and humidity

Choose A **or** B.

**A) SHT31.** More exact. Library: `Adafruit SHT31 Library`. Code: [w01_lab5_sht31_i2c.ino](code/w01_lab5_sht31_i2c/w01_lab5_sht31_i2c.ino)

![Wiring for SHT31](images/sht31.svg)

**B) DHT22.** Cheap and easy to buy. Library: `DHT sensor library` by Adafruit. Code: [w01_lab5_dht22.ino](code/w01_lab5_dht22/w01_lab5_dht22.ino)

![Wiring for DHT22](images/dht22.svg)

**Read the letters on your module.** The order of the three pins is not the same in every shop. If plus and minus are changed, the sensor gets hot and dies. Your DHT22 has four legs and no small board? Look at the side with the small openings. From left to right: 3V3, DATA, empty, GND. And put 10 kΩ between 3V3 and DATA.

To install a library: open **Tools > Manage Libraries**. Write the name. Press **Install**. If the IDE asks about other libraries, press **Install all**.

**You should see:** `Temperature: 28.4 C   Humidity: 65.2 %`

| Problem | What to check |
|---|---|
| `Nothing found` (SHT31) | SDA and SCL are in the wrong place, or GND is missing. Loose pins? [Solder them](../reference/soldering.md) first |
| Address `0x45`, not `0x44` | Change `0x44` to `0x45` in the program |
| `Reading failed` (DHT22) | Check the DATA wire. Wait 2 seconds between readings |

> **বাংলা অনুবাদ**
>
> A অথবা B যেকোনো একটি করুন। SHT31 বেশি নির্ভুল, DHT22 সস্তা ও সহজে পাওয়া যায়।
>
> **মডিউলের গায়ের লেখা পড়ুন।** তিনটি পিনের ক্রম সব দোকানে এক নয়। প্লাস ও মাইনাস উল্টে গেলে সেন্সর গরম হয়ে নষ্ট হয়। ছোট বোর্ড ছাড়া চার পায়ের DHT22 হলে ছোট ছোট খোপওয়ালা দিকটি সামনে রাখুন। বাম থেকে ডানে: 3V3, DATA, খালি, GND। আর 3V3 ও DATA এর মাঝে ১০ কিলোওহম দিন।
>
> লাইব্রেরি ইনস্টল করতে **Tools > Manage Libraries** খুলুন, নাম লিখুন, **Install** চাপুন। অন্য লাইব্রেরির কথা জিজ্ঞেস করলে **Install all** চাপুন।
>
> **সমস্যা হলে:** SHT31 না পেলে SDA, SCL ও GND তার দেখুন। পিন আলাদা থাকলে আগে [ঝালাই করুন](../reference/soldering.md)। ঠিকানা `0x45` হলে কোডে `0x44` বদলে দিন। DHT22 না পড়লে DATA তার দেখুন এবং প্রতি ২ সেকেন্ডে একবার পড়ুন।

## 2. Request and response: HTTP

HTTP works like a shop. You ask: "Do you have rice?" The shop answers: "Yes." No question, no answer.

- The one who asks is the **client** (your ESP32).
- The one who answers is the **server** (the cloud).

The server always sends a number back:

| Code | Meaning |
|---|---|
| 200 | OK |
| 400 | Your question has a mistake |
| 401 or 403 | You are not allowed. Check your key |
| 404 | This address does not exist |
| 429 | Too many questions. Slow down |
| 500 | The server has a problem |

**HTTPS** is HTTP with a lock. Nobody in the middle can read it. Always use HTTPS.

**The parts of a web address (URL).** Look at this example:

`https://api.thingspeak.com/update?api_key=ABC&field1=25`

| Part | Name | Meaning |
|---|---|---|
| `https://` | protocol | how we talk |
| `api.thingspeak.com` | host | which server |
| `/update` | path | which job on this server |
| `?api_key=ABC&field1=25` | parameters | extra information. `&` separates them |

> **বাংলা অনুবাদ**
>
> HTTP একটি দোকানের মতো কাজ করে। আপনি জিজ্ঞেস করেন "চাল আছে?" দোকানদার উত্তর দেন "আছে।" প্রশ্ন না করলে উত্তর নেই।
>
> - যে প্রশ্ন করে সে **ক্লায়েন্ট** (আপনার ESP32)।
> - যে উত্তর দেয় সে **সার্ভার** (ক্লাউড)।
>
> সার্ভার সবসময় একটি নম্বর ফেরত দেয়। ২০০ মানে ঠিক আছে। ৪০০ মানে প্রশ্নে ভুল। ৪০১ বা ৪০৩ মানে অনুমতি নেই, কী (key) দেখুন। ৪০৪ মানে ঠিকানা নেই। ৪২৯ মানে খুব বেশি প্রশ্ন করছেন। ৫০০ মানে সার্ভারের সমস্যা।
>
> **HTTPS** হলো তালা দেওয়া HTTP। মাঝখানের কেউ পড়তে পারে না। সবসময় HTTPS ব্যবহার করুন।
>
> **URL এর অংশ:** `https://` হলো কথা বলার নিয়ম, `api.thingspeak.com` হলো কোন সার্ভার, `/update` হলো সার্ভারের কোন কাজ, আর `?` এর পরের অংশে বাড়তি তথ্য থাকে। একাধিক তথ্য `&` দিয়ে আলাদা করা হয়।

### Lab 1.6: Send data to ThingSpeak

ThingSpeak is a free cloud for small tests. The free plan accepts one message every 15 seconds.

1. Make a free account at [thingspeak.com](https://thingspeak.com). Press **New Channel**. Turn on Field 1 and Field 2. Press **Save Channel**.
2. Open the **API Keys** tab. Copy the **Write API Key**.
3. Open the folder [w01_lab6_http_thingspeak](code/w01_lab6_http_thingspeak). Copy the file `secrets.example.h`. Give the copy the name `secrets.h`.
4. Write your Wi-Fi name, Wi-Fi password and key in `secrets.h`. Upload.

**You should see:** `HTTP code: 200   Entry number: 1`. After 20 seconds the number is 2. Your channel page shows a graph.

If the entry number is 0, you sent too fast, or the key is wrong.

**Important:** never show your key to other people. Do not upload `secrets.h` to GitHub.

> **বাংলা অনুবাদ**
>
> ThingSpeak ছোট পরীক্ষার জন্য বিনামূল্যের ক্লাউড। ফ্রি প্ল্যানে প্রতি ১৫ সেকেন্ডে একটি মেসেজ পাঠানো যায়।
>
> ১. অ্যাকাউন্ট খুলে **New Channel** চাপুন। Field 1 ও Field 2 চালু করে **Save Channel** চাপুন।  
> ২. **API Keys** ট্যাব থেকে **Write API Key** কপি করুন।  
> ৩. ল্যাবের ফোল্ডারে `secrets.example.h` ফাইলের একটি কপি বানিয়ে নাম দিন `secrets.h`।  
> ৪. সেখানে নিজের Wi-Fi এর নাম, পাসওয়ার্ড ও কী লিখে আপলোড করুন।
>
> **ফলাফল:** `HTTP code: 200   Entry number: 1`। Entry number 0 হলে হয় খুব দ্রুত পাঠিয়েছেন, না হয় কী ভুল।
>
> **গুরুত্বপূর্ণ:** কী কাউকে দেখাবেন না। `secrets.h` ফাইল GitHub এ আপলোড করবেন না।

## 3. Publish and subscribe: MQTT

MQTT works like a news channel.

- The **publisher** sends a message to a **topic**. Example topic: `farm1/pond2/temperature`.
- The **subscriber** listens to that topic.
- The **broker** stands in the middle. It gives every message to all people who listen.
- The data inside a message is the **payload**. Example: `28.5`.

The publisher does not know who is listening. One sensor can send to a phone, a dashboard and an alarm at the same time. Nothing changes in the sensor.

```mermaid
flowchart LR
    A[Pond sensor] -->|publish| B((Broker))
    B --> C[Dashboard]
    B --> D[Your phone]
    B --> E[Alarm]
```

> **বাংলা অনুবাদ**
>
> MQTT একটি খবরের চ্যানেলের মতো কাজ করে।
>
> - **পাবলিশার** একটি **টপিকে** মেসেজ পাঠায়। যেমন `farm1/pond2/temperature`।
> - **সাবস্ক্রাইবার** সেই টপিক শোনে।
> - **ব্রোকার** মাঝখানে থাকে। যারা শুনছে, সবাইকে মেসেজ পৌঁছে দেয়।
> - মেসেজের ভিতরের ডেটাকে **পেলোড (payload)** বলে। যেমন `28.5`।
>
> পাবলিশার জানে না কে শুনছে। একটি সেন্সর একসাথে ফোন, ড্যাশবোর্ড ও অ্যালার্মে মেসেজ পাঠাতে পারে। এর জন্য সেন্সরে কিছু বদলাতে হয় না।

### Lab 1.7: Control the LED from your phone

1. Install the library `PubSubClient` by Nick O'Leary.
2. Make `secrets.h` in the folder [w01_lab7_mqtt_hello](code/w01_lab7_mqtt_hello), like before. Upload [w01_lab7_mqtt_hello.ino](code/w01_lab7_mqtt_hello/w01_lab7_mqtt_hello.ino).
3. The Serial Monitor prints two topics. Copy them.
4. Install an MQTT app. On a PC use [MQTTX](https://mqttx.app). On a phone search for "MQTT client".
5. In the app, connect to host `broker.hivemq.com`, port `1883`.
6. Subscribe to the **data** topic. A new message comes every 10 seconds.
7. Publish the text `on` to the **led** topic. The LED turns on. Publish `off`. It turns off.

Your order went from your phone, through the internet, to your board. This is IoT.

**Warning:** this is a public test broker. Everybody can read your messages. In Week 3 you make your own broker.

> **বাংলা অনুবাদ**
>
> ১. `PubSubClient` লাইব্রেরি ইনস্টল করুন।  
> ২. আগের মতো `secrets.h` বানিয়ে কোড আপলোড করুন।  
> ৩. Serial Monitor এ দুটি টপিক দেখাবে, কপি করুন।  
> ৪. পিসিতে MQTTX অথবা ফোনে একটি "MQTT client" অ্যাপ ইনস্টল করুন।  
> ৫. অ্যাপে host `broker.hivemq.com` এবং port `1883` দিয়ে কানেক্ট করুন।  
> ৬. **data** টপিকে সাবস্ক্রাইব করুন। প্রতি ১০ সেকেন্ডে মেসেজ আসবে।  
> ৭. **led** টপিকে `on` লিখে পাঠান, LED জ্বলবে। `off` পাঠালে নিভবে।
>
> আপনার নির্দেশ ফোন থেকে ইন্টারনেট হয়ে বোর্ডে পৌঁছাল। এটাই IoT।
>
> **সতর্কতা:** এটি সবার জন্য খোলা পরীক্ষার ব্রোকার। সবাই আপনার মেসেজ পড়তে পারে। Week 3 এ নিজের ব্রোকার বানাবেন।

## 4. HTTP or MQTT?

| Question | HTTP | MQTT |
|---|---|---|
| Who starts? | Always the client | Both sides can send any time |
| Connection | New for every message | Stays open |
| Size of a message | Bigger | Very small |
| Can the device take orders quickly? | No, it must ask again and again | Yes, in less than a second |
| Best for | Web pages, weather data, file download | Sensors, control, many devices |

**Simple rule:** a device that talks often or takes orders uses MQTT. A device that asks something once an hour can use HTTP.

> **বাংলা অনুবাদ**
>
> - **HTTP:** সবসময় ক্লায়েন্ট আগে প্রশ্ন করে, প্রতিবার নতুন সংযোগ লাগে, মেসেজ বড়। ওয়েব পেজ, আবহাওয়ার তথ্য, ফাইল ডাউনলোডের জন্য ভালো।
> - **MQTT:** সংযোগ খোলা থাকে, দুই পক্ষই যেকোনো সময় পাঠাতে পারে, মেসেজ খুব ছোট। সেন্সর, নিয়ন্ত্রণ ও অনেক ডিভাইসের জন্য ভালো।
>
> **সহজ নিয়ম:** যে ডিভাইস ঘন ঘন কথা বলে বা নির্দেশ নেয়, সেখানে MQTT। যে ঘণ্টায় একবার কিছু জিজ্ঞেস করে, সেখানে HTTP।

## 5. Networks inside a factory

You will hear these names in factories. You do not need to learn all of them now. Just know what they are for.

| Name | Used for |
|---|---|
| Modbus RTU | Sensors and meters on an RS-485 cable (Week 2) |
| Modbus TCP | The same Modbus over Ethernet (Week 7) |
| PROFINET | Siemens PLCs, drives and remote I/O |
| EtherCAT | Very fast motion: robots, CNC, servo motors |
| OPC UA | Safe data exchange between PLC, SCADA and computers (Week 7) |
| IEC 61850 | Electrical substations |

These are different languages. You cannot mix them directly. A **gateway** can translate from one language to another. Making such gateways is a good business.

> **বাংলা অনুবাদ**
>
> কারখানায় এই নামগুলো শুনবেন। এখনই সব শিখতে হবে না, শুধু কোনটি কী কাজে লাগে জেনে রাখুন।
>
> - **Modbus RTU:** RS-485 তারে সেন্সর ও মিটার (Week 2)।
> - **Modbus TCP:** একই Modbus, কিন্তু ইথারনেটে (Week 7)।
> - **PROFINET:** সিমেন্স PLC ও ড্রাইভ।
> - **EtherCAT:** খুব দ্রুত গতির কাজ, যেমন রোবট, CNC, সার্ভো মোটর।
> - **OPC UA:** PLC, SCADA ও কম্পিউটারের মধ্যে নিরাপদ ডেটা আদান-প্রদান (Week 7)।
> - **IEC 61850:** বৈদ্যুতিক সাবস্টেশন।
>
> এগুলো আলাদা আলাদা ভাষা, সরাসরি মেশানো যায় না। **গেটওয়ে** এক ভাষা থেকে অন্য ভাষায় অনুবাদ করে। এমন গেটওয়ে বানানো একটি ভালো ব্যবসা।

## 6. Actuators: make something happen

A sensor tells. An actuator does.

| Actuator | How the controller talks to it |
|---|---|
| Lamp, pump, solenoid valve | ON/OFF through a **relay** or MOSFET |
| DC fan, DC motor speed, heater power | **PWM** through a MOSFET |
| AC motor speed | 0–10 V, 4–20 mA or Modbus to a **VFD** (motor drive) |
| Valve that opens 0 to 100% | 0–10 V or 4–20 mA |

An ESP32 pin gives only about 20 milliamps. It can light a small LED. It can **never** drive a motor or a pump directly.

**PWM** means very fast ON and OFF. ON for 25% of the time = 25% power. Your eye sees only the average, so the LED looks dim.

> **বাংলা অনুবাদ**
>
> সেন্সর খবর দেয়, অ্যাকচুয়েটর কাজ করে।
>
> - বাতি, পাম্প, সলিনয়েড ভালভ: **রিলে** বা মসফেট দিয়ে ON/OFF।
> - DC ফ্যান বা DC মোটরের গতি, হিটারের ক্ষমতা: মসফেটের মাধ্যমে **PWM**।
> - AC মোটরের গতি: **VFD** (মোটর ড্রাইভ) কে ০–১০ ভোল্ট, ৪–২০ mA বা Modbus দিয়ে নির্দেশ।
> - ০ থেকে ১০০% খোলে এমন ভালভ: ০–১০ ভোল্ট বা ৪–২০ mA।
>
> ESP32 এর পিন মাত্র প্রায় ২০ মিলিঅ্যাম্পিয়ার দিতে পারে। এটি ছোট LED জ্বালাতে পারে, কিন্তু মোটর বা পাম্প **কখনোই** সরাসরি চালাতে পারে না।
>
> **PWM** মানে খুব দ্রুত ON ও OFF করা। ২৫% সময় ON থাকলে ২৫% ক্ষমতা পাওয়া যায়। চোখ শুধু গড়টা দেখে, তাই LED কম উজ্জ্বল লাগে।

### Lab 1.8: Control brightness with a knob

![Wiring for the PWM lab](images/pwm.svg)

Upload [w01_lab8_pwm_dimmer.ino](code/w01_lab8_pwm_dimmer/w01_lab8_pwm_dimmer.ino). Turn the knob. The light becomes stronger or weaker.

**You should see:** `Knob: 1550 mV   Power:  50 %`

This is a real control system: input (knob), decision (program), output (LED).

> **বাংলা:** নব ঘোরালে LED এর আলো বাড়ে বা কমে। এটি একটি পূর্ণ নিয়ন্ত্রণ ব্যবস্থা: ইনপুট (নব), সিদ্ধান্ত (প্রোগ্রাম), আউটপুট (LED)।

## 7. Design an IoT solution with 5 questions

Never start with a sensor. Start with the problem. Ask these 5 questions:

1. **What is the problem?** Who loses money or time?
2. **What must we measure?** How often?
3. **What decision do we make** with this number?
4. **What must happen when something goes wrong?**
5. **How much money does it save?** Is that more than the cost?

**Example 1: fish pond.** At night the oxygen in the water goes down. Fish can die before morning. We measure dissolved oxygen every 5 minutes. Below the limit, we turn on the aerator and send an alarm. One night without dead fish can pay for the system.

**Example 2: compressed air in a factory.** Pipes have small leaks. Nobody hears them, but the compressor works all night. We put a flow meter in the main pipe. At night no machine works, so the flow must be zero. If it is not zero, there is a leak. Every leak we repair saves electricity.

> **বাংলা অনুবাদ**
>
> কখনো সেন্সর দিয়ে শুরু করবেন না। সমস্যা দিয়ে শুরু করুন। এই ৫টি প্রশ্ন করুন:
>
> ১. **সমস্যাটি কী?** কার টাকা বা সময় নষ্ট হচ্ছে?  
> ২. **কী মাপতে হবে?** কতক্ষণ পর পর?  
> ৩. এই সংখ্যা দিয়ে **কী সিদ্ধান্ত** নেব?  
> ৪. **কিছু ভুল হলে কী ঘটতে হবে?**  
> ৫. **কত টাকা বাঁচবে?** তা কি খরচের চেয়ে বেশি?
>
> **উদাহরণ ১: মাছের পুকুর।** রাতে পানির অক্সিজেন কমে যায়। ভোরের আগেই মাছ মারা যেতে পারে। আমরা প্রতি ৫ মিনিটে দ্রবীভূত অক্সিজেন মাপি। সীমার নিচে নামলে এয়ারেটর চালু করি ও অ্যালার্ম পাঠাই। এক রাতে মাছ বাঁচলেই সিস্টেমের খরচ উঠে আসতে পারে।
>
> **উদাহরণ ২: কারখানার কম্প্রেসড এয়ার।** পাইপে ছোট ছোট লিক থাকে। কেউ টের পায় না, কিন্তু কম্প্রেসর সারা রাত চলে। মূল পাইপে একটি ফ্লো মিটার বসাই। রাতে কোনো মেশিন চলে না, তাই ফ্লো শূন্য হওয়ার কথা। শূন্য না হলে বুঝব লিক আছে। প্রতিটি লিক সারালে বিদ্যুৎ বাঁচে।

## Quiz

1. Two sensors are on the same I2C wires. How does the ESP32 choose one?
2. The server answers with code 401. What do you check first?
3. In MQTT, who gives the messages to the listeners?
4. Can an ESP32 pin drive a 12 V pump directly?
5. What is the first question before you buy a sensor?

<details>
<summary>Answers (উত্তর)</summary>

1. By the address. (ঠিকানা দিয়ে।)
2. The key or password. (কী বা পাসওয়ার্ড।)
3. The broker. (ব্রোকার।)
4. No. Use a relay or a MOSFET and a separate power supply. (না। রিলে বা মসফেট এবং আলাদা পাওয়ার সাপ্লাই লাগবে।)
5. What is the problem? (সমস্যাটি কী?)
</details>

**Next:** [Week 2: Wireless and networks](../week-02-wireless-and-networks/README.md)
