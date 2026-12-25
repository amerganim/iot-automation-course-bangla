# Week 15: Analyse and present

[Back to the final project](README.md) · Before: [Week 14](week-14-test.md) · Next: [Week 16](../week-16-industry/README.md)

**This week you will:**
- answer one important question with your data
- write a report that people read
- give a 10-minute talk with a live demo
- put your project into your portfolio

| Day | What to do | Time |
|---|---|---|
| 1 | Get the data, answer the question | 3 h |
| 2 | Write the report | 3 h |
| 3 | Make the slides and a backup video | 3 h |
| 4 | Practice the talk 3 times | 2 h |
| 5 | Present it. Write down the questions | 2 h |
| 6 | Clean the GitHub page | 2 h |

> **বাংলা:** এই সপ্তাহে নিজের ডেটা দিয়ে একটি গুরুত্বপূর্ণ প্রশ্নের উত্তর দেবেন, একটি রিপোর্ট লিখবেন, লাইভ ডেমোসহ ১০ মিনিটের উপস্থাপনা দেবেন এবং প্রজেক্টটি পোর্টফোলিওতে রাখবেন।

## 1. One question, one answer

Analytics does not mean "many colorful graphs". It means: **one question that helps somebody to decide.**

| Project | Good question |
|---|---|
| Irrigation | How many liters per day did we use, before and after? |
| Cold shop freezer | How often and how long was it too warm? At which hour? |
| Machine counter | Which stop reason costs the most minutes? |
| Energy | What does the machine use when nobody works? |
| Pond | How many hours per night did the aerator really run? |

**Get the data:** in Grafana open the menu of a panel, then **Inspect > Data**. Turn off **Formatted data** and press **Download CSV**. You can open this file in Excel too.

**Compare before and after** with the course tool. Try it first with practice numbers:

```powershell
python tools/before_after.py --demo
```

**You should see:**

```text
Before: 7 full days, average 39.4  (lowest day 37.8, highest day 40.6)
After:  7 full days, average 33.2  (lowest day 31.8, highest day 34.0)
Change: -15.7 %
No day after the change looks like a day before it. This is a clear result.
```

Now with your own file. For a counter that only goes up (liters, kWh, pieces) add `--counter`:

```powershell
python tools/before_after.py liters.csv --change 2026-12-28 --counter
```

> **বাংলা অনুবাদ**
>
> বিশ্লেষণ মানে "অনেক রঙিন গ্রাফ" নয়। মানে: **এমন একটি প্রশ্ন, যার উত্তর কাউকে সিদ্ধান্ত নিতে সাহায্য করে।** যেমন: সেচে আগে ও পরে দিনে কত লিটার লেগেছে? ফ্রিজ কতবার, কতক্ষণ বেশি গরম ছিল? মেশিন থামার কোন কারণে সবচেয়ে বেশি সময় নষ্ট হয়?
>
> **ডেটা নিন:** Grafana তে প্যানেলের মেনু থেকে **Inspect > Data** এ যান, **Formatted data** বন্ধ করে **Download CSV** চাপুন। ফাইলটি Excel এও খোলে।
>
> **আগে ও পরে তুলনা করুন** কোর্সের টুল দিয়ে। প্রথমে `--demo` দিয়ে অনুশীলনের সংখ্যায় চালান। তারপর নিজের ফাইল দিন। যে সংখ্যা শুধু বাড়ে (লিটার, ইউনিট, পিস), তার জন্য `--counter` যোগ করুন।

## 2. Honest numbers

The tool above says "Measure longer" when some days look the same. Listen to it. Before you write "We save 20%", ask:

1. **Was something else different?** Rain, a holiday, another product, a new worker.
2. **Is it enough time?** 2 days are a story. 2 weeks are a result.
3. **How exact is my sensor?** If the error is 5%, then a change of 3% means nothing.
4. **What did I throw away?** Say it. "I did not use 1 January because of the power cut."

| Weak sentence | Strong sentence |
|---|---|
| "The system saves a lot of water." | "In 7 days with the system we used 33 liters per day, before 39. It did not rain in both weeks." |
| "It is 100% reliable." | "98.7% of the messages arrived. The rest was lost in one power cut." |

A technical customer trusts you **because** you say the limits.

> **বাংলা অনুবাদ**
>
> "২০% বাঁচাই" লেখার আগে জিজ্ঞেস করুন:  
> ১. **আর কিছু কি আলাদা ছিল?** বৃষ্টি, ছুটি, অন্য পণ্য, নতুন কর্মী।  
> ২. **সময় কি যথেষ্ট?** ২ দিন একটি গল্প, ২ সপ্তাহ একটি ফলাফল।  
> ৩. **সেন্সর কতটা নির্ভুল?** ভুল ৫% হলে ৩% পরিবর্তনের কোনো অর্থ নেই।  
> ৪. **কী বাদ দিয়েছি?** সেটাও বলুন।
>
> **দুর্বল বাক্য:** "সিস্টেমটি অনেক পানি বাঁচায়।" **শক্তিশালী বাক্য:** "সিস্টেমসহ ৭ দিনে গড়ে দিনে ৩৩ লিটার লেগেছে, আগে লাগত ৩৯। দুই সপ্তাহের কোনোটিতেই বৃষ্টি হয়নি।"
>
> সীমাবদ্ধতা বলেন **বলেই** কারিগরি গ্রাহক আপনাকে বিশ্বাস করেন।

## 3. The report

6 to 10 pages. Use [template 4](templates/4-final-report.md). Write the **summary first**: half a page with problem, solution, result, next step. Many people read only this.

**Rules for simple technical writing:**
1. Short sentences. One idea per sentence.
2. Every picture has a number and one sentence that says what we see.
3. Every number has a unit: not "33", but "33 liters per day".
4. Say what did **not** work, and what you learned.
5. Another person must be able to build it again from your report.

> **বাংলা অনুবাদ**
>
> ৬ থেকে ১০ পাতা, টেমপ্লেট ৪ দিয়ে। **আগে সারাংশ লিখুন**: আধা পাতায় সমস্যা, সমাধান, ফল, পরের ধাপ। অনেকে শুধু এটুকুই পড়েন।
>
> **সহজ কারিগরি লেখার নিয়ম:** ১) ছোট বাক্য, এক বাক্যে এক ধারণা। ২) প্রতিটি ছবির নম্বর ও এক বাক্যের ব্যাখ্যা। ৩) প্রতিটি সংখ্যার একক: "৩৩" নয়, "দিনে ৩৩ লিটার"। ৪) কী কাজ **করেনি** এবং কী শিখলেন তাও লিখুন। ৫) আপনার রিপোর্ট পড়ে অন্য কেউ যেন আবার বানাতে পারেন।

## 4. The 10-minute talk

Use [template 5](templates/5-presentation.md). The most important rule: **start with the person, not with the ESP32.**

Bad start: "My project uses an ESP32-S3 with a capacitive sensor and MQTT…"

Good start: "Karim has 600 plants. In April he was sick for three days. Two hundred plants died. Today I show you how his garden can water itself."

**The live demo:**
1. Show one thing only: for example, pull the sensor out of the wet soil, and the pump starts.
2. Test it one hour before, in the same room, with the same Wi-Fi.
3. Use your phone hotspot, not the Wi-Fi of the house.
4. Have a **video of 60 seconds** ready. If the demo fails, smile and show the video.

**Questions that people always ask. Prepare the answers:**

| Question | Prepare |
|---|---|
| What does it cost? | parts + your hours |
| What happens without internet? | show it! |
| Can somebody hack it? | your security points from Week 4 |
| How long does the battery or sensor live? | a number, or "I do not know yet, I will measure it" |
| Why not buy a finished product? | your honest difference |

**"I do not know, I will find out and write you"** is a professional answer. Never invent one.

> **বাংলা অনুবাদ**
>
> সবচেয়ে জরুরি নিয়ম: **ESP32 দিয়ে নয়, মানুষ দিয়ে শুরু করুন।** ভালো শুরু: "করিমের ৬০০টি গাছ আছে। এপ্রিলে তিনি তিন দিন অসুস্থ ছিলেন। দুইশ গাছ মারা গেল। আজ দেখাব তাঁর বাগান কীভাবে নিজেই পানি নিতে পারে।"
>
> **লাইভ ডেমো:** ১) শুধু একটি জিনিস দেখান। ২) এক ঘণ্টা আগে একই ঘরে পরীক্ষা করুন। ৩) নিজের ফোনের হটস্পট ব্যবহার করুন। ৪) **৬০ সেকেন্ডের একটি ভিডিও** তৈরি রাখুন। ডেমো ব্যর্থ হলে হেসে ভিডিওটি দেখান।
>
> **যে প্রশ্নগুলো সবাই করে:** খরচ কত? ইন্টারনেট না থাকলে কী হয়? কেউ কি হ্যাক করতে পারে? সেন্সর কত দিন টেকে? তৈরি জিনিস কেনেন না কেন? উত্তর আগে থেকে তৈরি রাখুন।
>
> **"জানি না, জেনে আপনাকে লিখব"**, এটি পেশাদার উত্তর। কখনো বানিয়ে বলবেন না।

## 5. Show it to the world

Your GitHub page is your best certificate. A company looks at it for 30 seconds. So the first screen of your `README.md` must have:

1. One sentence: what problem does it solve, for whom?
2. **One good photo** of the real device at the real place
3. One picture of the dashboard
4. The result with a number
5. How to build it (parts, wiring, program)
6. What you would do better next time

**Before you publish:** no passwords, no phone numbers, no faces without permission. Ask the user: "May I show your garden and this number?"

**Then write one short post** on LinkedIn or Facebook, in Bangla or English: problem, photo, result, link. This is how the first customers find you.

> **বাংলা অনুবাদ**
>
> GitHub পাতাটিই আপনার সেরা সার্টিফিকেট। কোম্পানি এটি দেখে ৩০ সেকেন্ড। তাই `README.md` এর প্রথম স্ক্রিনে রাখুন: ১) এক বাক্যে সমস্যা ও কার জন্য। ২) আসল জায়গায় আসল ডিভাইসের **একটি ভালো ছবি**। ৩) ড্যাশবোর্ডের ছবি। ৪) সংখ্যাসহ ফল। ৫) কীভাবে বানাতে হয়। ৬) পরেরবার কী আরও ভালো করবেন।
>
> **প্রকাশের আগে:** পাসওয়ার্ড, ফোন নম্বর বা অনুমতি ছাড়া কারও মুখ থাকবে না। ব্যবহারকারীর অনুমতি নিন।
>
> **তারপর LinkedIn বা Facebook এ ছোট একটি পোস্ট দিন:** সমস্যা, ছবি, ফল, লিংক। প্রথম গ্রাহকরা এভাবেই আপনাকে খুঁজে পান।

## Result of this week

- [ ] One question is answered with your own data
- [ ] [Report](templates/4-final-report.md) with an honest part "what did not work"
- [ ] [Talk](templates/5-presentation.md) given, questions written down
- [ ] GitHub page with photo, result and instructions
- [ ] The user keeps the system, or you took everything back

> **বাংলা:** সপ্তাহ শেষে: নিজের ডেটা দিয়ে একটি প্রশ্নের উত্তর, "কী কাজ করেনি" অংশসহ রিপোর্ট, দেওয়া হয়ে যাওয়া উপস্থাপনা, এবং ছবি ও ফলসহ GitHub পাতা। অভিনন্দন! আপনি এখন সমস্যা থেকে সমাধান পর্যন্ত পুরো পথ একবার হেঁটেছেন।

**Next:** [Week 16: Learn in a real factory](../week-16-industry/README.md)
