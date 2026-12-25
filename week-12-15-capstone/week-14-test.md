# Week 14: Test and install

[Back to the final project](README.md) · Before: [Week 13](week-13-build.md) · Next: [Week 15: Present](week-15-present.md)

**This week you will:**
- try to break your own system
- check if your numbers are true
- install it at the real place
- let it run for 7 days and write a logbook

| Day | What to do | Time |
|---|---|---|
| 1 | Test at home, first half of the list | 3 h |
| 2 | Test at home, second half. Repair | 3 h |
| 3 | Compare the sensor with a good instrument | 2 h |
| 4 | Install at the real place. Start the 7 days | 4 h |
| 5 to 7 | Look at the data every day, write the logbook | 0.5 h per day |

> **বাংলা:** এই সপ্তাহে নিজের সিস্টেম ভাঙার চেষ্টা করবেন, সংখ্যাগুলো সত্যি কি না দেখবেন, আসল জায়গায় বসাবেন এবং ৭ দিন চালিয়ে একটি লগবুক লিখবেন।

## 1. Test at home first

At home a repair takes 5 minutes. At the customer it takes a day. So first make a list of tests. Every "must" from Week 12 needs at least one test, and every danger needs one too.

A test has three parts: **what I do, what must happen, what really happened.**

| # | I do this | This must happen | Result | Date |
|---|---|---|---|---|
| 1 | turn the power on | output is OFF, LED on in 30 s | OK | 28 Dec |
| 2 | pull the sensor cable | output OFF, alarm in 60 s | **not OK**, no alarm | 28 Dec |
| 2b | the same after the repair | output OFF, alarm in 60 s | OK | 29 Dec |

Look at line 2 and 2b. A test report with one honest "not OK" is worth more than a report with only "OK". It shows that you really tested.

Take the 8 torture tests from [Lab 10.3](../week-10-deployment-and-scale/class-1.md) and add your own. Use [template 3](templates/3-test-report.md).

> **বাংলা অনুবাদ**
>
> বাসায় মেরামত করতে লাগে ৫ মিনিট, গ্রাহকের কাছে লাগে এক দিন। তাই আগে পরীক্ষার তালিকা বানান। Week 12 এর প্রতিটি "লাগবেই" চাহিদার জন্য অন্তত একটি পরীক্ষা, আর প্রতিটি বিপদের জন্যও একটি।
>
> পরীক্ষার তিন অংশ: **আমি কী করি, কী হওয়া উচিত, আসলে কী হলো।**
>
> টেবিলের ২ ও ২b দেখুন। শুধু "OK" লেখা রিপোর্টের চেয়ে একটি সৎ "not OK" থাকা রিপোর্টের দাম বেশি। এতে বোঝা যায় আপনি সত্যিই পরীক্ষা করেছেন।
>
> Lab 10.3 এর ৮টি কঠিন পরীক্ষা নিন এবং নিজের গুলো যোগ করুন। টেমপ্লেট ৩ ব্যবহার করুন।

## 2. Is the number true?

A dashboard looks very scientific. But the number behind it can be wrong. So compare your sensor with a better instrument at **5 different points**.

**Example with a temperature sensor:**

| Good thermometer | My device | Error |
|---|---|---|
| 20.0 | 20.6 | +0.6 |
| 25.0 | 25.4 | +0.4 |
| 30.0 | 30.9 | +0.9 |
| 35.0 | 35.5 | +0.5 |
| 40.0 | 41.1 | +1.1 |

- Average error: (0.6 + 0.4 + 0.9 + 0.5 + 1.1) ÷ 5 = **+0.7 °C**
- Biggest error: **1.1 °C**

The sensor always shows a little too much. So subtract 0.7 in the program. Then the errors are −0.1, −0.3, +0.2, −0.2 and +0.4. The biggest error is now only **0.4 °C**.

Write in your report: "Compared with a good glass thermometer at 5 points on 30 December. Biggest error after correction: 0.4 °C." This is the language of professionals.

**No good instrument?** Use physics: ice with water is 0 °C. A bucket with a mark is 10 liters. A kitchen scale and water: 1 liter = 1 kg.

> **বাংলা অনুবাদ**
>
> ড্যাশবোর্ড দেখতে খুব বৈজ্ঞানিক লাগে, কিন্তু পেছনের সংখ্যা ভুল হতে পারে। তাই ভালো একটি যন্ত্রের সাথে **৫টি আলাদা বিন্দুতে** মিলিয়ে দেখুন।
>
> উদাহরণে গড় ভুল **+০.৭ ডিগ্রি**, সবচেয়ে বড় ভুল **১.১ ডিগ্রি**। সেন্সর সবসময় একটু বেশি দেখায়, তাই প্রোগ্রামে ০.৭ বিয়োগ করুন। তখন সবচেয়ে বড় ভুল মাত্র **০.৪ ডিগ্রি**।
>
> রিপোর্টে লিখুন: কোন যন্ত্রের সাথে, কয়টি বিন্দুতে, কোন তারিখে মিলিয়েছেন এবং ঠিক করার পর সবচেয়ে বড় ভুল কত। এটাই পেশাদারের ভাষা।
>
> **ভালো যন্ত্র নেই?** পদার্থবিজ্ঞান ব্যবহার করুন: বরফ মেশানো পানি ০ ডিগ্রি। দাগ দেওয়া বালতিতে ১০ লিটার। রান্নাঘরের পাল্লায় ১ লিটার পানি = ১ কেজি।

## 3. Install at the real place

**Pack the bag the evening before:** device, spare board with the program, sensor spare, multimeter, screwdrivers, cable ties, tape, labels, power bank, phone hotspot, printed user guide.

**At the place:**
1. Ask for permission again. Is it still a good time?
2. Power off before you touch old cables.
3. Mount the box: shadow, dry, reachable, not next to a motor.
4. Connect, close the box, take photos.
5. Measure the Wi-Fi in the health report. Better than −70 dBm?
6. Do the 5 most important tests **again, here**.
7. Explain it to the user in Bangla. Then the user does it alone, and you only watch.
8. Hang the user guide on the wall.

> **বাংলা অনুবাদ**
>
> **আগের সন্ধ্যায় ব্যাগ গোছান:** ডিভাইস, প্রোগ্রাম করা বাড়তি বোর্ড, বাড়তি সেন্সর, মাল্টিমিটার, স্ক্রু ড্রাইভার, টেপ, লেবেল, পাওয়ার ব্যাংক, ছাপানো ব্যবহারবিধি।
>
> **জায়গায় গিয়ে:** ১) আবার অনুমতি নিন। ২) পুরনো তারে হাত দেওয়ার আগে বিদ্যুৎ বন্ধ করুন। ৩) বাক্স ছায়ায়, শুকনো, হাতের নাগালে এবং মোটর থেকে দূরে বসান। ৪) ছবি তুলুন। ৫) health report এ Wi-Fi দেখুন, −৭০ dBm এর চেয়ে ভালো কি? ৬) সবচেয়ে জরুরি ৫টি পরীক্ষা **এখানেই আবার** করুন। ৭) বাংলায় বুঝিয়ে দিন, তারপর ব্যবহারকারী একা করবেন, আপনি শুধু দেখবেন। ৮) ব্যবহারবিধি দেয়ালে টাঙিয়ে দিন।

## 4. Seven days and a logbook

Now do **not** touch it for 7 days. Only look. Write every event:

| Date, time | What happened | What I did |
|---|---|---|
| 31 Dec, 02:10 | power cut, 25 minutes | nothing, it started again alone |
| 2 Jan, 11:00 | user cleaned the sensor | wrote it down |
| 3 Jan, 18:40 | alarm "tank is empty" | user filled the tank at 19:05 |

**How many messages arrived?** Count them. A device that sends every 30 seconds makes 7 × 24 × 60 × 2 = **20,160** messages in 7 days. Ask InfluxDB (open `http://localhost:8086`, Data Explorer, Script Editor):

```text
from(bucket: "iot")
  |> range(start: -7d)
  |> filter(fn: (r) => r._measurement == "telemetry" and r._field == "soil")
  |> count()
```

If you see 19,900, then 19,900 ÷ 20,160 = **98.7%** arrived. Now find out what happened to the rest: a long power cut? A restart?

> **বাংলা অনুবাদ**
>
> এবার ৭ দিন **হাত দেবেন না**, শুধু দেখবেন। প্রতিটি ঘটনা লিখুন: তারিখ ও সময়, কী হলো, আমি কী করলাম।
>
> **কতগুলো মেসেজ পৌঁছেছে?** গুনুন। প্রতি ৩০ সেকেন্ডে একটি হলে ৭ দিনে **২০,১৬০টি** হওয়ার কথা। InfluxDB কে উপরের প্রশ্নটি করুন। ১৯,৯০০ দেখালে **৯৮.৭%** পৌঁছেছে। বাকিগুলোর কী হলো খুঁজে বের করুন: লম্বা সময় বিদ্যুৎ ছিল না, নাকি রিস্টার্ট?

## 5. Repair without panic

You will find mistakes. Good! That is the job of this week.

1. Write the mistake down **before** you repair it.
2. Repair only this one thing.
3. Give the program a new number: `1.0.0` becomes `1.0.1`.
4. Do the failed test again, **and** the 3 most important other tests. A repair often breaks something else.
5. Commit in Git: `git commit -m "Fix: alarm when the sensor cable is out"`.

**No new functions now.** When the user says "Can it also…?", answer: "Great idea, I write it on the list for version 2."

> **বাংলা অনুবাদ**
>
> আপনি ভুল খুঁজে পাবেন। ভালো! এই সপ্তাহের কাজই সেটা।  
> ১. ঠিক করার **আগে** ভুলটি লিখে রাখুন।  
> ২. শুধু এই একটি জিনিস ঠিক করুন।  
> ৩. প্রোগ্রামের নতুন নম্বর দিন: `1.0.0` থেকে `1.0.1`।  
> ৪. ব্যর্থ পরীক্ষাটি **এবং** আরও ৩টি জরুরি পরীক্ষা আবার করুন। একটি মেরামতে প্রায়ই অন্য কিছু ভাঙে।  
> ৫. Git এ commit করুন।
>
> **এখন নতুন ফাংশন নয়।** ব্যবহারকারী "এটা কি আরও…?" বললে উত্তর দিন: "দারুণ ধারণা, ভার্সন ২ এর তালিকায় লিখে রাখছি।"

## Result of this week

- [ ] [Test report](templates/3-test-report.md) with dates and honest results
- [ ] Sensor compared at 5 points
- [ ] Installed, with photos
- [ ] The 7 days are running, the logbook has lines
- [ ] Every mistake has a commit in Git

> **বাংলা:** সপ্তাহ শেষে: তারিখসহ সৎ টেস্ট রিপোর্ট, ৫টি বিন্দুতে মেলানো সেন্সর, ছবিসহ স্থাপন, চলমান ৭ দিনের পরীক্ষা ও লগবুক, এবং প্রতিটি ভুল ঠিক করার জন্য Git এ একটি commit।

**Next:** [Week 15: Present](week-15-present.md)
