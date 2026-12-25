# Week 10, Class 2: From 1 device to 100

[Back to Week 10](README.md) · Before: [Class 1](class-1.md)

**Today you will learn:**
- what to check before you make an offer
- how to install step by step, without risk
- how to manage many devices
- how to connect your system with other software
- how to finish a project so that you get your money

## 1. Site survey: look before you promise

Never make a price from the office. Go there. Take a notebook, a phone and a tape measure.

**Checklist:**

| Topic | Questions |
|---|---|
| **Problem** | What does it cost today? Who has the problem every day? |
| **Power** | Is there a socket? How often is it off? Is there a generator? |
| **Network** | Measure the Wi-Fi with Lab 2.1 at **every** place. Better than −70 dBm? Who is the IT person? |
| **Place** | Water, dust, heat, sun, animals, children, thieves? |
| **Machine** | Name, age, manual, PLC, free contacts, Modbus? |
| **Distance** | How many meters of cable? Which way? |
| **People** | Who will use it? Can they read English? Who cleans the sensor? |
| **Safety** | Which rules, permits, clothes? When may the machine stop? |
| **Success** | "How will you know, after 3 months, that this was a good idea?" |

Take 30 photos. The last question is the most important one. Write the answer **into the contract**.

> **বাংলা অনুবাদ**
>
> অফিসে বসে কখনো দাম দেবেন না। নোটবুক, ফোন ও ফিতা নিয়ে সাইটে যান।
> - **সমস্যা:** আজ এর জন্য কত ক্ষতি হয়? প্রতিদিন কে ভোগে?
> - **বিদ্যুৎ:** সকেট আছে? কতবার যায়? জেনারেটর আছে?
> - **নেটওয়ার্ক:** **প্রতিটি** জায়গায় Lab 2.1 দিয়ে Wi-Fi মাপুন। −৭০ dBm এর চেয়ে ভালো কি? IT এর লোক কে?
> - **জায়গা:** পানি, ধুলা, তাপ, রোদ, পশু, শিশু, চোর?
> - **মেশিন:** নাম, বয়স, ম্যানুয়াল, PLC, Modbus আছে?
> - **দূরত্ব:** কত মিটার তার, কোন পথে?
> - **মানুষ:** কে ব্যবহার করবেন? ইংরেজি পড়তে পারেন? সেন্সর কে পরিষ্কার করবেন?
> - **নিরাপত্তা:** কী নিয়ম, অনুমতি, পোশাক? মেশিন কখন বন্ধ করা যাবে?
> - **সাফল্য:** "৩ মাস পরে কীভাবে বুঝবেন যে এটি ভালো সিদ্ধান্ত ছিল?"
>
> ৩০টি ছবি তুলুন। শেষ প্রশ্নটি সবচেয়ে জরুরি। এর উত্তর **চুক্তিতে** লিখে নিন।

## 2. Pilot first, then grow

```mermaid
flowchart LR
    A[1 device<br>2 weeks] --> B[Pilot: 5 devices<br>1 month]
    B --> C{Success<br>numbers OK?}
    C -->|no| A
    C -->|yes| D[20 devices]
    D --> E[All devices]
```

**Why a pilot?** The customer risks little money. You learn about real problems. And both see real numbers.

**Rules for a pilot:**
1. It has an **end date** and a **success number**. For example: "10% fewer stops in 4 weeks."
2. It is **not free**. Something that costs nothing gets no attention. Ask for the material price at least.
3. Choose a normal machine, not the best and not the worst.
4. Choose a place where a friendly person works. This person will become your best seller.

> **বাংলা অনুবাদ**
>
> আগে ১টি ডিভাইস, তারপর ৫টির **পাইলট**, সফল হলে ২০টি, তারপর সব।
>
> **পাইলট কেন?** গ্রাহকের ঝুঁকি কম, আপনি আসল সমস্যাগুলো শেখেন, আর দুজনেই আসল সংখ্যা দেখেন।
>
> **পাইলটের নিয়ম:**  
> ১. **শেষ তারিখ** ও **সাফল্যের সংখ্যা** থাকবে। যেমন "৪ সপ্তাহে ১০% কম থামা"।  
> ২. এটি **বিনামূল্যে নয়**। যা বিনামূল্যে, তা গুরুত্ব পায় না। কমপক্ষে জিনিসপত্রের দাম নিন।  
> ৩. সাধারণ একটি মেশিন বেছে নিন, সবচেয়ে ভালোটিও নয়, সবচেয়ে খারাপটিও নয়।  
> ৪. যেখানে একজন আন্তরিক মানুষ কাজ করেন সেই জায়গা বেছে নিন। তিনিই আপনার সেরা বিক্রেতা হবেন।

## 3. FAT, SAT and commissioning

| Step | Where | What |
|---|---|---|
| **FAT** (Factory Acceptance Test) | in **your** workshop | the complete system runs for 48 hours. The customer sees it. Repair now, it is cheap |
| **Installation** | at the site | mechanics, cables, labels, photos |
| **SAT** (Site Acceptance Test) | at the site | test **every** input, output, alarm and network failure again |
| **Training** | at the site | show the users. Then **they** do it, and you only watch |
| **Handover** | at the site | documents, passwords, spare parts, **signature** |

**The signature is important.** Without a signed paper "everything works, date, name" a project never ends, and the last payment never comes.

**Your installation bag:** multimeter, screwdrivers, ferrules, cable ties, labels, spare board (already programmed!), spare power supply, USB cable, laptop, phone hotspot, torch, tape, safety shoes.

> **বাংলা অনুবাদ**
>
> - **FAT:** **আপনার** ওয়ার্কশপে পুরো সিস্টেম ৪৮ ঘণ্টা চলবে, গ্রাহক দেখবেন। ভুল এখনই ঠিক করুন, এখন খরচ কম।
> - **স্থাপন:** সাইটে যন্ত্রাংশ, তার, লেবেল, ছবি।
> - **SAT:** সাইটে **প্রতিটি** ইনপুট, আউটপুট, অ্যালার্ম ও নেটওয়ার্ক বন্ধ হওয়া আবার পরীক্ষা।
> - **প্রশিক্ষণ:** আগে দেখান, তারপর **তারা** করবেন, আপনি শুধু দেখবেন।
> - **হস্তান্তর:** কাগজপত্র, পাসওয়ার্ড, বাড়তি যন্ত্রাংশ, **স্বাক্ষর**।
>
> **স্বাক্ষর খুব জরুরি।** "সব ঠিকমতো চলছে, তারিখ, নাম" লেখা কাগজে স্বাক্ষর না থাকলে প্রজেক্ট কখনো শেষ হয় না, শেষ কিস্তির টাকাও আসে না।

Templates for all these papers are in the [business folder](../business/README.md).

> **বাংলা:** এই সব কাগজের টেমপ্লেট [business ফোল্ডারে](../business/README.md) আছে।

## 4. Managing a fleet

With 100 devices you cannot remember anything. You need four things:

**1. Names with a plan.** Short, clear, never changed: `f2-m17` = floor 2, machine 17. The name is the topic, the label and the line in the list.

**2. A device list.** A simple table is enough to start:

| Device | Place | Hardware | Firmware | Installed | Last visit |
|---|---|---|---|---|---|
| f2-m17 | Floor 2, loom 17 | v1.2 | 1.0.3 | 2026-12-28 | - |

**3. A health page.** Our Grafana dashboard **IoT Course - Device health** shows version, signal, free memory, waiting messages and restart reason. Look at it every morning with your tea.

| You see | It means |
|---|---|
| `waiting` goes up | the network is bad |
| signal under −80 dBm | move the antenna or add an access point |
| `free_memory` goes down every day | a bug in the program |
| restart reason `low voltage` | power supply problem |

**4. Updates in steps.** First your test device, then 1, 5, 20, all. Send `{"update": 1}` to the `cmd` topic of a device. The template downloads the program, checks the SHA-256, and **tests it for up to 10 minutes**. If it cannot reach the server, the board goes back to the old program by itself.

> **বাংলা অনুবাদ**
>
> ১০০টি ডিভাইস হলে কিছুই মনে রাখা যায় না। চারটি জিনিস দরকার:  
> ১. **পরিকল্পিত নাম।** ছোট, স্পষ্ট, কখনো বদলাবে না: `f2-m17` = ২য় তলা, ১৭ নম্বর মেশিন।  
> ২. **ডিভাইসের তালিকা।** শুরুতে একটি সাধারণ টেবিলই যথেষ্ট: নাম, জায়গা, হার্ডওয়্যার, ভার্সন, স্থাপনের তারিখ।  
> ৩. **স্বাস্থ্যের পাতা।** Grafana এর **Device health** ড্যাশবোর্ড প্রতিদিন সকালে চায়ের সাথে দেখুন। `waiting` বাড়লে নেটওয়ার্ক খারাপ। সিগন্যাল −৮০ এর নিচে হলে অ্যান্টেনা সরান। `free_memory` প্রতিদিন কমলে প্রোগ্রামে ভুল আছে। `low voltage` মানে পাওয়ার সাপ্লাইয়ের সমস্যা।  
> ৪. **ধাপে ধাপে আপডেট।** আগে নিজের পরীক্ষার ডিভাইস, তারপর ১, ৫, ২০, সব। `cmd` টপিকে `{"update": 1}` পাঠান। টেমপ্লেট প্রোগ্রাম নামায়, SHA-256 মেলায় এবং **১০ মিনিট পর্যন্ত পরীক্ষা করে**। সার্ভারে পৌঁছাতে না পারলে নিজেই পুরনো প্রোগ্রামে ফিরে যায়।

## 5. Connect with other software

Customers already have Excel, an ERP or an app. They do not want one more island.

| Way | Use it when |
|---|---|
| **CSV file** every night | simple and it always works. A good start |
| **REST API** (HTTP + JSON) | another program asks for data: `GET /machines/m17/today` |
| **Webhook** | you tell another program at once: "bundle 1207 is finished" |
| **MQTT** | live data for many listeners |
| **Modbus, OPC UA** | PLC and SCADA (Week 7) |

**Node-RED** can do all of these with blocks. It is the glue between systems.

**Be modular.** Every part has one job and a clear connection: device ↔ MQTT ↔ database ↔ dashboard. Then you can replace one part and the rest stays. For example you can change from your own server to Azure or AWS, and the devices only get a new server address.

> **বাংলা অনুবাদ**
>
> গ্রাহকের আগে থেকেই Excel, ERP বা অ্যাপ আছে। তিনি আরেকটি আলাদা দ্বীপ চান না।
> - **CSV ফাইল:** প্রতি রাতে একটি ফাইল। সহজ এবং সবসময় কাজ করে।
> - **REST API:** অন্য প্রোগ্রাম ডেটা চাইলে।
> - **Webhook:** ঘটনা ঘটার সাথে সাথে অন্য প্রোগ্রামকে জানাতে।
> - **MQTT:** অনেক শ্রোতার জন্য সরাসরি ডেটা।
> - **Modbus, OPC UA:** PLC ও SCADA এর জন্য।
>
> **Node-RED** ব্লক দিয়ে এই সবই করতে পারে। এটি বিভিন্ন সিস্টেমের মাঝের আঠা।
>
> **মডুলার থাকুন।** প্রতিটি অংশের একটি কাজ ও স্পষ্ট সংযোগ থাকবে: ডিভাইস ↔ MQTT ↔ ডেটাবেস ↔ ড্যাশবোর্ড। তাহলে একটি অংশ বদলালেও বাকিটা একই থাকে।

## 6. Will it still work with 1000 devices?

Calculate before you build:

| Devices | One message every | Messages per day | Data per month (200 bytes each) |
|---|---|---|---|
| 10 | 30 s | 28,800 | 0.17 GB |
| 100 | 30 s | 288,000 | 1.7 GB |
| 1,000 | 30 s | 2,880,000 | 17 GB |
| 1,000 | **5 min** | 288,000 | **1.7 GB** |

Look at the last line. **The cheapest scaling is to send less.** Send only when the value changes, or send the average.

**Checklist for a bigger system:**
- [ ] The server restarts by itself after a power cut
- [ ] A backup runs every night, and you **tested** to restore it
- [ ] Old data is deleted or made smaller automatically
- [ ] Another service watches your server (who watches the watchman?)
- [ ] After a long network failure not all devices connect in the same second. (Our template waits a little longer after every failed try, plus some random seconds)

> **বাংলা অনুবাদ**
>
> বানানোর আগে হিসাব করুন। ১০০০টি ডিভাইস ৩০ সেকেন্ড পর পর পাঠালে মাসে ১৭ GB। ৫ মিনিট পর পর পাঠালে মাত্র ১.৭ GB। **কম পাঠানোই সবচেয়ে সস্তা সমাধান।** মান বদলালে তবেই পাঠান, অথবা গড় পাঠান।
>
> **বড় সিস্টেমের জন্য দেখুন:**
> - বিদ্যুৎ ফিরলে সার্ভার নিজে নিজে চালু হয়।
> - প্রতি রাতে ব্যাকআপ হয়, আর তা ফিরিয়ে আনা **পরীক্ষা করা** হয়েছে।
> - পুরনো ডেটা নিজে নিজে মুছে যায় বা ছোট হয়।
> - অন্য একটি সেবা আপনার সার্ভারের ওপর নজর রাখে।
> - দীর্ঘ সময় নেটওয়ার্ক বন্ধ থাকার পর সব ডিভাইস একই সেকেন্ডে যুক্ত হয় না। আমাদের টেমপ্লেট প্রতিবার ব্যর্থ হলে একটু বেশি অপেক্ষা করে।

## 7. Documents and support

**The customer gets these papers:**
1. One page "how to use it", in **Bangla**, with pictures
2. Wiring drawing and photos
3. Device list and network list
4. Test report (SAT) with signatures
5. Maintenance plan: what, how often, who
6. A closed envelope with passwords. The customer is the owner, not you

**A support contract (AMC, Annual Maintenance Contract)** says in clear words:
- What is included: visits, updates, calibration, dashboard
- How fast: for example "answer in 4 hours, visit in 2 working days"
- What is **not** included: broken by water, changes, new functions
- The price per month or year

**Think about it:** 20 customers who pay a small amount every month are better for your sleep than one big project per year.

> **বাংলা অনুবাদ**
>
> **গ্রাহক এই কাগজগুলো পাবেন:**  
> ১. এক পাতার ব্যবহারবিধি, **বাংলায়**, ছবিসহ।  
> ২. তারের ড্রয়িং ও ছবি।  
> ৩. ডিভাইস ও নেটওয়ার্কের তালিকা।  
> ৪. স্বাক্ষরসহ পরীক্ষার রিপোর্ট (SAT)।  
> ৫. রক্ষণাবেক্ষণের পরিকল্পনা: কী, কত দিন পর পর, কে করবে।  
> ৬. বন্ধ খামে পাসওয়ার্ড। মালিক গ্রাহক, আপনি নন।
>
> **সাপোর্ট চুক্তিতে (AMC)** স্পষ্ট লেখা থাকবে: কী কী অন্তর্ভুক্ত, কত দ্রুত সাড়া দেবেন (যেমন ৪ ঘণ্টায় উত্তর, ২ কর্মদিবসে সাইটে যাওয়া), কী অন্তর্ভুক্ত **নয়**, এবং মাসিক বা বার্ষিক দাম।
>
> **ভেবে দেখুন:** বছরে একটি বড় প্রজেক্টের চেয়ে প্রতি মাসে অল্প টাকা দেওয়া ২০ জন গ্রাহক আপনার জন্য বেশি নিশ্চিন্তের।

## Quiz

1. Which question in the site survey belongs into the contract?
2. Why should a pilot not be free?
3. What is the difference between FAT and SAT?
4. A new firmware is on 5 devices and one of them restarts every hour. Do you send it to all 100?
5. The server data grows too fast. What is the cheapest solution?

<details>
<summary>Answers (উত্তর)</summary>

1. "How will you know after 3 months that this was a good idea?" (৩ মাস পরে কীভাবে বুঝবেন যে এটি ভালো সিদ্ধান্ত ছিল?)
2. Free things get no attention. (বিনামূল্যের জিনিস গুরুত্ব পায় না।)
3. FAT is in your workshop, SAT is at the customer's site. (FAT আপনার ওয়ার্কশপে, SAT গ্রাহকের সাইটে।)
4. No. Stop, find the reason with the health report, repair, and start again with one device. (না। থামুন, health report দেখে কারণ খুঁজুন, ঠিক করে আবার একটি দিয়ে শুরু করুন।)
5. Send less: longer time between messages, or only changes. (কম পাঠান।)
</details>

**Next:** [Week 11: Ethics and sustainability](../week-11-ethics-and-sustainability/README.md)
