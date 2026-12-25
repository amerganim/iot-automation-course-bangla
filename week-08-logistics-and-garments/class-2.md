# Week 8, Class 2: Cold chain, trucks and warehouse

[Back to Week 8](README.md) · Before: [Class 1](class-1.md)

**Today you will learn:**
- how to protect food and medicine with a good logger
- how to save data when the network is gone
- how to test a temperature sensor with ice
- how to track a truck, and which license you need
- how to keep records that an auditor trusts

## 1. The cold chain

A **chain** is only as strong as its weakest link. Fish can be cold in the factory and cold in the shop. If the truck was warm for three hours, the fish is bad. And nobody sees it.

| Product | Typical temperature |
|---|---|
| Many vaccines, insulin in stock | 2 to 8 °C |
| Fresh milk, meat, vegetables | about 0 to 5 °C (depends on the product) |
| Frozen fish, ice cream | −18 °C or colder |

(Always use the numbers from the maker of the product.)

**Freezing is also dangerous.** Many vaccines die when they freeze **one time**. So we need two limits: too warm **and** too cold.

**Do not make an alarm for every open door.** Our rule: the temperature must be bad for **5 minutes without a break**. Then the buzzer starts.

> **বাংলা অনুবাদ**
>
> **শিকল** ততটাই শক্ত, যতটা তার সবচেয়ে দুর্বল কড়ি। মাছ কারখানায় ঠান্ডা, দোকানেও ঠান্ডা। কিন্তু ট্রাক তিন ঘণ্টা গরম থাকলে মাছ নষ্ট, অথচ কেউ জানে না।
>
> - অনেক টিকা ও মজুদ ইনসুলিন: ২ থেকে ৮ ডিগ্রি।
> - তাজা দুধ, মাংস, সবজি: প্রায় ০ থেকে ৫ ডিগ্রি (পণ্যভেদে আলাদা)।
> - হিমায়িত মাছ, আইসক্রিম: −১৮ ডিগ্রি বা আরও কম।
>
> (সবসময় পণ্যের নির্মাতার দেওয়া সংখ্যা ব্যবহার করুন।)
>
> **জমে যাওয়াও বিপজ্জনক।** অনেক টিকা **একবার** জমলেই নষ্ট। তাই দুটি সীমা দরকার: বেশি গরম **এবং** বেশি ঠান্ডা।
>
> **দরজা খুললেই অ্যালার্ম দেবেন না।** আমাদের নিয়ম: তাপমাত্রা **টানা ৫ মিনিট** খারাপ থাকলে তবেই বাজার (buzzer) বাজবে।

## 2. Never lose data: store and forward

The network in a truck or a factory is never perfect. A cheap logger sends a value, and if the network is off, the value is gone. In the graph you see a **hole**. An auditor asks: "What happened between 2:10 and 2:45?" You have no answer.

A professional logger works like a careful person with a notebook:

```mermaid
flowchart TD
    A[Measure] --> B[Write to flash<br>with date and time]
    B --> C{Network OK?}
    C -->|no| A
    C -->|yes| D[Send the oldest first]
    D --> E{Broker says:<br>I have it?}
    E -->|yes| F[Delete it from flash]
    E -->|no| A
```

**Three details make it professional:**

1. **The time is inside the message.** The server must save the time of the *measurement*, not the time of *arrival*. Our topic `history` does this with the field `ts`.
2. **QoS 1.** The board deletes a message only after the broker says "I have it".
3. **A clock.** After a restart without internet the ESP32 does not know the time. For a real product add a clock chip with a battery (**DS3231**).

> **বাংলা অনুবাদ**
>
> ট্রাকে বা কারখানায় নেটওয়ার্ক কখনো নিখুঁত হয় না। সস্তা লগার মান পাঠায়, নেটওয়ার্ক না থাকলে তা হারিয়ে যায়। গ্রাফে একটি **ফাঁক** দেখা যায়। অডিটর জিজ্ঞেস করেন: "২:১০ থেকে ২:৪৫ এর মধ্যে কী হয়েছিল?" আপনার কাছে উত্তর নেই।
>
> পেশাদার লগার নোটবুকওয়ালা সতর্ক মানুষের মতো: আগে তারিখ ও সময়সহ ফ্ল্যাশে লেখে, তারপর নেটওয়ার্ক থাকলে সবচেয়ে পুরনোটি আগে পাঠায়, আর ব্রোকার "পেয়েছি" বললে তবেই মোছে।
>
> **তিনটি বিষয় এটিকে পেশাদার করে:**  
> ১. **মেসেজের ভিতরে সময় থাকে।** সার্ভার পৌঁছানোর সময় নয়, *মাপার* সময় জমা রাখে।  
> ২. **QoS 1।** ব্রোকার "পেয়েছি" বলার পরেই বোর্ড মেসেজ মোছে।  
> ৩. **ঘড়ি।** ইন্টারনেট ছাড়া রিস্টার্ট হলে ESP32 সময় জানে না। আসল পণ্যে ব্যাটারিসহ ঘড়ির চিপ (**DS3231**) দিন।

### Lab 8.2: The logger that never forgets

![Wiring for DS18B20](images/ds18b20.svg)

1. Install the libraries `ArduinoMqttClient`, `ArduinoJson`, `OneWire` and `DallasTemperature`.
2. Connect the sensor: red to 3V3, black to GND, yellow to **GPIO 6**. A **4.7 kΩ** resistor goes between yellow and 3V3. (No sensor? Write `PRACTICE = true` in the program. Then it makes a value near 4 °C.)
3. Your server from Week 3 must run. Make `secrets.h` in the folder [w08_lab2_cold_chain_logger](code/w08_lab2_cold_chain_logger).
4. In the menu choose **Tools > Partition Scheme** with SPIFFS (the default is fine). Upload [w08_lab2_cold_chain_logger.ino](code/w08_lab2_cold_chain_logger/w08_lab2_cold_chain_logger.ino).

**You should see** every 10 seconds:

```text
Saved {"ts":1798185600,"temperature":4.31,"sensor_ok":1,"alarm":0}  waiting: 1
Server has 1 more. Waiting: 0
```

5. **The important test.** Stop the broker for 5 minutes. Run this in the `server` folder:

```powershell
docker compose --env-file settings.env stop mosquitto
```

Watch the number `waiting` grow: 5, 10, 20, 30. Now press the **RST** button on the board. The messages are still there! Then start the broker again:

```powershell
docker compose --env-file settings.env start mosquitto
```

The board sends all old messages. Open Grafana: **the line has no hole.**

6. **Break the sensor.** Pull out the yellow wire. The program writes `SENSOR FAULT` and sends `"sensor_ok":0` without a temperature. After 5 minutes the buzzer starts.

Your alert from [Lab 3.3](../week-03-cloud-and-dashboards/class-2.md) works here too. The phone gets `sensor does not work` at once, and after 5 minutes `the device sends an alarm`.

**Never hide a fault.** Think about the opposite: in a real cold room the cable breaks, and the screen shows a nice 4 °C for three weeks. So a practice value must never start by itself. You must switch it on with your own hand.

> **বাংলা অনুবাদ**
>
> ১. চারটি লাইব্রেরি ইনস্টল করুন।  
> ২. সেন্সরের লাল → 3V3, কালো → GND, হলুদ → **GPIO 6**। হলুদ ও 3V3 এর মাঝে **৪.৭ কিলোওহম** রেজিস্টর। সেন্সর না থাকলে প্রোগ্রামে `PRACTICE = true` লিখুন, তখন এটি ৪ ডিগ্রির কাছাকাছি মান তৈরি করবে।  
> ৩. Week 3 এর সার্ভার চালু রাখুন এবং `secrets.h` বানান।  
> ৪. আপলোড করুন।  
> ৫. **আসল পরীক্ষা:** ৫ মিনিটের জন্য ব্রোকার বন্ধ করুন। `waiting` সংখ্যা বাড়তে থাকবে। এবার বোর্ডের **RST** চাপুন, মেসেজগুলো তবুও থাকবে! ব্রোকার আবার চালু করলে বোর্ড সব পুরনো মেসেজ পাঠাবে। Grafana তে দেখুন: **রেখায় কোনো ফাঁক নেই।**  
> ৬. **সেন্সর নষ্ট করে দেখুন:** হলুদ তারটি খুলে ফেলুন। প্রোগ্রাম `SENSOR FAULT` লিখবে এবং তাপমাত্রা ছাড়া শুধু `"sensor_ok":0` পাঠাবে। ৫ মিনিট পর বাজার (buzzer) বাজবে। Lab 3.3 এর অ্যালার্ট এখানেও কাজ করে: ফোনে সাথে সাথে `sensor does not work` আসবে, আর ৫ মিনিট পর `the device sends an alarm`।
>
> **সমস্যা কখনো লুকাবেন না।** উল্টোটা ভাবুন: আসল কোল্ড স্টোরেজে তার ছিঁড়ে গেছে, অথচ পর্দায় তিন সপ্তাহ ধরে সুন্দর ৪ ডিগ্রি দেখাচ্ছে। তাই অনুশীলনের মান কখনো নিজে নিজে চালু হবে না, আপনাকে নিজের হাতে চালু করতে হবে।

## 3. Can you trust the sensor? The ice test

The DS18B20 has an error of up to ±0.5 °C. For fish this is fine. For vaccines you need a better sensor with a **calibration certificate**.

You can check every sensor at home:

1. Fill a glass with crushed ice. Add clean cold water until the holes between the ice are full. Stir.
2. Put the sensor in the **middle**. It must not touch the glass.
3. Wait 5 minutes. Pure melting ice is **0.0 °C**.
4. The sensor shows 0.4? Then subtract 0.4 in the program. Write the date and the correction on a label.

Do this once a year for every customer. This is a service that you can sell. For medicine and export, a certified laboratory must do it.

> **বাংলা অনুবাদ**
>
> DS18B20 এর ভুল ±০.৫ ডিগ্রি পর্যন্ত হতে পারে। মাছের জন্য ঠিক আছে। টিকার জন্য **ক্যালিব্রেশন সার্টিফিকেটসহ** আরও ভালো সেন্সর লাগে।
>
> বাসায় পরীক্ষা করুন:  
> ১. একটি গ্লাস বরফকুচি দিয়ে ভরুন, ফাঁকগুলো ভরা পর্যন্ত পরিষ্কার ঠান্ডা পানি দিন, নাড়ুন।  
> ২. সেন্সর **মাঝখানে** রাখুন, গ্লাসে যেন না লাগে।  
> ৩. ৫ মিনিট অপেক্ষা করুন। গলতে থাকা বিশুদ্ধ বরফ ঠিক **০.০ ডিগ্রি**।  
> ৪. সেন্সর ০.৪ দেখালে প্রোগ্রামে ০.৪ বিয়োগ করুন। তারিখ ও সংশোধন লেবেলে লিখে রাখুন।
>
> প্রতি বছর একবার প্রতিটি গ্রাহকের জন্য এটি করুন। এটিও একটি সার্ভিস, যা বিক্রি করা যায়। ওষুধ ও রপ্তানির ক্ষেত্রে সার্টিফাইড ল্যাবরেটরি দিয়ে করাতে হবে।

## 4. Track a truck

A GPS module listens to satellites and calculates its place, usually 3 to 10 meters exact. It does not send anything. To send the place to a server you need a mobile network (4G) module or a phone.

**Geofence:** a circle on the map. The truck comes in: event "arrived". It goes out: event "left". The office does not have to call the driver.

GPS jumps some meters all the time. At the border of the circle this makes false events: in, out, in, out. So we use a **margin of 20 m**. This is hysteresis again, the same idea as the pump in Week 6!

### Lab 8.4: GPS with geofence

![Wiring for GPS](images/gps.svg)

1. Install the library `TinyGPSPlus`.
2. GPS TX goes to **GPIO 18**, GPS RX to **GPIO 17**.
3. In [w08_lab4_gps_geofence.ino](code/w08_lab4_gps_geofence/w08_lab4_gps_geofence.ino) write the place of your home in the line `Geofence warehouse(...)`. The last number is the radius in meters.
4. Go outside with a power bank and a laptop. The first time it can take some minutes to find satellites.

**You should see** `Searching for satellites... (3 found)` and then lines like:

```text
23.875912, 90.379488  speed 0 km/h  distance 2 m  INSIDE
```

5. Walk 200 m away. You see `>>> The truck left.` Come back: `>>> The truck arrived.`

**A cold truck** = Lab 8.2 + Lab 8.4 + a 4G module. Now you can answer the question: "The fish got warm. Where, when, and for how long?"

> **বাংলা অনুবাদ**
>
> GPS মডিউল স্যাটেলাইটের সংকেত শুনে নিজের অবস্থান হিসাব করে, সাধারণত ৩ থেকে ১০ মিটার নির্ভুল। এটি কিছু পাঠায় না। সার্ভারে পাঠাতে 4G মডিউল বা ফোন লাগে।
>
> **জিওফেন্স:** ম্যাপে একটি বৃত্ত। ট্রাক ঢুকলে "arrived", বের হলে "left"। অফিসকে আর ড্রাইভারকে ফোন করতে হয় না।
>
> GPS সবসময় কয়েক মিটার নড়াচড়া করে। বৃত্তের সীমানায় বারবার ঢোকা-বের হওয়া দেখাতে পারে। তাই **২০ মিটার মার্জিন** রাখি। এটিও হিস্টেরেসিস, Week 6 এর পাম্পের মতোই!
>
> **ল্যাব:** GPS TX → GPIO 18, GPS RX → GPIO 17। কোডে নিজের বাসার অবস্থান লিখুন। পাওয়ার ব্যাংক ও ল্যাপটপ নিয়ে বাইরে যান। প্রথমবার স্যাটেলাইট পেতে কয়েক মিনিট লাগতে পারে। ২০০ মিটার দূরে গেলে "left" এবং ফিরে এলে "arrived" দেখাবে।
>
> **ঠান্ডা ট্রাক** = Lab 8.2 + Lab 8.4 + 4G মডিউল। তখন উত্তর দিতে পারবেন: "মাছ কোথায়, কখন, কতক্ষণ গরম ছিল?"

**Law:** in Bangladesh a company that sells vehicle tracking as a service needs a **Vehicle Tracking Service (VTS) license from BTRC**. BTRC has already closed the servers of companies without a license. To learn, or to work together with a licensed company, is fine. Also tell the drivers that the truck is tracked.

> **বাংলা:** বাংলাদেশে গাড়ি ট্র্যাকিং সেবা বিক্রি করতে **BTRC এর Vehicle Tracking Service (VTS) লাইসেন্স** লাগে। লাইসেন্স ছাড়া চলা কোম্পানির সার্ভার BTRC বন্ধ করে দিয়েছে। শেখা বা লাইসেন্সধারী কোম্পানির সাথে মিলে কাজ করায় সমস্যা নেই। আর ড্রাইভারকে অবশ্যই জানান যে গাড়িটি ট্র্যাক করা হচ্ছে।

## 5. A smart warehouse

A warehouse has three questions: **What do I have? Where is it? What must go out first?**

1. **Give every place an address.** `A-03-2` = row A, rack 3, level 2. Print a QR code for every place. This costs almost nothing and helps more than any robot.
2. **Scan two things at every move:** the product and the place. Now the computer knows where everything is.
3. **Choose what goes out first:**
   - **FIFO** (First In, First Out): the oldest stock first. Good for fabric.
   - **FEFO** (First Expired, First Out): the nearest expiry date first. Must for food and medicine.
4. **Count a little every day.** Count 20 places per day, and not everything once a year.

A phone and a free app can do steps 1 to 4. RFID and robots come later. Start with order, then add technology.

> **বাংলা অনুবাদ**
>
> গুদামের তিনটি প্রশ্ন: **কী আছে? কোথায় আছে? কোনটি আগে বের হবে?**  
> ১. **প্রতিটি জায়গার ঠিকানা দিন।** `A-03-2` = সারি A, র‍্যাক ৩, তাক ২। প্রতিটি জায়গায় QR কোড লাগান। খরচ প্রায় শূন্য, কিন্তু যেকোনো রোবটের চেয়ে বেশি কাজে লাগে।  
> ২. **প্রতিবার মাল সরালে দুটি জিনিস স্ক্যান করুন:** পণ্য ও জায়গা।  
> ৩. **কোনটি আগে যাবে ঠিক করুন:** **FIFO** = আগে এসেছে, আগে যাবে (কাপড়ের জন্য)। **FEFO** = যার মেয়াদ আগে শেষ, সেটি আগে যাবে (খাবার ও ওষুধের জন্য জরুরি)।  
> ৪. **প্রতিদিন একটু করে গুনুন।** বছরে একবার সব না গুনে দিনে ২০টি জায়গা গুনুন।
>
> একটি ফোন ও ফ্রি অ্যাপেই এই চার ধাপ করা যায়। RFID ও রোবট পরে আসবে। আগে শৃঙ্খলা, তারপর প্রযুক্তি।

## 6. Records that an auditor trusts

Buyers from Europe and America send auditors. They ask for **proof**, not for words.

**A good record has:**
1. **Who, what, when, where.** Every time.
2. **No erasing.** A mistake is corrected with a **new** line: "corrected by, reason". The old line stays.
3. **The same clock everywhere.** Save the time in UTC, show it in local time.
4. **A backup** in another place.
5. **Access rights.** The person who is checked cannot change the data.

**Look at the future: the Digital Product Passport (DPP).** The European Union is preparing a digital passport for textiles. Every piece will have a code that shows its material and history. In late 2026 the plan was: detailed rules at the end of 2027, and the duty about 18 months later. These dates can change. The duty is on the European brand, but the brand will ask **your factory** for the data. Factories that can already follow every bundle will be ready. This can become a big business for you.

> **বাংলা অনুবাদ**
>
> ইউরোপ ও আমেরিকার ক্রেতারা অডিটর পাঠান। তারা কথা নয়, **প্রমাণ** চান।
>
> **ভালো রেকর্ডে থাকে:**  
> ১. **কে, কী, কখন, কোথায়।** প্রতিবার।  
> ২. **মোছা যাবে না।** ভুল হলে **নতুন** লাইনে লিখুন: "সংশোধন করেছেন, কারণ"। পুরনো লাইন থেকে যাবে।  
> ৩. **সব জায়গায় একই ঘড়ি।** UTC সময়ে জমা রাখুন, স্থানীয় সময়ে দেখান।  
> ৪. অন্য জায়গায় **ব্যাকআপ**।  
> ৫. **অনুমতি।** যার কাজ যাচাই হচ্ছে সে ডেটা বদলাতে পারবে না।
>
> **ভবিষ্যৎ: ডিজিটাল প্রোডাক্ট পাসপোর্ট (DPP)।** ইউরোপীয় ইউনিয়ন কাপড়ের জন্য ডিজিটাল পাসপোর্ট তৈরি করছে। প্রতিটি পোশাকে একটি কোড থাকবে, যাতে তার উপাদান ও ইতিহাস দেখা যাবে। ২০২৬ সালের শেষে পরিকল্পনা ছিল: ২০২৭ সালের শেষে বিস্তারিত নিয়ম, তার প্রায় ১৮ মাস পর বাধ্যতামূলক। এই তারিখ বদলাতে পারে। দায়িত্ব ইউরোপীয় ব্র্যান্ডের, কিন্তু ব্র্যান্ড ডেটা চাইবে **আপনার কারখানার** কাছে। যে কারখানা এখনই প্রতিটি বান্ডেল অনুসরণ করতে পারে, সে প্রস্তুত থাকবে। এটি আপনার জন্য বড় ব্যবসা হতে পারে।

## Quiz

1. Why does a vaccine fridge need two limits?
2. The network was off for 20 minutes. Which time must be in the database: the time of measuring or the time of arrival?
3. A sensor shows 0.6 °C in ice water. What do you do?
4. Why does the geofence have a margin?
5. A friend wants to sell truck tracking to many companies. What does your friend need first?

<details>
<summary>Answers (উত্তর)</summary>

1. Too warm is bad, and freezing is also bad. (বেশি গরম খারাপ, জমে যাওয়াও খারাপ।)
2. The time of measuring. (মাপার সময়।)
3. Subtract 0.6 in the program, and write it down with the date. (প্রোগ্রামে ০.৬ বিয়োগ করুন এবং তারিখসহ লিখে রাখুন।)
4. GPS moves some meters. The margin stops false events. (GPS কয়েক মিটার নড়ে, মার্জিন ভুল ঘটনা ঠেকায়।)
5. A VTS license from BTRC. (BTRC এর VTS লাইসেন্স।)
</details>

**Next:** [Week 9: Energy management](../week-09-energy-management/README.md)
