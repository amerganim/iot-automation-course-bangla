# Career guide: how to become a professional

[Course home](../README.md) · Before: [Week 16](../week-16-industry/README.md) · Next: [Portfolio and jobs](portfolio-and-jobs.md)

1. This page: the way from learner to professional
2. [Portfolio, jobs and freelancing](portfolio-and-jobs.md)
3. [40 interview questions with answers](interview-questions.md)

> **বাংলা:** এখানে তিনটি পাতা: শিক্ষার্থী থেকে পেশাদার হওয়ার পথ, পোর্টফোলিও ও চাকরি, এবং উত্তরসহ ৪০টি ইন্টারভিউ প্রশ্ন।

## 1. The honest answer

"After this course, can I automate everything?" **No. And nobody can.** A factory needs electricians, PLC programmers, mechanics, software developers and safety experts. A professional is not a person who knows everything. A professional:

- knows what they can do, and does it well
- knows what they cannot do, and knows whom to call
- tests, documents, and comes back when something is broken

| When | You can do this | You should not do this alone yet |
|---|---|---|
| After 16 weeks | monitoring and simple control for one farm, shop or machine. Dashboards, alarms, reports | PLC programs for dangerous machines, 400 V panels |
| After 1 year | small complete projects with an electrician. Read PLC data. Repair your own systems | a complete production line, safety systems |
| After 3 years | plan and lead projects, connect machines, PLC, database and ERP, train others | certified safety design without the special training |

> **বাংলা অনুবাদ**
>
> "এই কোর্সের পর কি আমি সবকিছু অটোমেট করতে পারব?" **না। কেউই একা পারে না।** একটি কারখানায় লাগে ইলেকট্রিশিয়ান, PLC প্রোগ্রামার, মেকানিক, সফটওয়্যার ডেভেলপার ও নিরাপত্তা বিশেষজ্ঞ। পেশাদার মানে সবজান্তা নয়। পেশাদার:
> - জানেন কী পারেন, এবং তা ভালোভাবে করেন
> - জানেন কী পারেন না, এবং কাকে ডাকতে হবে
> - পরীক্ষা করেন, লিখে রাখেন, আর কিছু নষ্ট হলে ফিরে আসেন
>
> **১৬ সপ্তাহ পরে:** একটি খামার, দোকান বা মেশিনের পর্যবেক্ষণ ও সহজ নিয়ন্ত্রণ, ড্যাশবোর্ড, অ্যালার্ম, রিপোর্ট। **১ বছর পরে:** ইলেকট্রিশিয়ানের সাথে ছোট সম্পূর্ণ প্রজেক্ট, PLC থেকে ডেটা পড়া। **৩ বছর পরে:** প্রজেক্ট পরিকল্পনা ও পরিচালনা, মেশিন, PLC, ডেটাবেস ও ERP যুক্ত করা, অন্যদের শেখানো।

## 2. Three ways to go

```mermaid
flowchart TD
    A[This course] --> B[IoT developer]
    A --> C[Automation engineer]
    A --> D[System integrator, own business]
    B --> E[Firmware, cloud, data]
    C --> F[PLC, HMI, SCADA, drives]
    D --> G[A little of all, customers, money]
```

| | IoT developer | Automation engineer | System integrator |
|---|---|---|---|
| Works with | ESP32, MQTT, Python, cloud | PLC, HMI, SCADA, VFD, sensors | customers, both worlds |
| Works where | tech company, remote | factory, machine supplier | own company |
| Learns next | C++, Linux, Docker, web, PCB | ladder logic, one PLC brand, drives, drawings | sales, prices, contracts |
| Good for you if | you love to write programs | you love machines | you love people and problems |

You do not have to decide today. Do the next 6 months, then choose.

> **বাংলা অনুবাদ**
>
> - **IoT ডেভেলপার:** ESP32, MQTT, Python, ক্লাউড। টেক কোম্পানিতে বা দূর থেকে কাজ। প্রোগ্রাম লিখতে ভালোবাসলে।
> - **অটোমেশন ইঞ্জিনিয়ার:** PLC, HMI, SCADA, VFD। কারখানা বা মেশিন সরবরাহকারীর কাছে। মেশিন ভালোবাসলে।
> - **সিস্টেম ইন্টিগ্রেটর (নিজের ব্যবসা):** সবকিছুর কিছুটা, সাথে গ্রাহক ও টাকা-পয়সা। মানুষ ও সমস্যা সমাধান ভালোবাসলে।
>
> আজই সিদ্ধান্ত নিতে হবে না। আগে সামনের ৬ মাস কাজ করুন, তারপর বেছে নিন।

## 3. Roadmap

**Months 1 to 6 after the course: build and show**

| Learn | Do | Proof |
|---|---|---|
| repeat Weeks 0 to 4 without looking | build 2 more small projects for real people | 3 projects on GitHub |
| PLC basics: ladder logic, timers, counters | [CODESYS](https://www.codesys.com) simulation, free. Or [OpenPLC](https://autonomylogic.com), free and open | a motor start-stop, a tank control, a traffic light |
| Python for data | reports from your own database | one before-and-after analysis |
| Reading drawings | copy a real panel drawing by hand | your own drawing in KiCad or on paper |

**Months 7 to 12: go to industry**

| Learn | Do | Proof |
|---|---|---|
| one PLC brand (Siemens or Delta) in a training center | buy a used small PLC, or practice there | certificate and your own test program |
| VFD, sensors 4–20 mA, pneumatics | help an electrician or a panel builder on 5 Saturdays | photos and a reference |
| SCADA: [Ignition Maker Edition](https://inductiveautomation.com/ignition/maker-edition) at home, free for private use | connect it to your ESP32 with Modbus or OPC UA | a screen with trend and alarm |
| Quotation, documents, customers | one small **paid** job | invoice and a happy customer |

**Years 2 and 3: become the person that people call**

- Choose **one industry** (garments, cold storage, water, farms) and learn its words and its problems.
- Lead a project from survey to support.
- Learn networks and security for industry (IEC 62443), and safety basics (IEC 60204-1, ISO 13849). Read about them before you need them.
- Teach somebody. Nothing makes you better.

> **বাংলা অনুবাদ**
>
> **কোর্সের পর ১ থেকে ৬ মাস, বানান ও দেখান:** না দেখে Week 0 থেকে 4 আবার করুন। আসল মানুষের জন্য আরও ২টি ছোট প্রজেক্ট। CODESYS (সিমুলেশন, বিনামূল্যে) বা OpenPLC দিয়ে PLC এর প্রাথমিক বিষয়। Python দিয়ে ডেটা রিপোর্ট। প্যানেলের ড্রয়িং পড়া।
>
> **৭ থেকে ১২ মাস, শিল্পে যান:** একটি PLC ব্র্যান্ড (Siemens বা Delta) প্রশিক্ষণ কেন্দ্রে শিখুন। VFD, 4–20 mA সেন্সর ও নিউম্যাটিক্স। ৫টি শনিবার একজন ইলেকট্রিশিয়ান বা প্যানেল নির্মাতাকে সাহায্য করুন। SCADA অনুশীলন করুন। একটি ছোট **পারিশ্রমিকের** কাজ করুন।
>
> **২য় ও ৩য় বছর, এমন মানুষ হোন যাকে সবাই ডাকে:** **একটি শিল্প** বেছে নিন (গার্মেন্টস, হিমাগার, পানি, খামার), তার ভাষা ও সমস্যা শিখুন। সার্ভে থেকে সাপোর্ট পর্যন্ত একটি প্রজেক্ট পরিচালনা করুন। শিল্পের নেটওয়ার্ক নিরাপত্তা (IEC 62443) ও মেশিনের নিরাপত্তার মূল বিষয় শিখুন। কাউকে শেখান, এতে নিজেরই সবচেয়ে বেশি লাভ।

## 4. Skill check

Give yourself points: **0** = never heard, **1** = I did it with help, **2** = I can do it alone, **3** = I can teach it.

| Skill | Goal after the course | Goal after 1 year | Me today |
|---|---|---|---|
| Measure with a multimeter | 2 | 3 | |
| Read a wiring drawing | 1 | 2 | |
| Program the ESP32 without blocking | 2 | 3 | |
| Sensor calibration | 2 | 3 | |
| Modbus RTU and TCP | 2 | 3 | |
| MQTT and topic plan | 2 | 3 | |
| Docker server, Grafana, Node-RED | 1 | 2 | |
| Security: passwords, TLS, updates | 1 | 2 | |
| Safe control: two limits, safe start, fault states | 2 | 3 | |
| Python for reports | 1 | 2 | |
| PLC ladder logic | 0 | 2 | |
| HMI and SCADA | 0 | 1 | |
| Motors, contactors, VFD | 1 | 2 | |
| Panel building with an electrician | 0 | 1 | |
| Site survey, offer, test report | 1 | 2 | |
| Explaining technology in simple words | 1 | 3 | |

Do this again every 3 months. Choose only the **two** weakest skills to work on.

> **বাংলা অনুবাদ**
>
> নিজেকে নম্বর দিন: **০** = কখনো শুনিনি, **১** = সাহায্য নিয়ে করেছি, **২** = একা পারি, **৩** = অন্যকে শেখাতে পারি। প্রতি ৩ মাসে আবার করুন। একবারে শুধু সবচেয়ে দুর্বল **দুটি** দক্ষতা নিয়ে কাজ করুন।

## 5. A week that works beside a job

8 hours per week are enough, if you do them **every** week:

| Day | Time | What |
|---|---|---|
| Two evenings | 2 × 1.5 h | learn one new thing, with notes in your own words |
| One evening | 1 h | repeat something old without looking |
| Friday | 3 h | build |
| Any day | 0.5 h | write: Git commit, photo, three sentences |
| Any day | 0.5 h | talk with one person from industry |

> **বাংলা:** সপ্তাহে ৮ ঘণ্টাই যথেষ্ট, যদি **প্রতি** সপ্তাহে করেন: দুই সন্ধ্যায় নতুন কিছু শেখা, এক সন্ধ্যায় পুরনো কিছু না দেখে আবার করা, শুক্রবার ৩ ঘণ্টা বানানো, আধা ঘণ্টা লেখা (Git, ছবি, তিনটি বাক্য), আর শিল্পের একজন মানুষের সাথে আধা ঘণ্টা কথা।

## 6. Free courses, and which certificates help

| What | Where | Cost |
|---|---|---|
| Introduction to IoT | [Cisco Networking Academy](https://www.netacad.com/courses/introduction-iot) | free |
| SCADA with Ignition, many short videos | [Inductive University](https://inductiveuniversity.com) | free |
| Siemens PLC training papers | [Siemens SCE](https://www.siemens.com/sce) | free to read |
| PLC simulation | [CODESYS](https://www.codesys.com) | free |
| AI on small devices | [Edge Impulse docs](https://docs.edgeimpulse.com) | free |
| MQTT explained | [HiveMQ MQTT Essentials](https://www.hivemq.com/mqtt/) | free |
| Many ESP32 examples | [Random Nerd Tutorials](https://randomnerdtutorials.com) | mostly free |
| Python for beginners | [W3Schools](https://www.w3schools.com/python/) | free |
| PLC courses with real machines | [BITAC](https://bitac.gov.bd) (government training center). Ask for the newest calendar | fee, ask |

**Which certificate is worth money?** In this order: (1) a PLC course where you touch real hardware, (2) a certificate of the brand that your customers use, (3) a cloud certificate, if you want to work as a developer. Be careful with old exams: the Azure IoT exam AZ-220 was closed in 2024, but practice tests are still sold.

A certificate opens the door. **Your projects decide if you may stay.**

> **বাংলা অনুবাদ**
>
> **বিনামূল্যে শিখুন:** Cisco এর Introduction to IoT, Inductive University (SCADA), Siemens এর প্রশিক্ষণের কাগজ, CODESYS সিমুলেশন, Edge Impulse, MQTT Essentials, Random Nerd Tutorials (ESP32), W3Schools (Python)। আসল মেশিনে PLC শিখতে সরকারি প্রতিষ্ঠান BITAC এর নতুন কোর্সের তালিকা জেনে নিন।
>
> **কোন সার্টিফিকেটে টাকা খরচ করবেন?** ১) যে PLC কোর্সে আসল হার্ডওয়্যারে হাত দেওয়া যায়, ২) আপনার গ্রাহকরা যে ব্র্যান্ড ব্যবহার করেন তার সার্টিফিকেট, ৩) ডেভেলপার হতে চাইলে ক্লাউড সার্টিফিকেট। পুরনো পরীক্ষায় সাবধান: Azure এর AZ-220 পরীক্ষা ২০২৪ সালেই বন্ধ হয়েছে, কিন্তু তার প্র্যাকটিস টেস্ট এখনো বিক্রি হয়।
>
> সার্টিফিকেট দরজা খোলে। **আপনি ভিতরে থাকবেন কি না, তা ঠিক করে আপনার প্রজেক্ট।**

## 7. English for engineers

You do not need perfect English. You need **clear** English. Learn these 20 minutes per day:

1. Read one page of a datasheet or a manual. Write 5 new words.
2. Write your Git messages and test reports in English.
3. Say your 10-minute project talk in English, record it, and listen to it.

The [word list](../reference/word-list.md) has all important words of this course in English and Bangla.

> **বাংলা:** নিখুঁত ইংরেজি লাগবে না, লাগবে **স্পষ্ট** ইংরেজি। দিনে ২০ মিনিট: ১) ডেটাশিট বা ম্যানুয়ালের এক পাতা পড়ে ৫টি নতুন শব্দ লিখুন। ২) Git মেসেজ ও টেস্ট রিপোর্ট ইংরেজিতে লিখুন। ৩) নিজের প্রজেক্টের উপস্থাপনা ইংরেজিতে বলে রেকর্ড করে শুনুন। কোর্সের সব শব্দ ইংরেজি ও বাংলায় [শব্দতালিকায়](../reference/word-list.md) আছে।

**Next:** [Portfolio, jobs and freelancing](portfolio-and-jobs.md)
