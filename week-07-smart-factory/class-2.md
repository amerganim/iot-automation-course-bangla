# Week 7, Class 2: SCADA, maintenance, motors and digital twin

[Back to Week 7](README.md) · Before: [Class 1](class-1.md)

**Today you will learn:**
- how your device talks to factory software
- how to calculate MTBF and MTTR
- what a VFD and a PID controller do
- what a digital twin is, with a working example
- the safety rules that protect your life

## 1. The languages of the factory network

| Language | Good for | Note |
|---|---|---|
| **Modbus TCP** | PLC, meter, drive, SCADA | very common and simple. No password, no encryption! |
| **OPC UA** | PLC to SCADA and MES | knows names, units and types. Has security. More work to set up |
| **MQTT** | many devices to a server or cloud | small and fast. You decide the names |
| **Profinet, EtherCAT, EtherNet/IP** | fast control inside a machine | the PLC engineer does this |

Modbus TCP is the same language as Modbus RTU from Week 2. The registers are the same. Only the cable is different: Ethernet or Wi-Fi in place of RS-485. The port number is **502**.

**A normal mix:** Modbus or OPC UA from the machine to a gateway in the factory, and MQTT with TLS from the gateway to the server.

> **বাংলা অনুবাদ**
>
> - **Modbus TCP:** PLC, মিটার, ড্রাইভ ও SCADA এর জন্য। খুব প্রচলিত ও সহজ। কিন্তু পাসওয়ার্ড বা এনক্রিপশন নেই!
> - **OPC UA:** PLC থেকে SCADA ও MES এর জন্য। নাম, একক ও ধরন জানে, নিরাপত্তাও আছে। তবে সেটআপে কাজ বেশি।
> - **MQTT:** অনেক ডিভাইস থেকে সার্ভার বা ক্লাউডের জন্য। ছোট ও দ্রুত।
> - **Profinet, EtherCAT:** মেশিনের ভিতরের দ্রুত নিয়ন্ত্রণের জন্য। এটি PLC ইঞ্জিনিয়ারের কাজ।
>
> Modbus TCP আর Week 2 এর Modbus RTU একই ভাষা, রেজিস্টারও একই। শুধু তার আলাদা: RS-485 এর বদলে ইথারনেট বা Wi-Fi। পোর্ট নম্বর **502**।
>
> **সাধারণ মিশ্রণ:** মেশিন থেকে কারখানার গেটওয়ে পর্যন্ত Modbus বা OPC UA, আর গেটওয়ে থেকে সার্ভার পর্যন্ত TLS সহ MQTT।

### Lab 7.2: Your ESP32 as a Modbus TCP device

1. Install the library `modbus-esp8266`. (The name says ESP8266, but it works on ESP32.)
2. Make `secrets.h` in the folder [w07_lab2_modbus_tcp_server](code/w07_lab2_modbus_tcp_server).
3. Upload [w07_lab2_modbus_tcp_server.ino](code/w07_lab2_modbus_tcp_server/w07_lab2_modbus_tcp_server.ino). The Serial Monitor shows the IP address.
4. Read it from your PC. Use your own address:

```powershell
python tools/modbus_tcp_read.py 192.168.0.120
```

**You should see** something like this:

```text
register 0 = 463
register 1 = 27
register 2 = 1
```

Register 0 is temperature × 10. So 463 = 46.3 °C.

**Look inside the program** [modbus_tcp_read.py](../tools/modbus_tcp_read.py). It has less than 60 lines, and it uses no library. Now you can write your own tools for any Modbus device.

> **বাংলা অনুবাদ**
>
> ১. `modbus-esp8266` লাইব্রেরি ইনস্টল করুন। নামে ESP8266 থাকলেও ESP32 তে চলে।  
> ২. `secrets.h` বানান।  
> ৩. আপলোড করুন, Serial Monitor এ IP ঠিকানা দেখাবে।  
> ৪. পিসি থেকে কমান্ডটি চালান। `register 0 = 463` মানে ৪৬.৩ ডিগ্রি।
>
> `modbus_tcp_read.py` ফাইলটি খুলে দেখুন। ৬০ লাইনেরও কম, কোনো লাইব্রেরি লাগে না। এখন আপনি যেকোনো Modbus ডিভাইসের জন্য নিজের টুল লিখতে পারবেন।

## 2. HMI and SCADA

**HMI** is the touch screen on one machine. **SCADA** is the program in the control room for the whole factory. SCADA shows pictures of the process, keeps history, makes alarms, and lets an operator give orders.

| Software | Note |
|---|---|
| Grafana + Node-RED (Week 3) | free. Good for watching. Not made for fast control |
| Ignition | professional. **Maker Edition** is free for learning at home, but not for business |
| WinCC, FactoryTalk, AVEVA | big companies use them. Expensive |

**A good alarm list** (this is also asked in interviews):
1. Every alarm needs an action. No action? Then it is only information.
2. Three levels are enough: *information, warning, critical*.
3. The operator must **confirm** an alarm. The system saves who and when.

> **বাংলা অনুবাদ**
>
> **HMI** হলো একটি মেশিনের টাচ স্ক্রিন। **SCADA** হলো পুরো কারখানার কন্ট্রোল রুমের প্রোগ্রাম। এটি প্রক্রিয়ার ছবি দেখায়, ইতিহাস রাখে, অ্যালার্ম দেয় এবং অপারেটরকে নির্দেশ দিতে দেয়।
>
> - **Grafana + Node-RED:** বিনামূল্যে, দেখার জন্য ভালো, কিন্তু দ্রুত নিয়ন্ত্রণের জন্য নয়।
> - **Ignition:** পেশাদার সফটওয়্যার। **Maker Edition** বাসায় শেখার জন্য বিনামূল্যে, কিন্তু ব্যবসায় ব্যবহার করা যাবে না।
> - **WinCC, FactoryTalk, AVEVA:** বড় কোম্পানিতে চলে, দামি।
>
> **ভালো অ্যালার্ম তালিকা:**  
> ১. প্রতিটি অ্যালার্মের একটি করণীয় থাকতে হবে।  
> ২. তিনটি স্তরই যথেষ্ট: তথ্য, সতর্কতা, জরুরি।  
> ৩. অপারেটর অ্যালার্ম **নিশ্চিত** করবেন, আর সিস্টেম লিখে রাখবে কে ও কখন করেছেন।

## 3. Maintenance with numbers

| Word | Meaning | Formula |
|---|---|---|
| **MTBF** | average time between two failures | run time ÷ number of failures |
| **MTTR** | average time to repair | repair time ÷ number of failures |

**Example.** In one month a machine ran 300 hours. It failed 3 times. All repairs together took 6 hours.

- MTBF = 300 ÷ 3 = **100 hours**
- MTTR = 6 ÷ 3 = **2 hours**
- The machine was ready 100 ÷ (100 + 2) = **98%** of the time

Now you can plan. MTBF is low? The machine needs better care or better parts. MTTR is high? Keep spare parts in the store and train the people.

**Condition-based maintenance in 4 steps:**
1. List all machines. Which one stops the **whole** line? Start there.
2. How does it usually fail? Bearing, belt, heat, oil?
3. Choose one sensor for this failure.
4. Decide **before** the alarm: who gets the message, and what must this person do?

> **বাংলা অনুবাদ**
>
> - **MTBF:** দুটি নষ্ট হওয়ার মাঝের গড় সময় = চলার সময় ÷ নষ্ট হওয়ার সংখ্যা।
> - **MTTR:** ঠিক করার গড় সময় = মেরামতের সময় ÷ নষ্ট হওয়ার সংখ্যা।
>
> **উদাহরণ:** এক মাসে মেশিন ৩০০ ঘণ্টা চলেছে, ৩ বার নষ্ট হয়েছে, মেরামতে মোট ৬ ঘণ্টা লেগেছে। MTBF = **১০০ ঘণ্টা**, MTTR = **২ ঘণ্টা**, মেশিন প্রস্তুত ছিল **৯৮%** সময়।
>
> MTBF কম হলে মেশিনের আরও যত্ন বা ভালো যন্ত্রাংশ দরকার। MTTR বেশি হলে খুচরা যন্ত্রাংশ মজুদ রাখুন এবং লোকদের প্রশিক্ষণ দিন।
>
> **অবস্থা দেখে রক্ষণাবেক্ষণের ৪ ধাপ:**  
> ১. সব মেশিনের তালিকা করুন। কোনটি বন্ধ হলে **পুরো** লাইন বন্ধ হয়? সেখান থেকে শুরু করুন।  
> ২. সাধারণত কীভাবে নষ্ট হয়? বেয়ারিং, বেল্ট, তাপ, নাকি তেল?  
> ৩. সেই সমস্যার জন্য একটি সেন্সর বেছে নিন।  
> ৪. অ্যালার্মের **আগেই** ঠিক করুন: মেসেজ কে পাবেন এবং তিনি কী করবেন?

## 4. Motors and the VFD

Most electricity in a factory goes into motors: pumps, fans, compressors.

| Starter | What it does |
|---|---|
| Direct (contactor) | full speed at once. High start current |
| Soft starter | starts slowly, then full speed |
| **VFD** (inverter) | any speed, soft start, protection. Often with Modbus inside |

**Why a VFD saves money.** For a fan or a centrifugal pump, the power goes down with the **third power** of the speed:

80% speed → 0.8 × 0.8 × 0.8 = **51% of the power**

Many fans run at full speed, and somebody closes a flap to get less air. That is like driving a car with the foot on the gas **and** on the brake. With a VFD you reduce the speed.

**Your chance:** almost every VFD has RS-485. With Lab 2.6 you can read speed, current, power, running hours and the fault code. No extra sensor is needed! Look for the register map in the VFD manual.

> **বাংলা অনুবাদ**
>
> কারখানার বেশিরভাগ বিদ্যুৎ যায় মোটরে: পাম্প, ফ্যান, কম্প্রেসর।
> - **সরাসরি (কন্টাক্টর):** একবারে পূর্ণ গতি, শুরুর কারেন্ট অনেক বেশি।
> - **সফট স্টার্টার:** ধীরে শুরু হয়, তারপর পূর্ণ গতি।
> - **VFD (ইনভার্টার):** যেকোনো গতি, ধীরে শুরু, সুরক্ষা। অনেকগুলোর ভিতরে Modbus থাকে।
>
> **VFD কেন টাকা বাঁচায়:** ফ্যান বা সেন্ট্রিফিউগাল পাম্পে গতি ৮০% করলে বিদ্যুৎ লাগে মাত্র **৫১%**। অনেক জায়গায় ফ্যান পূর্ণ গতিতে চলে আর ঢাকনা বন্ধ করে বাতাস কমানো হয়। এটি গাড়ির গ্যাস ও ব্রেক একসাথে চাপার মতো। VFD দিয়ে গতিই কমিয়ে দিন।
>
> **আপনার সুযোগ:** প্রায় সব VFD তে RS-485 থাকে। Lab 2.6 এর জ্ঞান দিয়ে গতি, কারেন্ট, বিদ্যুৎ, চলার ঘণ্টা ও ভুলের কোড পড়তে পারবেন। বাড়তি সেন্সর লাগবে না! VFD এর ম্যানুয়ালে রেজিস্টার ম্যাপ খুঁজুন।

## 5. PID: hold a value steady

An oven must stay at 180 °C. ON/OFF control jumps between 175 and 185. Often this is enough. If not, use **PID**.

Think about driving a car at 60 km/h:

| Part | You think | It looks at |
|---|---|---|
| **P** | "I am at 40. Far away! More gas." | the error now |
| **I** | "I am at 58 for a long time. A little more." | the error over time |
| **D** | "I am coming close very fast. Less gas now." | how fast the error changes |

**When do you need it?** Temperature of ovens and dyeing machines, water pressure with a VFD, speed of a conveyor.

**Good advice:** you do not have to write a PID. A VFD, a PLC and a cheap temperature controller already have one. Most have a button **auto-tune**. Your job is to know when it is wrong: the value swings up and down (P is too strong), or it never arrives (I is too weak).

> **বাংলা অনুবাদ**
>
> ওভেন ১৮০ ডিগ্রিতে রাখতে হবে। ON/OFF নিয়ন্ত্রণে তা ১৭৫ ও ১৮৫ এর মাঝে লাফায়। অনেক সময় এটাই যথেষ্ট, না হলে **PID** ব্যবহার করুন।
>
> ঘণ্টায় ৬০ কিমি বেগে গাড়ি চালানোর কথা ভাবুন:
> - **P:** "এখন ৪০, অনেক দূরে! গ্যাস বাড়াও।" এখনকার ভুল দেখে।
> - **I:** "অনেকক্ষণ ধরে ৫৮ তে আটকে আছি, আরেকটু বাড়াও।" দীর্ঘ সময়ের ভুল দেখে।
> - **D:** "খুব দ্রুত কাছে চলে আসছি, এখন কমাও।" ভুল কত দ্রুত বদলাচ্ছে তা দেখে।
>
> **পরামর্শ:** নিজে PID লিখতে হবে না। VFD, PLC ও সস্তা তাপমাত্রা কন্ট্রোলারে এটি আগে থেকেই থাকে, বেশিরভাগে **auto-tune** বোতামও আছে। আপনার কাজ হলো ভুল ধরা: মান ওপর-নিচ দুললে P বেশি, আর কখনো লক্ষ্যে না পৌঁছালে I কম।

## 6. Digital twin

A **digital twin** is a copy of a real machine inside the computer. Both get the same input. If the real machine behaves differently from the twin, something is wrong.

**Why is this better than a fixed limit?** A motor with little load should be at 45 °C. If it is at 55 °C, it is sick. A fixed limit of 80 °C sees nothing. The twin sees it, because it knows the load.

### Lab 7.3: A twin of a motor

No hardware is needed:

```powershell
python tools/digital_twin_motor.py
```

At minute 60 the cooling fan of the "real" motor gets blocked.

**You should see** (shortened):

```text
minute  55  load 80%  twin  52.7 C  real  53.0 C  difference  +0.3  ok
minute  60  load 80%  twin  54.1 C  real  54.9 C  difference  +0.8  ok
minute  65  load 80%  twin  55.2 C  real  58.6 C  difference  +3.5  ok
minute  70  load 30%  twin  54.7 C  real  60.8 C  difference  +6.1  ALARM
...
The fault started at minute 60. The twin found it at minute 67.
```

The real motor was only at about 60 °C. No normal limit would make an alarm. The twin found the problem after 7 minutes.

**How do you build a twin for a real machine?** Record load and temperature for some good days. Then change the three numbers in `MotorTwin` until the twin follows the real motor. Start with a simple model. A big 3D picture looks nice, but the **comparison** is the useful part.

> **বাংলা অনুবাদ**
>
> **ডিজিটাল টুইন** হলো কম্পিউটারের ভিতরে আসল মেশিনের একটি নকল। দুজনেই একই ইনপুট পায়। আসল মেশিন টুইন থেকে আলাদা আচরণ করলে বুঝতে হবে সমস্যা আছে।
>
> **নির্দিষ্ট সীমার চেয়ে এটি ভালো কেন?** কম লোডে মোটর ৪৫ ডিগ্রি থাকার কথা। ৫৫ ডিগ্রি হলে সেটি অসুস্থ। ৮০ ডিগ্রির সীমা কিছুই ধরতে পারবে না। টুইন ধরবে, কারণ সে লোড জানে।
>
> **ল্যাব:** ৬০ মিনিটে "আসল" মোটরের কুলিং ফ্যান আটকে যায়। তখন মোটর মাত্র প্রায় ৬০ ডিগ্রি, কোনো সাধারণ সীমা অ্যালার্ম দিত না। টুইন ৭ মিনিট পরেই সমস্যা ধরে ফেলে।
>
> **আসল মেশিনের টুইন বানাতে** কয়েকটি ভালো দিনের লোড ও তাপমাত্রা রেকর্ড করুন। তারপর `MotorTwin` এর তিনটি সংখ্যা বদলে মিলিয়ে নিন। সহজ মডেল দিয়ে শুরু করুন। বড় 3D ছবি দেখতে সুন্দর, কিন্তু **তুলনাটাই** আসল কাজের জিনিস।

## 7. Quality control with data

A bad piece at the end of the line is expensive. It already has all the work and material inside. So check **early**.

**A control chart** is a very old and very good tool:
1. Measure 20 to 30 good pieces, for example the weight of a cotton roll.
2. Calculate the mean and the spread (standard deviation).
3. Draw three lines: mean, mean + 3 × spread, mean − 3 × spread.
4. Put every new piece on the chart.

- A point outside the lines: **stop and look**.
- 7 points in a row on one side of the mean: something changes slowly. Repair it **before** pieces are bad.

This is the same idea as the anomaly detector from Week 5. Grafana can draw it.

> **বাংলা অনুবাদ**
>
> লাইনের শেষে খারাপ পিস পাওয়া দামি ভুল, কারণ তার ভিতরে সব পরিশ্রম ও মাল ঢুকে গেছে। তাই **আগেভাগে** পরীক্ষা করুন।
>
> **কন্ট্রোল চার্ট** একটি পুরনো কিন্তু দারুণ টুল:  
> ১. ২০ থেকে ৩০টি ভালো পিস মাপুন, যেমন সুতার রোলের ওজন।  
> ২. গড় ও ছড়িয়ে থাকার মান (standard deviation) বের করুন।  
> ৩. তিনটি লাইন আঁকুন: গড়, গড় + ৩ × spread, গড় − ৩ × spread।  
> ৪. প্রতিটি নতুন পিস চার্টে বসান।
>
> কোনো বিন্দু লাইনের বাইরে গেলে **থামুন ও দেখুন**। পরপর ৭টি বিন্দু গড়ের একই পাশে থাকলে কিছু একটা ধীরে বদলাচ্ছে, পিস খারাপ হওয়ার **আগেই** ঠিক করুন।

## 8. Safety: rules that protect your life

A factory is not a home lab. Every year people lose fingers and lives. Learn these rules by heart:

1. **Emergency stop is hard wiring.** The red button cuts the power directly with a safety relay. **Never** send an emergency stop over Wi-Fi, MQTT or an ESP32 program.
2. **Lock and tag (LOTO).** Before you touch a machine: turn off the main switch, put **your own lock** on it, hang a tag with your name, and test that it is really dead. Keep the key in your pocket.
3. **A machine that stands still can start.** Remote start is dangerous. Somebody can be inside. A remote start needs a loud warning and a local switch "local / remote".
4. **Guards stay on.** Never open a cover to put your sensor in.
5. **No loose clothes, no scarf, no gloves** near rotating parts. Wear safety shoes and glasses.
6. **Ask before you start.** Get a work permit from the safety officer. Never work alone in a panel.
7. **220 V and 400 V work** is for a licensed electrician.

If a customer says "just do it fast, we do not need this", go home. No contract is worth a hand.

> **বাংলা অনুবাদ**
>
> কারখানা বাসার ল্যাব নয়। প্রতি বছর মানুষ আঙুল হারায়, প্রাণও হারায়। নিয়মগুলো মুখস্থ করুন:  
> ১. **ইমার্জেন্সি স্টপ সরাসরি তারে।** লাল বোতাম সেফটি রিলে দিয়ে সরাসরি পাওয়ার কাটে। **কখনো** Wi-Fi, MQTT বা ESP32 এর প্রোগ্রাম দিয়ে ইমার্জেন্সি স্টপ করবেন না।  
> ২. **তালা ও ট্যাগ (LOTO)।** মেশিনে হাত দেওয়ার আগে মেইন সুইচ বন্ধ করুন, **নিজের তালা** লাগান, নামসহ ট্যাগ ঝুলান, এবং সত্যিই বন্ধ কি না পরীক্ষা করুন। চাবি নিজের পকেটে রাখুন।  
> ৩. **থেমে থাকা মেশিনও চালু হতে পারে।** দূর থেকে চালু করা বিপজ্জনক, ভিতরে কেউ থাকতে পারে। জোরে সতর্ক সংকেত এবং "local / remote" সুইচ থাকতে হবে।  
> ৪. **ঢাকনা খুলবেন না।** সেন্সর বসাতে কখনো সুরক্ষা ঢাকনা সরাবেন না।  
> ৫. ঘুরন্ত যন্ত্রের কাছে **ঢিলা কাপড়, ওড়না বা গ্লাভস নয়**। সেফটি জুতা ও চশমা পরুন।  
> ৬. **শুরুর আগে অনুমতি নিন।** সেফটি অফিসারের কাছ থেকে কাজের অনুমতি (work permit) নিন। প্যানেলে কখনো একা কাজ করবেন না।  
> ৭. **২২০ ও ৪০০ ভোল্টের কাজ** লাইসেন্সধারী ইলেকট্রিশিয়ানের।
>
> গ্রাহক যদি বলেন, "এসব লাগবে না, তাড়াতাড়ি করুন", তাহলে ফিরে আসুন। কোনো চুক্তির দাম একটি হাতের চেয়ে বেশি নয়।

## Quiz

1. Modbus TCP has no password. How do you protect it? (Think of Week 4.)
2. A machine ran 500 hours, failed 5 times, and all repairs took 10 hours. MTBF? MTTR?
3. A fan runs at 70% speed. How much of the power does it need?
4. Why can a digital twin find a fault that a fixed limit cannot find?
5. May you connect the emergency stop to MQTT?

<details>
<summary>Answers (উত্তর)</summary>

1. Put it in a separate machine network behind a firewall. (ফায়ারওয়ালের পিছনে আলাদা মেশিন নেটওয়ার্কে রাখুন।)
2. MTBF = 100 hours. MTTR = 2 hours. (১০০ ঘণ্টা ও ২ ঘণ্টা।)
3. 0.7 × 0.7 × 0.7 = 34%. (৩৪%।)
4. The twin knows the load, so it knows what is normal **now**. (টুইন লোড জানে, তাই **এই মুহূর্তে** কী স্বাভাবিক তা জানে।)
5. Never. It must be hard wiring with a safety relay. (কখনোই না। সেফটি রিলেসহ সরাসরি তারে হতে হবে।)
</details>

**Next:** [Week 8: Logistics and garments](../week-08-logistics-and-garments/README.md)
