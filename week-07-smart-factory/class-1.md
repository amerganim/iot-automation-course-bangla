# Week 7, Class 1: Factory levels, 24 V sensors and OEE

[Back to Week 7](README.md) · Next: [Class 2](class-2.md)

**Today you will learn:**
- how a modern factory is built, level by level
- the difference between a PLC and an ESP32
- how to connect a 24 V sensor safely
- how to measure a machine with one number: OEE

## 1. The five levels of a factory

```mermaid
flowchart BT
    A[Level 0: sensors, motors, valves] --> B[Level 1: PLC controls the machine]
    B --> C[Level 2: HMI and SCADA show and operate]
    C --> D[Level 3: MES plans the production]
    D --> E[Level 4: ERP orders, money, stock]
```

| Level | Speed | Example |
|---|---|---|
| 0 Sensor | milliseconds | proximity sensor sees a piece |
| 1 PLC | milliseconds | stops the motor when the door opens |
| 2 HMI, SCADA | seconds | the operator changes the temperature |
| 3 MES | minutes | "Line 3 made 420 of 600 shirts" |
| 4 ERP | hours, days | "Order 1207 can be shipped on Sunday" |

**What is the problem in many factories?** Levels 0 and 1 work. Level 4 is in the office. But between them there is **paper**. A person writes numbers with a pen, and tomorrow somebody types them into Excel.

**Your job** as an IoT engineer is to close this gap. Not to replace the PLC.

> **বাংলা অনুবাদ**
>
> কারখানার পাঁচটি স্তর:
> - **স্তর ০:** সেন্সর, মোটর, ভালভ।
> - **স্তর ১:** PLC, যা মেশিন নিয়ন্ত্রণ করে।
> - **স্তর ২:** HMI ও SCADA, যা দেখায় ও চালাতে দেয়।
> - **স্তর ৩:** MES, যা উৎপাদনের পরিকল্পনা ও হিসাব রাখে।
> - **স্তর ৪:** ERP, যা অর্ডার, টাকা ও মজুদ দেখে।
>
> **অনেক কারখানার সমস্যা কী?** স্তর ০ ও ১ ঠিক আছে, স্তর ৪ অফিসে আছে। কিন্তু মাঝখানে শুধু **কাগজ**। একজন কলম দিয়ে সংখ্যা লেখেন, পরদিন আরেকজন তা Excel এ টাইপ করেন।
>
> IoT ইঞ্জিনিয়ার হিসেবে **আপনার কাজ** এই ফাঁকটি পূরণ করা, PLC কে সরানো নয়।

## 2. PLC or ESP32?

A **PLC** (Programmable Logic Controller) is a computer made for machines. It works for 10 to 20 years in heat, dust and electrical noise.

| | PLC | ESP32 |
|---|---|---|
| Price | about 8,000 to 25,000 taka and more | about 1,000 to 1,500 taka |
| Inputs | 24 V, protected | 3.3 V, easy to damage |
| Life in a factory | very long | needs a good box and protection |
| Every electrician can repair it | yes, there are many | no |
| Wi-Fi, cloud, dashboard | difficult or expensive | very easy |

**The rule of this course:** **the PLC controls, the ESP32 watches.** If a mistake can hurt a person or break a machine, use a PLC and safety relays. If you want data, alerts and dashboards, use an ESP32 or a gateway.

**PLC programs** often use **Ladder**. It looks like an electrical drawing. This is the most famous one, start and stop of a motor:

```text
      START                 STOP   OVERLOAD        MOTOR
|-----[  ]-------+----------[/]-------[/]-----------( )-----|
|                |                                          |
|     MOTOR      |                                          |
|-----[  ]-------+                                          |
```

Read it like this: the motor is ON when (START is pressed **or** the motor is already ON) **and** STOP is not pressed **and** there is no overload. So you press START one time, and the motor holds itself.

> **বাংলা অনুবাদ**
>
> **PLC** হলো মেশিনের জন্য বানানো কম্পিউটার। গরম, ধুলা ও বৈদ্যুতিক নয়েজের মধ্যেও ১০ থেকে ২০ বছর চলে। এর ইনপুট ২৪ ভোল্টের এবং সুরক্ষিত। অনেক ইলেকট্রিশিয়ান এটি ঠিক করতে পারেন। কিন্তু Wi-Fi, ক্লাউড ও ড্যাশবোর্ড কঠিন বা দামি। ESP32 সস্তা এবং এসব কাজে খুব সহজ, তবে সহজেই নষ্ট হয়।
>
> **এই কোর্সের নিয়ম:** **PLC নিয়ন্ত্রণ করে, ESP32 দেখে।** ভুল হলে যদি মানুষ আহত হয় বা মেশিন ভাঙে, তাহলে PLC ও সেফটি রিলে ব্যবহার করুন। ডেটা, অ্যালার্ট ও ড্যাশবোর্ড চাইলে ESP32 বা গেটওয়ে ব্যবহার করুন।
>
> PLC প্রোগ্রাম প্রায়ই **ল্যাডার** ভাষায় লেখা হয়, যা দেখতে বৈদ্যুতিক চিত্রের মতো। উপরের চিত্রটি পড়ুন এভাবে: মোটর চালু থাকবে যদি (START চাপা হয় **অথবা** মোটর আগে থেকেই চালু থাকে) **এবং** STOP চাপা না থাকে **এবং** ওভারলোড না থাকে। তাই START একবার চাপলেই মোটর নিজেকে ধরে রাখে।

**Learn PLC for free:** [CODESYS](https://www.codesys.com) is free to download and can simulate a PLC on your PC. Delta PLCs are common in Bangladesh. Get the program ISPSoft from the official [Delta website](https://www.deltaww.com). If you want factory work, spend one extra month on PLC after this course.

> **বাংলা:** CODESYS বিনামূল্যে নামিয়ে পিসিতেই PLC সিমুলেশন করা যায়। বাংলাদেশে Delta PLC অনেক চলে, এর ISPSoft প্রোগ্রাম Delta এর অফিসিয়াল সাইট থেকে নিন। কারখানায় কাজ করতে চাইলে এই কোর্সের পর আরও এক মাস PLC শিখুন।

## 3. 24 V sensors and the optocoupler

Industry uses **24 V DC**. It is stronger against noise than 3.3 V, and not dangerous like 220 V.

**Common sensors:**

| Sensor | Sees | Use |
|---|---|---|
| Inductive | metal, 2 to 15 mm away | counts metal parts, gear teeth |
| Capacitive | everything, also plastic and liquid | level of grain in a tank |
| Photoelectric | an object that blocks or reflects light | counts boxes on a conveyor |
| Limit switch | touch | door closed, end of travel |

**Three wires, three colors:** brown = +24 V, blue = 0 V, black = signal.

**PNP and NPN.** This confuses everybody at first. It is easy:

| Type | When it sees something, the black wire goes to | Common in |
|---|---|---|
| **PNP** | **+24 V** | machines from Europe |
| **NPN** | **0 V** | many machines from Asia |

**Test with a multimeter:** put the black probe on blue (0 V) and the red probe on the black wire. Hold metal in front. Does it show 24 V? Then it is PNP.

**24 V kills the ESP32.** Between them we put an **optocoupler**. Inside is a small LED and a light sensor. The 24 V side turns on the LED. The 3.3 V side sees the light. There is no electrical connection, only light!

| | PNP sensor | NPN sensor |
|---|---|---|
| Module input + | black (signal) | brown (+24 V) |
| Module input − | blue (0 V) | black (signal) |
| Module output | GPIO and GND | GPIO and GND |

Buy an optocoupler **module** for 24 V input. It has the right resistors inside. Read its manual: with many modules the output is LOW when the sensor is active.

> **বাংলা অনুবাদ**
>
> শিল্পকারখানায় **২৪ ভোল্ট DC** ব্যবহার হয়। এটি ৩.৩ ভোল্টের চেয়ে নয়েজে বেশি টেকসই, আবার ২২০ ভোল্টের মতো বিপজ্জনক নয়।
>
> **সাধারণ সেন্সর:** ইন্ডাকটিভ (ধাতু দেখে), ক্যাপাসিটিভ (প্লাস্টিক ও তরলসহ সব দেখে), ফটোইলেকট্রিক (আলো আটকালে বোঝে), লিমিট সুইচ (ছোঁয়া লাগলে বোঝে)।
>
> **তিনটি তার:** বাদামি = +২৪ ভোল্ট, নীল = ০ ভোল্ট, কালো = সিগন্যাল।
>
> **PNP ও NPN:** কিছু শনাক্ত করলে PNP এর কালো তার **+২৪ ভোল্টে** যায়, আর NPN এর কালো তার **০ ভোল্টে** যায়। ইউরোপের মেশিনে PNP বেশি, এশিয়ার অনেক মেশিনে NPN।
>
> **মাল্টিমিটার দিয়ে পরীক্ষা:** কালো প্রোব নীল তারে, লাল প্রোব কালো তারে ধরুন। সেন্সরের সামনে ধাতু আনুন। ২৪ ভোল্ট দেখালে সেটি PNP।
>
> **২৪ ভোল্ট ESP32 নষ্ট করে দেয়।** তাই মাঝখানে **অপটোকাপলার** দিই। এর ভিতরে একটি ছোট LED ও একটি আলো সেন্সর থাকে। ২৪ ভোল্টের দিক LED জ্বালায়, ৩.৩ ভোল্টের দিক সেই আলো দেখে। কোনো বৈদ্যুতিক সংযোগ নেই, শুধু আলো!
>
> ২৪ ভোল্ট ইনপুটের তৈরি **মডিউল** কিনুন, এতে সঠিক রেজিস্টর থাকে। ম্যানুয়াল পড়ুন: অনেক মডিউলে সেন্সর সক্রিয় হলে আউটপুট LOW হয়।

## 4. OEE: one number for one machine

A manager asks: "Is this machine used well?" **OEE** (Overall Equipment Effectiveness) answers with three questions:

| Part | Question | Formula |
|---|---|---|
| **A**vailability | Did it run when it should run? | run time ÷ planned time |
| **P**erformance | Did it run at full speed? | best time per piece × pieces ÷ run time |
| **Q**uality | Were the pieces good? | good pieces ÷ all pieces |

**OEE = A × P × Q**

**Worked example.** One shift has 480 planned minutes. The machine ran 420 minutes. The best speed is 1 piece in 2 seconds. It made 11,000 pieces, and 10,780 were good.

- A = 420 ÷ 480 = **87.5%**
- P = (2 × 11,000) ÷ (420 × 60) = 22,000 ÷ 25,200 = **87.3%**
- Q = 10,780 ÷ 11,000 = **98.0%**
- OEE = 0.875 × 0.873 × 0.98 = **74.9%**

Every single number looks good. Together, the factory loses **one quarter** of the machine! In this shift a perfect machine makes 14,400 good pieces. We got 10,780. So 3,620 pieces are missing.

People often call 85% a very good OEE. A study of one garment factory in Bangladesh from 2007 found 59%. Do not compare with other factories. Compare the machine with **itself, last month**.

> **বাংলা অনুবাদ**
>
> ম্যানেজার জানতে চান: "মেশিনটি কি ভালোভাবে ব্যবহার হচ্ছে?" **OEE** তিনটি প্রশ্ন দিয়ে উত্তর দেয়:
> - **Availability:** যখন চলার কথা তখন চলেছে? = চলার সময় ÷ পরিকল্পিত সময়
> - **Performance:** পূর্ণ গতিতে চলেছে? = প্রতি পিসের সেরা সময় × পিস ÷ চলার সময়
> - **Quality:** পিসগুলো ভালো ছিল? = ভালো পিস ÷ মোট পিস
>
> **উদাহরণ:** এক শিফটে ৪৮০ মিনিট চলার কথা, চলেছে ৪২০ মিনিট। সেরা গতি ২ সেকেন্ডে ১ পিস। মোট ১১,০০০ পিস, ভালো ১০,৭৮০।
> - A = ৮৭.৫%, P = ৮৭.৩%, Q = ৯৮.০%
> - OEE = **৭৪.৯%**
>
> আলাদাভাবে প্রতিটি সংখ্যা ভালো দেখায়। কিন্তু একসাথে কারখানা মেশিনের **চার ভাগের এক ভাগ** হারাচ্ছে! নিখুঁত মেশিন এই শিফটে ১৪,৪০০ পিস দিত, পেয়েছি ১০,৭৮০। ৩,৬২০ পিস কম।
>
> ৮৫% কে সাধারণত খুব ভালো OEE বলা হয়। ২০০৭ সালে বাংলাদেশের একটি গার্মেন্টস কারখানার গবেষণায় ৫৯% পাওয়া গিয়েছিল। অন্য কারখানার সাথে তুলনা করবেন না। মেশিনটিকে তার **নিজের গত মাসের** সাথে তুলনা করুন।

### Lab 7.1: Production counter with OEE

![Wiring for the production counter](images/production.svg)

1. Connect button 1 between **GPIO 7** and GND. Every press is one piece.
2. Connect button 2 between **GPIO 47** and GND. Every press is one bad piece.
3. Connect a switch (or a wire) between **GPIO 6** and GND. Closed = the machine is running.
4. Upload [w07_lab1_production_oee.ino](code/w07_lab1_production_oee/w07_lab1_production_oee.ino).
5. Close the switch. Press button 1 about every 2 seconds. Press button 2 sometimes. Open the switch for 10 seconds.

**You should see** a report every 5 seconds in this form:

```text
RUN   total 14  bad 1  |  A 89%  P 70%  Q 93%  OEE 58%
```

6. Watch what happens to **A** when you open the switch, to **P** when you press slowly, and to **Q** when you press the reject button.

**Before this goes to a real machine:** connect it to the server from Week 3. Send `total`, `bad` and `running` in the telemetry message. Then Grafana makes the graphs for every shift.

> **বাংলা অনুবাদ**
>
> ১. **GPIO 7** ও GND এর মাঝে প্রথম বোতাম: প্রতি চাপে এক পিস।  
> ২. **GPIO 47** ও GND এর মাঝে দ্বিতীয় বোতাম: প্রতি চাপে একটি খারাপ পিস।  
> ৩. **GPIO 6** ও GND এর মাঝে একটি সুইচ: বন্ধ থাকলে মেশিন চলছে।  
> ৪. কোড আপলোড করুন।  
> ৫. সুইচ বন্ধ করে প্রায় ২ সেকেন্ড পর পর প্রথম বোতাম চাপুন, মাঝে মাঝে দ্বিতীয়টি। তারপর ১০ সেকেন্ডের জন্য সুইচ খুলুন।
>
> লক্ষ করুন: সুইচ খুললে **A** কমে, ধীরে চাপলে **P** কমে, আর খারাপ পিসের বোতাম চাপলে **Q** কমে।

## 5. Make an old machine smart

Old machines have no network. Some are 20 years old, and nobody has the drawings. Never cut wires inside the machine's control. You can lose the warranty, and you can cause an accident. **Listen from outside:**

| You want to know | Sensor outside | Price idea |
|---|---|---|
| Is it running? | current clamp (CT) around one motor cable | low |
| Running, waiting or fault? | light sensors on the green, yellow and red tower light | very low |
| How many pieces? | photoelectric sensor at the exit | medium |
| Is it healthy? | vibration and temperature on the motor body | medium |

**Find the reason of every stop.** The sensor knows that the machine stopped, but not **why**. Give the operator a small panel with 5 buttons: *no material, broken needle or tool, machine fault, quality problem, break*. After one month you know the biggest problem. Usually 2 or 3 reasons make most of the lost time.

**Be fair to people.** Tell the workers what you measure and why. OEE measures a **machine and a system**, not a person. If workers fear it, they will find a way to cheat the sensor.

> **বাংলা অনুবাদ**
>
> পুরনো মেশিনে নেটওয়ার্ক থাকে না। মেশিনের কন্ট্রোলের ভিতরে কখনো তার কাটবেন না। এতে ওয়ারেন্টি যাবে, দুর্ঘটনাও হতে পারে। **বাইরে থেকে শুনুন:**
> - **চলছে কি না:** মোটরের একটি তারে কারেন্ট ক্ল্যাম্প (CT)।
> - **চলছে, অপেক্ষা করছে, না সমস্যা:** সবুজ, হলুদ ও লাল বাতিতে আলোর সেন্সর।
> - **কত পিস:** বের হওয়ার পথে ফটোইলেকট্রিক সেন্সর।
> - **ভালো আছে কি না:** মোটরের গায়ে কম্পন ও তাপমাত্রার সেন্সর।
>
> **প্রতিটি থামার কারণ জানুন।** সেন্সর জানে মেশিন থেমেছে, কিন্তু **কেন** তা জানে না। অপারেটরকে ৫টি বোতামের ছোট প্যানেল দিন: মাল নেই, সুই বা যন্ত্রাংশ ভাঙা, মেশিনের সমস্যা, মানের সমস্যা, বিরতি। এক মাস পর সবচেয়ে বড় সমস্যাটি জেনে যাবেন। সাধারণত ২ বা ৩টি কারণেই বেশিরভাগ সময় নষ্ট হয়।
>
> **মানুষের প্রতি ন্যায্য হোন।** কী মাপছেন এবং কেন, তা শ্রমিকদের বলুন। OEE মাপে **মেশিন ও ব্যবস্থা**, মানুষকে নয়। শ্রমিক ভয় পেলে সেন্সরকে ফাঁকি দেওয়ার উপায় খুঁজবেন।

## Quiz

1. Which level is between the PLC and the MES?
2. A safety door must stop a press. PLC or ESP32?
3. A sensor's black wire shows 24 V when metal is near. PNP or NPN?
4. A = 90%, P = 80%, Q = 95%. What is the OEE?
5. How can you know that a machine is running without opening its control box?

<details>
<summary>Answers (উত্তর)</summary>

1. HMI and SCADA (level 2). (HMI ও SCADA।)
2. A PLC with safety relays. Never the ESP32. (সেফটি রিলেসহ PLC। কখনোই ESP32 নয়।)
3. PNP.
4. 0.9 × 0.8 × 0.95 = 68.4%. (৬৮.৪%।)
5. With a current clamp, a vibration sensor or a light sensor on the tower light. (কারেন্ট ক্ল্যাম্প, কম্পন সেন্সর অথবা বাতির আলো সেন্সর দিয়ে।)
</details>

**Next:** [Class 2: SCADA, maintenance, motors and digital twin](class-2.md)
