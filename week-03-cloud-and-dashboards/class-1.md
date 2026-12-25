# Week 3, Class 1: Professional MQTT messages and relay control

[Back to Week 3](README.md) · Next: [Class 2](class-2.md)

**Today you will learn:**
- how to name topics so that 1000 devices stay in order
- how to write data in JSON
- what QoS, retained and Last Will do
- how to control a relay safely

## 1. A clear topic plan

In Week 1 you used simple topics. With 100 devices this becomes chaos. So we make one plan, and every device follows it:

`iot / <site> / <device> / <type>`

| Type | Who sends | What is inside |
|---|---|---|
| `telemetry` | device | measurements: temperature, humidity |
| `status` | device or broker | `online` or `offline` |
| `state` | device | the real state: is the relay on? |
| `cmd` | dashboard | an order for the device |
| `alert` | server | a warning |

Example: `iot/farm1/node01/telemetry`

**Listen to many topics** with a wildcard:
- `+` means "any one level": `iot/farm1/+/telemetry` = all devices of farm1
- `#` means "everything after this": `iot/farm1/#` = all messages of farm1

**Rules:** use small letters. No spaces. No Bangla letters. Do not start with `/`.

> **বাংলা অনুবাদ**
>
> Week 1 এ সহজ টপিক ব্যবহার করেছিলেন। ১০০টি ডিভাইস হলে তাতে গোলমাল লেগে যাবে। তাই একটি পরিকল্পনা করি, আর সব ডিভাইস সেটি মেনে চলে: `iot / সাইট / ডিভাইস / ধরন`।
>
> - `telemetry`: ডিভাইসের পাঠানো মাপ, যেমন তাপমাত্রা।
> - `status`: ডিভাইস `online` না `offline`।
> - `state`: আসল অবস্থা, যেমন রিলে চালু কি না।
> - `cmd`: ড্যাশবোর্ড থেকে ডিভাইসের জন্য নির্দেশ।
> - `alert`: সার্ভারের পাঠানো সতর্কবার্তা।
>
> **একসাথে অনেক টপিক শোনা:** `+` মানে যেকোনো একটি স্তর। `#` মানে এরপর যা আছে সব। যেমন `iot/farm1/#` দিলে farm1 এর সব মেসেজ পাবেন।
>
> **নিয়ম:** ছোট হাতের অক্ষর ব্যবহার করুন। ফাঁকা জায়গা ও বাংলা অক্ষর দেবেন না। শুরুতে `/` দেবেন না।

## 2. JSON: data that everybody understands

If you send only `28.5`, nobody knows what it is. JSON gives every value a name:

```json
{"temperature": 28.5, "humidity": 65, "relay1": 1}
```

- `{ }` holds everything.
- Every value has a name in `" "`.
- A comma `,` separates two values. No comma after the last one.
- Numbers have no quotation marks. Text has: `"status": "ok"`.

Phones, servers, Python and JavaScript all understand JSON. In Arduino, the library **ArduinoJson** does the work.

> **বাংলা অনুবাদ**
>
> শুধু `28.5` পাঠালে কেউ বুঝবে না এটি কী। JSON এ প্রতিটি মানের একটি নাম থাকে।
>
> - `{ }` এর ভিতরে সবকিছু থাকে।
> - প্রতিটি মানের নাম `" "` এর ভিতরে লেখা হয়।
> - দুটি মানের মাঝে কমা থাকে, শেষেরটির পরে কমা থাকে না।
> - সংখ্যায় উদ্ধৃতি চিহ্ন লাগে না, লেখায় লাগে।
>
> ফোন, সার্ভার, Python, JavaScript সবাই JSON বোঝে। Arduino তে **ArduinoJson** লাইব্রেরি এই কাজটি করে।

## 3. QoS: how sure is the delivery?

| QoS | Like | Use it for |
|---|---|---|
| 0 | You throw a newspaper to the door. Maybe it arrives | Temperature every 10 seconds. One lost value is OK |
| 1 | You ask for a signature. It arrives, sometimes two times | Alarms, orders, energy counters |
| 2 | Signature and a check. Exactly one time, but slow | Rarely needed |

QoS 1 can arrive **two times**. So never send an order like "change the relay". Send "relay = ON". If it arrives two times, nothing bad happens.

> **বাংলা অনুবাদ**
>
> - **QoS 0:** দরজায় খবরের কাগজ ছুড়ে দেওয়ার মতো। পৌঁছাতেও পারে, না-ও পারে। প্রতি ১০ সেকেন্ডের তাপমাত্রার জন্য ঠিক আছে।
> - **QoS 1:** স্বাক্ষর নিয়ে চিঠি দেওয়ার মতো। অবশ্যই পৌঁছায়, তবে কখনো দুবারও পৌঁছাতে পারে। অ্যালার্ম, নির্দেশ ও মিটারের হিসাবের জন্য ভালো।
> - **QoS 2:** ঠিক একবারই পৌঁছায়, কিন্তু ধীর। খুব কম লাগে।
>
> QoS 1 এ মেসেজ **দুবার** আসতে পারে। তাই "রিলের অবস্থা উল্টে দাও" এমন নির্দেশ দেবেন না। বলুন "রিলে = ON"। তাহলে দুবার এলেও কোনো ক্ষতি নেই।

## 4. Retained message and Last Will

**Retained.** The broker keeps the last message of a topic. A new listener gets it at once. Good for `status` and `state`. You open the dashboard and see immediately if the relay is ON.

**Last Will.** A device can die: no power, broken board. It cannot say goodbye. So at the start it tells the broker: "If I disappear, please publish `offline` for me." The broker does it.

Together they answer the most important question in IoT: **is my device alive?**

> **বাংলা অনুবাদ**
>
> **রিটেইনড মেসেজ।** ব্রোকার একটি টপিকের শেষ মেসেজটি রেখে দেয়। নতুন কেউ শুনতে এলে সাথে সাথে সেটি পায়। `status` ও `state` এর জন্য ভালো। ড্যাশবোর্ড খুললেই দেখা যায় রিলে চালু কি না।
>
> **লাস্ট উইল।** ডিভাইস হঠাৎ বন্ধ হয়ে যেতে পারে, তখন বিদায় জানানোর সুযোগ থাকে না। তাই শুরুতেই সে ব্রোকারকে বলে রাখে: "আমি হারিয়ে গেলে আমার হয়ে `offline` লিখে দিও।" ব্রোকার সেটাই করে।
>
> দুটি মিলে IoT এর সবচেয়ে জরুরি প্রশ্নের উত্তর দেয়: **আমার ডিভাইস কি চালু আছে?**

## 5. Relay: control a big load

An ESP32 pin cannot drive a pump. A **relay** is a switch. A small signal opens or closes it. The big current goes through the relay, not through the ESP32.

![Relay wiring](images/relay.svg)

| Terminal | Meaning |
|---|---|
| COM | common, connect the power here |
| NO (normally open) | OFF when the relay has no signal. **Use this for pumps** |
| NC (normally closed) | ON when the relay has no signal |

**Think about failure first.** What happens when the ESP32 has no power? With NO, the pump stops. For a water pump this is safe. For a cooling fan maybe NC is better. This idea is called **fail-safe**.

**Be careful:**
- Practice only with 12 V DC or less.
- Many relay modules turn on with LOW, not with HIGH. Test your module first. If it is LOW, change the two lines `RELAY_ON` and `RELAY_OFF` in the program.
- At the start, the program must put the relay OFF **before** everything else. The order is important: first `pinMode`, then at once `digitalWrite` with OFF. The ESP32 ignores `digitalWrite` before `pinMode`.
- Our relays are on GPIO 41 and 42, never on GPIO 40. The chip makes GPIO 40 HIGH at every start, before the program runs.
- The ESP32 gives a signal of only 3.3 V. Some 5 V modules then switch ON, but never OFF again. Ask the shop for a module that works with 3.3 V, and test it without a pump (step 7 of the lab).
- The module needs real 5 V at VCC. What did your pin `5V` show in [Lab 0.1](../week-00-basics/class-1.md#lab-01-blink-an-led)? Less than 4.5 V? Then the module needs its own 5 V supply, for example an old phone charger. Plus goes only to VCC of the module. Join its GND with the GND of the ESP32.
- For 220 V, a licensed electrician uses an industrial relay or contactor in a closed panel.

> **বাংলা অনুবাদ**
>
> ESP32 এর পিন পাম্প চালাতে পারে না। **রিলে** একটি সুইচ, যা ছোট সিগন্যালে খোলে বা বন্ধ হয়। বড় কারেন্ট রিলের মধ্য দিয়ে যায়, ESP32 এর মধ্য দিয়ে নয়।
>
> - **COM:** এখানে পাওয়ার দিন।
> - **NO:** সিগন্যাল না থাকলে বন্ধ (OFF) থাকে। **পাম্পের জন্য এটি ব্যবহার করুন।**
> - **NC:** সিগন্যাল না থাকলে চালু (ON) থাকে।
>
> **আগে বিপদের কথা ভাবুন।** ESP32 এর পাওয়ার চলে গেলে কী হবে? NO ব্যবহার করলে পাম্প বন্ধ হবে, পানির পাম্পের জন্য এটাই নিরাপদ। কুলিং ফ্যানের জন্য হয়তো NC ভালো। এই চিন্তাকে **ফেইল-সেফ (fail-safe)** বলে।
>
> **সাবধান:**
> - ১২ ভোল্ট DC বা তার কমে অনুশীলন করুন।
> - অনেক রিলে মডিউল HIGH এ নয়, LOW এ চালু হয়। আগে পরীক্ষা করে নিন। LOW হলে প্রোগ্রামে `RELAY_ON` ও `RELAY_OFF` এর মান অদলবদল করুন।
> - প্রোগ্রামের একদম শুরুতেই রিলে OFF করতে হবে। ক্রমটি জরুরি: আগে `pinMode`, তারপর সাথে সাথে OFF দিয়ে `digitalWrite`। `pinMode` এর আগে লেখা `digitalWrite` ESP32 মানে না।
> - আমাদের রিলে থাকে GPIO 41 ও 42 এ, কখনো GPIO 40 এ নয়। প্রতিবার চালু হওয়ার সময় প্রোগ্রামের আগেই চিপ GPIO 40 কে HIGH করে দেয়।
> - ESP32 এর সিগন্যাল মাত্র ৩.৩ ভোল্ট। কিছু ৫ ভোল্টের মডিউল তখন চালু হয়, কিন্তু আর বন্ধ হয় না। দোকানে বলুন ৩.৩ ভোল্টে চলে এমন মডিউল চাই, আর আগে পাম্প ছাড়া পরীক্ষা করুন (ল্যাবের ৭ নম্বর ধাপ)।
> - মডিউলের VCC তে সত্যিই ৫ ভোল্ট লাগে। [Lab 0.1](../week-00-basics/class-1.md#lab-01-blink-an-led) এ আপনার `5V` পিনে কত ছিল? ৪.৫ ভোল্টের কম হলে মডিউলের জন্য আলাদা ৫ ভোল্ট সাপ্লাই নিন, যেমন পুরনো ফোন চার্জার। প্লাস যাবে শুধু মডিউলের VCC তে। GND জুড়ে দিন ESP32 এর GND এর সাথে।
> - ২২০ ভোল্টের কাজ লাইসেন্সধারী ইলেকট্রিশিয়ান বন্ধ প্যানেলের ভিতরে শিল্পমানের রিলে বা কন্টাক্টর দিয়ে করবেন।

## Lab 3.1: A professional MQTT device

1. Install the libraries `PubSubClient` and `ArduinoJson`.
2. Connect a relay module (or an LED with 220 Ω) to **GPIO 41**.
3. Make `secrets.h` in the folder [w03_lab1_mqtt_telemetry](code/w03_lab1_mqtt_telemetry). For the first test, use the public broker: host `broker.hivemq.com`, port `1883`, empty user and empty password.
4. In the program change `SITE` to your own word, for example `rahim-test-73`. Other people use the same public broker.
5. Upload. In MQTTX subscribe to `iot/rahim-test-73/#`.

**You should see:** `online` in the status topic, and every 10 seconds:

```json
{"temperature":31.2,"humidity":68.5,"rssi":-51,"uptime":40}
```

6. Publish `{"relay1": 1}` to `iot/rahim-test-73/node01/cmd`. The relay clicks. The `state` topic shows `{"relay1":1}`.
7. Test the new module now, still without a pump. Send ON and OFF five times: it must click every time. Send OFF and press RST five times: it must stay quiet. Something is different? See [relay problems](../reference/troubleshooting.md#5-relay-pump-and-motor).
8. Pull out the USB cable. Wait about 20 seconds. The status changes to `offline`. The broker did this for your board.

**Look at the `state` message.** The dashboard does not guess. The device tells what really happened. This is a professional habit.

> **বাংলা অনুবাদ**
>
> ১. `PubSubClient` ও `ArduinoJson` লাইব্রেরি ইনস্টল করুন।  
> ২. **GPIO 41** এ রিলে মডিউল (অথবা LED) লাগান।  
> ৩. `secrets.h` বানান। প্রথম পরীক্ষায় পাবলিক ব্রোকার ব্যবহার করুন, user ও password খালি রাখুন।  
> ৪. কোডে `SITE` এর জায়গায় নিজের আলাদা একটি শব্দ লিখুন, কারণ এই ব্রোকার অনেকেই ব্যবহার করে।  
> ৫. আপলোড করে MQTTX এ নিজের টপিক সাবস্ক্রাইব করুন।  
> ৬. `cmd` টপিকে `{"relay1": 1}` পাঠালে রিলে চালু হবে।  
> ৭. এখনই পাম্প ছাড়া নতুন মডিউলটি পরীক্ষা করুন। পাঁচবার ON ও OFF পাঠান: প্রতিবার টিক শব্দ হবে। OFF পাঠিয়ে পাঁচবার RST চাপুন: কোনো শব্দ হবে না। অন্য রকম হলে [রিলের সমস্যা](../reference/troubleshooting.md#5-relay-pump-and-motor) দেখুন।  
> ৮. USB তার খুলে ফেলুন। প্রায় ২০ সেকেন্ড পর status হয়ে যাবে `offline`। এই কাজটি ব্রোকার করেছে।
>
> **`state` মেসেজটি লক্ষ করুন।** ড্যাশবোর্ড অনুমান করে না। আসলে কী ঘটেছে তা ডিভাইস নিজে জানায়। এটি পেশাদার অভ্যাস।

## Quiz

1. What does `iot/+/+/status` mean?
2. Is this good JSON? `{temperature: 28,}`
3. You send an energy counter value every hour. Which QoS do you use?
4. Your device loses power. Who writes `offline`?
5. A pump must be OFF when the controller is dead. NO or NC?

<details>
<summary>Answers (উত্তর)</summary>

1. The status of every device at every site. (সব সাইটের সব ডিভাইসের status।)
2. No. The name needs `" "`, and there is a comma after the last value. (না। নামের দুই পাশে `" "` নেই, আর শেষে বাড়তি কমা আছে।)
3. QoS 1.
4. The broker, because of the Last Will. (ব্রোকার, লাস্ট উইলের কারণে।)
5. NO.
</details>

**Next:** [Class 2: Your own server, dashboard and alerts](class-2.md)
