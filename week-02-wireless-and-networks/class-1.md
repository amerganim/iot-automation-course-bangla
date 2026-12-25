# Week 2, Class 1: Wi-Fi, signal, addresses and ESP-NOW

[Back to Week 2](README.md) · Next: [Class 2](class-2.md)

**Today you will learn:**
- why no radio can do everything
- how to read signal strength
- what IP address, gateway, DNS and port mean
- how to write Wi-Fi code that repairs itself
- how two boards talk without internet

## 1. Far, fast, low power: choose two

Every radio has three wishes:

1. send **far**
2. send **fast** (much data)
3. use **little power**

No radio has all three. Wi-Fi is fast but uses much power. LoRa goes far with little power, but it is very slow. This is physics. So your first job is to know what you need.

> **বাংলা অনুবাদ**
>
> প্রতিটি রেডিওর তিনটি ইচ্ছা থাকে: **দূরে** পাঠানো, **দ্রুত** (বেশি ডেটা) পাঠানো, আর **কম বিদ্যুৎ** খরচ করা।
>
> কোনো রেডিও একসাথে তিনটি দিতে পারে না। Wi-Fi দ্রুত, কিন্তু বেশি বিদ্যুৎ খায়। LoRa কম বিদ্যুতে দূরে যায়, কিন্তু খুব ধীর। এটি পদার্থবিজ্ঞানের নিয়ম। তাই প্রথম কাজ হলো আপনার আসলে কোনটি দরকার তা জানা।

## 2. Compare the technologies

| Technology | Distance | Data speed | Battery life | You need |
|---|---|---|---|---|
| Wi-Fi | 30 to 100 m | very high | hours to days | a router |
| Bluetooth LE | 10 to 50 m | medium | months to years | a phone or gateway |
| Zigbee | 10 to 100 m, longer with mesh | low | years | a hub |
| ESP-NOW | up to about 200 m in the open | medium | months with deep sleep | nothing, only ESP32 boards |
| LoRa | 2 to 10 km in the open, less in a town | very low | years | a second LoRa module or a gateway |
| 4G | everywhere with a mobile tower | high | hours to days | a SIM card and monthly cost |

Walls, metal and trees make every distance shorter. Always test at the real place.

> **বাংলা অনুবাদ**
>
> - **Wi-Fi:** ৩০ থেকে ১০০ মিটার, খুব দ্রুত, ব্যাটারি বেশি খায়, রাউটার লাগে।
> - **Bluetooth LE:** ১০ থেকে ৫০ মিটার, ব্যাটারি মাস বা বছর চলে, ফোন বা গেটওয়ে লাগে।
> - **Zigbee:** ১০ থেকে ১০০ মিটার, মেশ দিয়ে আরও বেশি, হাব লাগে।
> - **ESP-NOW:** খোলা জায়গায় প্রায় ২০০ মিটার পর্যন্ত, শুধু ESP32 বোর্ড হলেই চলে।
> - **LoRa:** খোলা মাঠে ২ থেকে ১০ কিলোমিটার, শহরে কম, ডেটা খুব ধীর, ব্যাটারি বছরের পর বছর চলতে পারে।
> - **4G:** মোবাইল টাওয়ার থাকলেই চলে, সিম কার্ড ও মাসিক খরচ লাগে।
>
> দেয়াল, ধাতু ও গাছপালা দূরত্ব কমিয়ে দেয়। তাই সবসময় আসল জায়গায় পরীক্ষা করুন।

## 3. Signal strength: RSSI and dBm

RSSI tells how strong the signal is. The unit is dBm. The number is negative. **Closer to 0 is better.**

| RSSI | Meaning |
|---|---|
| −55 or better | very good |
| −55 to −67 | good |
| −67 to −75 | weak |
| worse than −75 | bad, do not install here |

The numbers are special: 3 dB less means **half** the power. 10 dB less means **ten times** weaker. So −70 dBm is ten times weaker than −60 dBm.

> **বাংলা অনুবাদ**
>
> RSSI দিয়ে বোঝা যায় সিগন্যাল কত শক্তিশালী। একক dBm, আর সংখ্যাটি ঋণাত্মক। **শূন্যের যত কাছে, তত ভালো।**
>
> −৫৫ বা তার চেয়ে ভালো হলে খুব ভালো। −৫৫ থেকে −৬৭ ভালো। −৬৭ থেকে −৭৫ দুর্বল। −৭৫ এর চেয়ে খারাপ হলে সেখানে ডিভাইস বসাবেন না।
>
> মনে রাখুন: ৩ dB কমলে শক্তি **অর্ধেক** হয়, ১০ dB কমলে **দশ ভাগের এক ভাগ** হয়। অর্থাৎ −৭০ dBm হলো −৬০ dBm এর চেয়ে দশ গুণ দুর্বল।

### Lab 2.1: Wi-Fi scanner

Upload [w02_lab1_wifi_scan.ino](code/w02_lab1_wifi_scan/w02_lab1_wifi_scan.ino). No wiring is needed. Walk around with your laptop.

**You should see:**

```text
Searching...
 1) MyHome                     -48 dBm  channel  6  very good
 2) Neighbour                  -81 dBm  channel 11  bad, do not install here
```

Engineers do this before every installation. It is called a **site survey**.

> **বাংলা:** ল্যাপটপ নিয়ে ঘুরে ঘুরে দেখুন কোথায় সিগন্যাল ভালো। প্রতিটি ইনস্টলেশনের আগে ইঞ্জিনিয়াররা এই কাজটি করেন। একে **সাইট সার্ভে** বলে।

## 4. Addresses in a network

Think about a big apartment building.

| Network word | In the building | Example |
|---|---|---|
| IP address | flat number. It can change | `192.168.0.105` |
| MAC address | your fingerprint. It stays with the chip | `A4:CF:12:0B:33:7E` |
| Gateway (router) | the main gate to the road | `192.168.0.1` |
| DNS | the phone book: name → address | `thingspeak.com` → an IP address |
| Port | the door inside the flat | 1883 MQTT, 443 HTTPS, 502 Modbus TCP |

Addresses like `192.168.x.x` work only inside your building. People on the internet cannot see them. This is why your phone (with mobile data) cannot open your ESP32 directly. A **broker** in the middle solves this problem.

> **বাংলা অনুবাদ**
>
> একটি বড় অ্যাপার্টমেন্ট ভবনের কথা ভাবুন।
>
> - **IP ঠিকানা:** ফ্ল্যাট নম্বর। এটি বদলাতে পারে।
> - **MAC ঠিকানা:** আঙুলের ছাপের মতো। এটি সাধারণত বদলায় না।
> - **গেটওয়ে (রাউটার):** ভবনের প্রধান ফটক।
> - **DNS:** ফোন বুক। নাম দিলে ঠিকানা বলে দেয়।
> - **পোর্ট:** ফ্ল্যাটের ভিতরের দরজা। যেমন 1883 MQTT, 443 HTTPS, 502 Modbus TCP।
>
> `192.168.x.x` ঠিকানা শুধু আপনার ভবনের ভিতরেই কাজ করে। ইন্টারনেট থেকে কেউ এটি দেখতে পায় না। তাই মোবাইল ডেটা দিয়ে সরাসরি ESP32 খুলতে পারবেন না। মাঝখানের **ব্রোকার** এই সমস্যার সমাধান করে।

## 5. Wi-Fi that repairs itself

In Bangladesh, load shedding is normal. The router goes off and comes back. Many beginner programs stop forever after this.

A professional program follows three rules:

1. **The main work never waits for Wi-Fi.** The pump control must continue.
2. **Try again automatically.**
3. **Wait longer after every failed try:** 5 s, 10 s, 20 s, 40 s, 60 s. If 500 devices try every second, the router cannot breathe. This is called **backoff**.

> **বাংলা অনুবাদ**
>
> বাংলাদেশে লোডশেডিং স্বাভাবিক ঘটনা। রাউটার বন্ধ হয়, আবার চালু হয়। নতুনদের অনেক প্রোগ্রাম এরপর আর কাজ করে না।
>
> পেশাদার প্রোগ্রাম তিনটি নিয়ম মানে:
>
> ১. **মূল কাজ কখনো Wi-Fi এর জন্য অপেক্ষা করে না।** পাম্পের নিয়ন্ত্রণ চলতেই থাকবে।  
> ২. **নিজে নিজে আবার চেষ্টা করে।**  
> ৩. **প্রতিবার ব্যর্থ হলে একটু বেশি অপেক্ষা করে:** ৫, ১০, ২০, ৪০, ৬০ সেকেন্ড। ৫০০টি ডিভাইস প্রতি সেকেন্ডে চেষ্টা করলে রাউটার সামলাতে পারবে না। এই পদ্ধতিকে **ব্যাকঅফ (backoff)** বলে।

### Lab 2.2: The router test

1. Make `secrets.h` in the folder [w02_lab2_wifi_keep_alive](code/w02_lab2_wifi_keep_alive). Write your Wi-Fi name and password.
2. Connect an LED to GPIO 15, like Lab 0.1. Upload the program.
3. You see your IP address, the gateway and the DNS server.
4. **Turn off your router.** The LED must continue to blink.
5. Turn on the router. Wait 1 or 2 minutes. The board connects again without your help.

> **বাংলা:** রাউটার বন্ধ করলেও LED জ্বলা-নেভা করতে থাকবে। রাউটার আবার চালু করলে ১-২ মিনিটের মধ্যে বোর্ড নিজে নিজে যুক্ত হবে। এই পরীক্ষায় পাস না করা পর্যন্ত কোনো ডিভাইস গ্রাহকের কাছে বসাবেন না।

## 6. ESP-NOW: two boards talk directly

ESP-NOW is made by Espressif, the company behind the ESP32. Two boards talk without a router and without internet. One message can have up to 250 bytes. It takes only some milliseconds, so it is very good for battery devices.

Use it when:
- there is no router near the sensor
- you need a fast answer, for example an emergency stop light
- many small sensors send to one gateway

> **বাংলা অনুবাদ**
>
> ESP-NOW তৈরি করেছে ESP32 এর নির্মাতা Espressif। রাউটার ও ইন্টারনেট ছাড়াই দুটি বোর্ড কথা বলতে পারে। একটি মেসেজ ২৫০ বাইট পর্যন্ত হতে পারে এবং মাত্র কয়েক মিলিসেকেন্ড লাগে। তাই ব্যাটারিচালিত ডিভাইসের জন্য খুব ভালো।
>
> যখন ব্যবহার করবেন: সেন্সরের কাছে রাউটার নেই, খুব দ্রুত সাড়া দরকার, অথবা অনেক ছোট সেন্সর একটি গেটওয়েতে ডেটা পাঠাবে।

### Lab 2.3: Sender and receiver

1. Upload [the sender](code/w02_lab3_espnow_sender/w02_lab3_espnow_sender.ino) to board 1.
2. Upload [the receiver](code/w02_lab3_espnow_receiver/w02_lab3_espnow_receiver.ino) to board 2. Open its Serial Monitor.

**You should see:** `Node 1  message 12  29.4 C  signal -52 dBm  lost 0`

3. Give board 1 power from a power bank. Walk away with it. Watch the signal and the lost messages.

The receiver counts **lost messages**. Every message has a number. If the number jumps from 12 to 15, two messages are lost. Do this in every radio project.

> **বাংলা:** বোর্ড ১ এ sender এবং বোর্ড ২ এ receiver আপলোড করুন। পাওয়ার ব্যাংক দিয়ে বোর্ড ১ চালিয়ে দূরে হেঁটে যান। সিগন্যাল ও হারানো মেসেজের সংখ্যা দেখুন। প্রতিটি মেসেজে একটি নম্বর থাকে। নম্বর ১২ থেকে সরাসরি ১৫ হলে বুঝবেন দুটি মেসেজ হারিয়েছে।

## 7. Network shapes

```mermaid
flowchart LR
    subgraph Star
        A1[Sensor] --> G1((Gateway))
        A2[Sensor] --> G1
        A3[Sensor] --> G1
    end
    subgraph Mesh
        B1[Sensor] --- B2[Sensor]
        B2 --- B3[Sensor]
        B1 --- B3
        B3 --- G2((Gateway))
    end
```

| Shape | Good | Bad |
|---|---|---|
| **Star:** all talk to one gateway | simple, sensors can sleep | far sensors cannot reach it. If the gateway stops, all stop |
| **Mesh:** sensors pass messages | reaches far, finds a new way when one sensor stops | difficult to repair, middle sensors cannot sleep |

A **gateway** collects data from small radios and sends it to the internet. It should also keep the data when the internet is off.

**Advice:** start with a star. Use mesh only when a star cannot work.

> **বাংলা অনুবাদ**
>
> - **স্টার:** সব সেন্সর একটি গেটওয়ের সাথে কথা বলে। সহজ, আর সেন্সর ঘুমাতে পারে। কিন্তু দূরের সেন্সর পৌঁছাতে পারে না, আর গেটওয়ে বন্ধ হলে সব বন্ধ।
> - **মেশ:** সেন্সরগুলো একে অন্যের মেসেজ এগিয়ে দেয়। দূরে পৌঁছায় এবং একটি নষ্ট হলে অন্য পথ খুঁজে নেয়। কিন্তু সমস্যা খুঁজে বের করা কঠিন, আর মাঝের সেন্সর ঘুমাতে পারে না।
>
> **গেটওয়ে** ছোট রেডিও থেকে ডেটা সংগ্রহ করে ইন্টারনেটে পাঠায়। ইন্টারনেট না থাকলে ডেটা জমা রাখাও এর কাজ।
>
> **পরামর্শ:** স্টার দিয়ে শুরু করুন। স্টার দিয়ে কাজ না হলে তবেই মেশ ব্যবহার করুন।

## Quiz

1. Which is stronger: −50 dBm or −80 dBm?
2. What does DNS do?
3. The router was off for 10 minutes. What must your device do?
4. Does ESP-NOW need a router?
5. How do you find lost messages?

<details>
<summary>Answers (উত্তর)</summary>

1. −50 dBm. (শূন্যের কাছাকাছি, তাই বেশি শক্তিশালী।)
2. It changes a name into an IP address. (নামকে IP ঠিকানায় বদলে দেয়।)
3. Continue its main work and connect again by itself. (মূল কাজ চালিয়ে যাবে এবং নিজে নিজে আবার যুক্ত হবে।)
4. No. (না।)
5. Give every message a number and look for jumps. (প্রতিটি মেসেজে নম্বর দিন এবং নম্বর লাফ দিলে ধরুন।)
</details>

**Next:** [Class 2: LoRa, batteries, RS-485 and Modbus](class-2.md)
