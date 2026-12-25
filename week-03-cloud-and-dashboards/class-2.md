# Week 3, Class 2: Your own server, dashboard and alerts

[Back to Week 3](README.md) · Before: [Class 1](class-1.md)

**Today you will learn:**
- where a server can live
- how to start a full IoT server with one command
- how to make a dashboard that people really use
- how to send an alert to your phone

## 1. Where can the server live?

| Place | Good | Bad | Use it for |
|---|---|---|---|
| Your PC | free, fast to start | stops when the PC is off | learning |
| Small PC or Raspberry Pi at the site | works without internet | you must repair it | a farm or a factory |
| Rented server on the internet (VPS) | open from everywhere, always on | monthly cost, needs good security | many sites |
| Cloud service (AWS, Azure) | very big, little repair work | cost grows with data, difficult to learn | big companies |

Many factories say: "Our data must not leave the factory." Then a small PC inside the factory is the best answer.

> **বাংলা অনুবাদ**
>
> - **নিজের পিসি:** বিনামূল্যে, দ্রুত শুরু করা যায়, কিন্তু পিসি বন্ধ হলে সার্ভারও বন্ধ। শেখার জন্য ভালো।
> - **সাইটে ছোট পিসি বা Raspberry Pi:** ইন্টারনেট ছাড়াও চলে, কিন্তু ঠিকঠাক রাখার দায়িত্ব আপনার। খামার বা কারখানার জন্য ভালো।
> - **ভাড়া করা সার্ভার (VPS):** সব জায়গা থেকে খোলা যায়, সবসময় চালু, কিন্তু মাসিক খরচ আছে এবং ভালো নিরাপত্তা লাগে।
> - **ক্লাউড সার্ভিস (AWS, Azure):** অনেক বড় কাজের জন্য, কিন্তু ডেটার সাথে খরচ বাড়ে এবং শেখা কঠিন।
>
> অনেক কারখানা বলে: "আমাদের ডেটা বাইরে যাবে না।" তখন কারখানার ভিতরে একটি ছোট পিসিই সবচেয়ে ভালো সমাধান।

## 2. The five programs of our server

```mermaid
flowchart TD
    D[ESP32 devices] -->|MQTT| M[Mosquitto]
    M --> T[Telegraf]
    T --> I[(InfluxDB)]
    I --> G[Grafana]
    M --> N[Node-RED]
    N --> P[Alert on<br>your phone]
```

| Program | Job | Like |
|---|---|---|
| Mosquitto | MQTT broker | post office |
| Telegraf | takes messages to the database | delivery man |
| InfluxDB | keeps values with time | store room |
| Grafana | shows graphs | show room |
| Node-RED | checks rules, sends alerts | guard |

All five are free. Many companies use the same programs. So you learn real professional tools.

> **বাংলা অনুবাদ**
>
> আমাদের সার্ভারে পাঁচটি প্রোগ্রাম আছে:
>
> - **Mosquitto:** MQTT ব্রোকার, অর্থাৎ ডাকঘর।
> - **Telegraf:** মেসেজ ডেটাবেসে পৌঁছে দেয়, অর্থাৎ ডেলিভারি ম্যান।
> - **InfluxDB:** সময়সহ মান জমা রাখে, অর্থাৎ গুদাম।
> - **Grafana:** গ্রাফ দেখায়, অর্থাৎ শোরুম।
> - **Node-RED:** নিয়ম যাচাই করে অ্যালার্ট পাঠায়, অর্থাৎ পাহারাদার।
>
> পাঁচটিই বিনামূল্যের। অনেক কোম্পানি এগুলোই ব্যবহার করে। তাই আপনি আসল পেশাদার টুল শিখছেন।

## 3. Docker: programs in ready boxes

To install five programs by hand takes a day. **Docker** gives every program in a ready box, called a **container**. One file, `docker-compose.yml`, says which boxes we need. One command starts all of them.

Another big advantage: it works the same way on your PC, on a Raspberry Pi and on a rented server.

> **বাংলা অনুবাদ**
>
> হাতে হাতে পাঁচটি প্রোগ্রাম ইনস্টল করতে একদিন লেগে যায়। **Docker** প্রতিটি প্রোগ্রাম তৈরি বাক্সে দেয়, যাকে **কনটেইনার** বলে। `docker-compose.yml` ফাইলে লেখা থাকে কোন কোন বাক্স লাগবে। একটি কমান্ডেই সব চালু হয়।
>
> আরেকটি বড় সুবিধা: আপনার পিসি, Raspberry Pi বা ভাড়া করা সার্ভার, সব জায়গায় একইভাবে চলে।

### Lab 3.2: Start your server

1. Follow the [server guide](../server/README.md), steps 1 to 5. The first start needs internet and some minutes.
2. Start the fake devices (from the course folder). Use your own password from `settings.env`:

```powershell
python tools/device_simulator.py --password YOUR_PASSWORD
```

3. Open [http://localhost:3000](http://localhost:3000). Log in with your admin name and password.
4. Open **Dashboards > IoT Course - Overview**. After some seconds you see three devices.
5. Now connect your real board. In `secrets.h` of Lab 3.1 write the IP address of your PC, user `course` and your password. Set `SITE` back to `farm1`, and set `DEVICE` to `real01`.

**You should see:** a new line with the name `real01` in the graphs.

> **বাংলা অনুবাদ**
>
> ১. [সার্ভার গাইডের](../server/README.md) ১ থেকে ৫ নম্বর ধাপ করুন।  
> ২. নকল ডিভাইসগুলো চালু করুন। `settings.env` ফাইলে দেওয়া নিজের পাসওয়ার্ড ব্যবহার করুন।  
> ৩. ব্রাউজারে `localhost:3000` খুলে লগইন করুন।  
> ৪. **Dashboards > IoT Course - Overview** খুলুন। কয়েক সেকেন্ড পর তিনটি ডিভাইস দেখতে পাবেন।  
> ৫. এবার আসল বোর্ড যুক্ত করুন। Lab 3.1 এর `secrets.h` এ আপনার পিসির IP ঠিকানা, user `course` এবং পাসওয়ার্ড লিখুন। `DEVICE` এর নাম দিন `real01`।
>
> **ফলাফল:** গ্রাফে `real01` নামে নতুন একটি লাইন দেখা যাবে।

## 4. How a time series database thinks

InfluxDB keeps every value with a **time**. One point looks like this:

| Word | Example | Meaning |
|---|---|---|
| measurement | `telemetry` | the type of data |
| tag | `site=farm1`, `device=node01` | labels. You search with them |
| field | `temperature=28.5` | the value |
| time | `2026-12-25 10:30:00` | when it happened |

You ask questions in a language called **Flux**. This one asks: "What was the highest temperature of every device in the last 24 hours?"

```text
from(bucket: "iot")
  |> range(start: -24h)
  |> filter(fn: (r) => r._measurement == "telemetry" and r._field == "temperature")
  |> max()
```

Read `|>` as "then": take the bucket, **then** the last 24 hours, **then** only temperature, **then** the highest value.

**How much data?** 100 devices send one message every 10 seconds. That is 864,000 messages per day. Do you need this? For soil, one message every 15 minutes is enough. Our server deletes data after 90 days, so the disk does not become full.

> **বাংলা অনুবাদ**
>
> InfluxDB প্রতিটি মান **সময়সহ** রাখে।
>
> - **measurement:** ডেটার ধরন, যেমন `telemetry`।
> - **tag:** লেবেল, যা দিয়ে খোঁজা হয়, যেমন `site=farm1`।
> - **field:** আসল মান, যেমন `temperature=28.5`।
> - **time:** কখন ঘটেছে।
>
> **Flux** ভাষায় প্রশ্ন করা হয়। উপরের প্রশ্নটির অর্থ: "গত ২৪ ঘণ্টায় প্রতিটি ডিভাইসের সর্বোচ্চ তাপমাত্রা কত ছিল?" `|>` চিহ্নটিকে "তারপর" হিসেবে পড়ুন।
>
> **কত ডেটা?** ১০০টি ডিভাইস প্রতি ১০ সেকেন্ডে একটি মেসেজ পাঠালে দিনে ৮,৬৪,০০০ মেসেজ হয়। আসলেই কি এত দরকার? মাটির জন্য ১৫ মিনিটে একটিই যথেষ্ট। আমাদের সার্ভার ৯০ দিন পর পুরনো ডেটা মুছে ফেলে, তাই ডিস্ক ভরে যায় না।

## 5. A dashboard that people really use

Many dashboards are beautiful, but nobody opens them. A good dashboard answers three questions in 5 seconds:

1. **Is everything OK?** (big green or red numbers on top)
2. **What changed?** (graphs in the middle)
3. **What must I do?** (a clear message)

**Rules:**
- Put the most important number at the top left.
- Always write the **unit**: °C, %, kWh.
- Green = good, red = act now. Do not use 10 colors.
- Draw the limit as a line in the graph.
- Show the time of the last message. Old data is dangerous data.
- Ask the user: "Which decision do you make with this?" No decision? Delete the panel.

A machine operator needs one big number. A manager needs the numbers of this month. Make two different pages.

> **বাংলা অনুবাদ**
>
> অনেক ড্যাশবোর্ড দেখতে সুন্দর, কিন্তু কেউ খোলে না। ভালো ড্যাশবোর্ড ৫ সেকেন্ডে তিনটি প্রশ্নের উত্তর দেয়:
>
> ১. **সব ঠিক আছে?** (উপরে বড় সবুজ বা লাল সংখ্যা)  
> ২. **কী বদলেছে?** (মাঝে গ্রাফ)  
> ৩. **আমাকে কী করতে হবে?** (স্পষ্ট বার্তা)
>
> **নিয়ম:** সবচেয়ে জরুরি সংখ্যাটি উপরে বামে রাখুন। **একক** অবশ্যই লিখুন। সবুজ মানে ভালো, লাল মানে এখনই কাজ করুন। গ্রাফে সীমারেখা দেখান। শেষ মেসেজের সময় দেখান, কারণ পুরনো ডেটা বিপজ্জনক। ব্যবহারকারীকে জিজ্ঞেস করুন: "এটি দেখে আপনি কী সিদ্ধান্ত নেন?" কোনো সিদ্ধান্ত না থাকলে সেই প্যানেল মুছে ফেলুন।
>
> মেশিন অপারেটরের দরকার একটি বড় সংখ্যা। ম্যানেজারের দরকার পুরো মাসের হিসাব। তাই দুজনের জন্য দুটি আলাদা পাতা বানান।

**Practice: make your own panel**

1. In Grafana choose **Dashboards > New > New dashboard**. Add a visualization and choose **InfluxDB**.
2. Paste the Flux text from part 4.
3. On the right side choose **Stat**. In **Unit** choose Celsius.
4. Save.

> **বাংলা:** Grafana তে নতুন একটি ড্যাশবোর্ড বানিয়ে InfluxDB বাছাই করুন, ৪ নম্বর অংশের Flux লেখাটি বসান, ডান পাশে **Stat** বেছে একক হিসেবে Celsius দিন এবং Save করুন।

## 6. Alerts: tell a person only when it matters

If the phone rings 100 times a day, people turn it off. Then the real alarm is lost. This is called **alarm fatigue**.

**Rules for a good alert:**

1. **Only when a person must do something.** "Temperature is 31 °C" is not an alert.
2. **Say what, where and how much:** `ALERT farm1/node01: temperature is 65 C (limit 40 C)`.
3. **One message when it starts, one when it ends.** Not every 10 seconds.
4. **Use two limits.** Alarm at 40 °C. OK again at 38 °C. If you use only one limit, the alarm jumps ON and OFF at 39.9 and 40.1. This idea is called **hysteresis**.
5. **Also alert when a device is silent.** No data is not good data.

Our Node-RED flow follows all these rules. It watches: too hot, water tank empty, sensor problem, no water flow, an alarm from the device itself, device offline.

> **বাংলা অনুবাদ**
>
> ফোন যদি দিনে ১০০ বার বাজে, মানুষ সেটি বন্ধ করে দেয়। তখন আসল অ্যালার্মও হারিয়ে যায়। একে **অ্যালার্ম ফ্যাটিগ** বলে।
>
> **ভালো অ্যালার্টের নিয়ম:**  
> ১. **শুধু তখনই পাঠান যখন মানুষকে কিছু করতে হবে।**  
> ২. **কী, কোথায় ও কত** তা লিখুন।  
> ৩. **শুরু হলে একটি, শেষ হলে একটি** মেসেজ। প্রতি ১০ সেকেন্ডে নয়।  
> ৪. **দুটি সীমা ব্যবহার করুন।** ৪০ ডিগ্রিতে অ্যালার্ম, আর ৩৮ ডিগ্রিতে নামলে আবার ঠিক। একটি সীমা দিলে ৩৯.৯ ও ৪০.১ এর মাঝে অ্যালার্ম বারবার অন-অফ হবে। এই ধারণাকে **হিস্টেরেসিস** বলে।  
> ৫. **ডিভাইস চুপ হয়ে গেলেও অ্যালার্ট দিন।** ডেটা না আসা মানে সব ঠিক আছে, এমন নয়।
>
> আমাদের Node-RED ফ্লো এই সব নিয়ম মেনে চলে। এটি দেখে: বেশি গরম, ট্যাংক খালি, সেন্সরের সমস্যা, পানি না আসা, ডিভাইসের নিজের পাঠানো অ্যালার্ম, ডিভাইস অফলাইন।

### Lab 3.3: An alert on your phone

**Without Telegram first.** In MQTTX connect to `localhost`, port 1883, with your user and password. Subscribe to `iot/+/+/alert`. Then run:

```powershell
python tools/device_simulator.py --password YOUR_PASSWORD --spike 10
```

After 10 seconds `node01` becomes very hot. **You should see one alert, not many.**

**Now with Telegram:**

1. In Telegram, search for **@BotFather**. Send `/newbot`. Choose a name. BotFather gives you a **token**. The token is like a password.
2. Open your new bot. Press **Start** and send `hello`.
3. In a browser open `https://api.telegram.org/botYOUR_TOKEN/getUpdates`. Find `"chat":{"id":` and copy the number.
4. Write both in `server/settings.env`: `TELEGRAM_TOKEN=...` and `TELEGRAM_CHAT_ID=...`
5. Start the server again with the same command. Run the simulator with `--spike 10`.

Your phone shows the alert. To see the rules, open Node-RED at [http://localhost:1880](http://localhost:1880).

> **বাংলা অনুবাদ**
>
> **প্রথমে Telegram ছাড়া:** MQTTX দিয়ে `localhost` এ যুক্ত হয়ে `iot/+/+/alert` সাবস্ক্রাইব করুন। তারপর সিমুলেটর `--spike 10` দিয়ে চালান। ১০ সেকেন্ড পর `node01` খুব গরম হবে। **অনেকগুলো নয়, একটি অ্যালার্ট আসবে।**
>
> **এবার Telegram দিয়ে:**  
> ১. Telegram এ **@BotFather** খুঁজে `/newbot` পাঠান। নাম দিলে একটি **টোকেন** পাবেন। টোকেন পাসওয়ার্ডের মতো গোপন রাখুন।  
> ২. নতুন বটটি খুলে **Start** চাপুন এবং `hello` লিখে পাঠান।  
> ৩. ব্রাউজারে উপরের `getUpdates` লিংকটি খুলে `"chat":{"id":` এর পরের সংখ্যাটি কপি করুন।  
> ৪. `settings.env` ফাইলে টোকেন ও chat id লিখুন।  
> ৫. একই কমান্ডে সার্ভার আবার চালু করুন এবং সিমুলেটর চালান। ফোনে অ্যালার্ট আসবে।

## 7. The big cloud platforms

In job interviews you will hear AWS and Azure. The idea is the same. Only the names are different:

| Our server | AWS | Microsoft Azure |
|---|---|---|
| Mosquitto | AWS IoT Core | Azure IoT Hub |
| InfluxDB | Amazon Timestream | Azure Data Explorer |
| Node-RED | AWS Lambda and SNS | Azure Functions and Logic Apps |
| Grafana | Amazon Managed Grafana | Azure Managed Grafana |

If you understand our small server, you can learn a big cloud in some weeks. Start with a free account and set a **cost limit alarm** on the first day.

Other easy choices: **HiveMQ Cloud** (free MQTT broker for up to 100 devices), **ThingsBoard** (open source IoT platform).

> **বাংলা অনুবাদ**
>
> চাকরির ইন্টারভিউতে AWS ও Azure এর নাম শুনবেন। ধারণা একই, শুধু নাম আলাদা। আমাদের Mosquitto এর কাজ করে AWS IoT Core বা Azure IoT Hub। InfluxDB এর কাজ করে Amazon Timestream বা Azure Data Explorer।
>
> আমাদের ছোট সার্ভারটি বুঝলে কয়েক সপ্তাহে বড় ক্লাউডও শিখতে পারবেন। ফ্রি অ্যাকাউন্ট দিয়ে শুরু করুন এবং প্রথম দিনেই **খরচের সীমার অ্যালার্ম** চালু করুন।
>
> আরও সহজ বিকল্প: **HiveMQ Cloud** (১০০টি ডিভাইস পর্যন্ত বিনামূল্যের MQTT ব্রোকার) এবং **ThingsBoard** (ওপেন সোর্স IoT প্ল্যাটফর্ম)।

## 8. Edge or cloud: where should the decision be?

| Decision | Where | Why |
|---|---|---|
| Stop the pump when the tank is empty | in the device (edge) | must work without internet, in less than 1 second |
| Send an alert | server | needs the phone and the internet |
| Compare 12 months of energy | server or cloud | needs much data |
| Find a strange vibration | edge first, details in the cloud | too much raw data to send |

**Rule:** fast and safety decisions in the device. Slow and big decisions on the server.

> **বাংলা অনুবাদ**
>
> - ট্যাংক খালি হলে পাম্প বন্ধ করা: **ডিভাইসে (edge)**। কারণ ইন্টারনেট ছাড়াও ১ সেকেন্ডের মধ্যে কাজ করতে হবে।
> - অ্যালার্ট পাঠানো: **সার্ভারে**।
> - ১২ মাসের বিদ্যুতের তুলনা: **সার্ভার বা ক্লাউডে**, কারণ অনেক ডেটা লাগে।
> - অস্বাভাবিক কম্পন ধরা: আগে ডিভাইসে, বিস্তারিত ক্লাউডে।
>
> **নিয়ম:** দ্রুত ও নিরাপত্তার সিদ্ধান্ত ডিভাইসে। ধীর ও বড় সিদ্ধান্ত সার্ভারে।

## Quiz

1. Which program keeps the data? Which program shows the graphs?
2. In InfluxDB, is `device=node01` a tag or a field?
3. The alarm limit is 40 °C. Why is "OK again" at 38 °C and not at 39.9 °C?
4. The internet is off. Must the pump still stop when the tank is empty?
5. Why must you not show your Telegram token to other people?

<details>
<summary>Answers (উত্তর)</summary>

1. InfluxDB keeps it. Grafana shows it. (InfluxDB জমা রাখে, Grafana দেখায়।)
2. A tag. (ট্যাগ।)
3. So the alarm does not jump ON and OFF again and again. (যাতে অ্যালার্ম বারবার অন-অফ না হয়।)
4. Yes. So this rule must be in the device. (হ্যাঁ। তাই এই নিয়ম ডিভাইসের ভিতরে থাকতে হবে।)
5. Anybody with the token can control your bot. (টোকেন পেলে যে কেউ আপনার বট চালাতে পারবে।)
</details>

**Next:** [Week 4: Security](../week-04-security/README.md)
