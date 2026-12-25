# Week 12: Choose and plan

[Back to the final project](README.md) · Next: [Week 13: Build](week-13-build.md)

**This week you will:**
- find a real person with a real problem
- write down exactly what the system must do
- draw the system and order the parts
- plan the next 3 weeks day by day

| Day | What to do | Time |
|---|---|---|
| 1 | Choose 3 ideas. Visit or call 3 people | 3 h |
| 2 | Take one idea. Write the proposal | 2 h |
| 3 | Requirements and system drawing | 3 h |
| 4 | Parts list. Order the parts today! | 2 h |
| 5 | Test the most difficult part alone | 3 h |
| 6 | Show the proposal to the user. Change it | 2 h |

> **বাংলা:** এই সপ্তাহে একজন আসল মানুষের আসল সমস্যা খুঁজবেন, সিস্টেম কী করবে তা স্পষ্ট করে লিখবেন, ছবি আঁকবেন, যন্ত্রাংশ অর্ডার করবেন এবং বাকি ৩ সপ্তাহের পরিকল্পনা করবেন।

## 1. Talk first, build later

Take the page with the 5 questions from [Week 1](../week-01-iot-foundations/class-2.md). Now go to a real person: a shop owner, a farmer, a factory technician, an uncle with a roof garden.

**Good questions:**
1. "Tell me about the last time this problem happened." (Real stories, not opinions.)
2. "What did it cost you? Time? Money?"
3. "What do you do today against it?"
4. "Who looks at it at night? On a holiday?"
5. "If this were solved, what would be different on Monday morning?"

**Bad question:** "Would you like a smart system?" Everybody says yes, because it is polite. Then nobody uses it.

**Listen 80% of the time.** Do not talk about sensors. Write down the exact words of the person. You will need them for your talk in Week 15.

> **বাংলা অনুবাদ**
>
> Week 1 এর ৫টি প্রশ্নের পাতাটি নিন। এবার আসল মানুষের কাছে যান: দোকানদার, কৃষক, কারখানার টেকনিশিয়ান, ছাদবাগান করা কোনো চাচা।
>
> **ভালো প্রশ্ন:**  
> ১. "শেষবার যখন এই সমস্যা হয়েছিল, সেই ঘটনাটা বলুন।"  
> ২. "এতে কত সময় বা টাকা গেছে?"  
> ৩. "এখন এটি সামলাতে কী করেন?"  
> ৪. "রাতে বা ছুটির দিনে কে দেখে?"  
> ৫. "সমস্যাটি না থাকলে সোমবার সকালে কী আলাদা হতো?"
>
> **খারাপ প্রশ্ন:** "আপনি কি একটি স্মার্ট সিস্টেম চান?" ভদ্রতা করে সবাই হ্যাঁ বলেন, পরে কেউ ব্যবহার করেন না।
>
> **৮০% সময় শুনুন।** সেন্সরের কথা বলবেন না। মানুষটির নিজের কথাগুলো হুবহু লিখে রাখুন, Week 15 এর উপস্থাপনায় লাগবে।

## 2. Requirements: must, should, not now

A requirement is a sentence that you can **test** with yes or no.

| Bad | Good |
|---|---|
| "The system is fast." | "The alarm is on the phone in less than 60 seconds." |
| "It measures the temperature well." | "The error is less than 1 °C, compared with a thermometer." |
| "It is reliable." | "It works 7 days without a person touching it." |
| "It saves water." | "It uses 20% less water than watering by hand in the same week." |

Now make three boxes:

- **Must:** without this, the project is useless. Maximum **5** points.
- **Should:** nice, if there is time.
- **Not now:** good ideas for version 2. Write them down, then forget them for 4 weeks.

The box "not now" is the most important one. It protects you from a project that never ends.

> **বাংলা অনুবাদ**
>
> চাহিদা (requirement) হলো এমন বাক্য যা হ্যাঁ বা না দিয়ে **পরীক্ষা করা যায়**।
> - খারাপ: "সিস্টেম দ্রুত।" ভালো: "৬০ সেকেন্ডের মধ্যে ফোনে অ্যালার্ম আসবে।"
> - খারাপ: "ভালো মাপে।" ভালো: "থার্মোমিটারের তুলনায় ভুল ১ ডিগ্রির কম।"
> - খারাপ: "নির্ভরযোগ্য।" ভালো: "কেউ হাত না দিলেও ৭ দিন চলবে।"
>
> **তিনটি বাক্স বানান:**
> - **Must (লাগবেই):** এটি ছাড়া প্রজেক্ট অর্থহীন। সর্বোচ্চ **৫টি**।
> - **Should (হলে ভালো):** সময় থাকলে।
> - **Not now (এখন নয়):** ভার্সন ২ এর ধারণা। লিখে রাখুন, তারপর ৪ সপ্তাহ ভুলে যান।
>
> "এখন নয়" বাক্সটিই সবচেয়ে জরুরি। এটি আপনাকে কখনো শেষ না হওয়া প্রজেক্ট থেকে বাঁচায়।

## 3. Draw the system

One picture with boxes and arrows. Write on every arrow: what goes there, and how.

```mermaid
flowchart TD
    S[Soil sensor] -->|0-3 V| E[ESP32-S3]
    T[Float switch] -->|on / off| E
    E -->|Wi-Fi, MQTT| V[Server]
    E -->|relay| P[Pump]
    V --> G[Dashboard]
    V --> H[Telegram<br>on the phone]
```

**Which network?** (from Week 2)

| Situation | Take |
|---|---|
| Good Wi-Fi at the place | Wi-Fi |
| 1 to 3 km without Wi-Fi, little data | LoRa |
| No Wi-Fi and far away | a mobile router with a SIM card |
| Factory machine with a meter or PLC | RS-485, Modbus |

**Which pins?** Use the pins of this course (see [Week 0](../week-00-basics/README.md)). Write a pin table **before** you connect anything.

> **বাংলা অনুবাদ**
>
> বাক্স ও তীর দিয়ে একটি ছবি আঁকুন। প্রতিটি তীরের পাশে লিখুন: কী যাচ্ছে এবং কীভাবে।
>
> **কোন নেটওয়ার্ক?** ভালো Wi-Fi থাকলে Wi-Fi। ১ থেকে ৩ কিমি দূরে, অল্প ডেটা হলে LoRa। Wi-Fi নেই ও দূরে হলে সিমওয়ালা রাউটার। কারখানার মিটার বা PLC হলে RS-485, Modbus।
>
> **কোন পিন?** এই কোর্সের পিনগুলোই ব্যবহার করুন। কিছু লাগানোর **আগেই** পিনের টেবিল লিখুন।

## 4. Parts and money

Use [template 2](templates/2-requirements.md). Three tips:

1. **Buy two of the cheap parts.** A sensor for 300 taka that breaks on Friday costs you a week.
2. **Order today.** Delivery is the most common reason for a late project.
3. **Do not forget the boring parts:** box, power supply, fuse, terminals, screws, cable. They often cost more than the sensor.

**How to estimate the price of your work:** write down your hours in all 4 weeks, honestly. After the project you know how long things take. This number is gold for your first offer to a customer.

> **বাংলা অনুবাদ**
>
> টেমপ্লেট ২ ব্যবহার করুন। তিনটি পরামর্শ:  
> ১. **সস্তা যন্ত্রাংশ দুটি করে কিনুন।** শুক্রবারে ৩০০ টাকার সেন্সর নষ্ট হলে এক সপ্তাহ নষ্ট হয়।  
> ২. **আজই অর্ডার দিন।** প্রজেক্ট দেরি হওয়ার সবচেয়ে সাধারণ কারণ ডেলিভারি।  
> ৩. **বিরক্তিকর জিনিস ভুলবেন না:** বাক্স, পাওয়ার সাপ্লাই, ফিউজ, টার্মিনাল, স্ক্রু, তার। এগুলোর দাম প্রায়ই সেন্সরের চেয়ে বেশি।
>
> **নিজের কাজের দাম বোঝার উপায়:** ৪ সপ্তাহে কত ঘণ্টা কাজ করলেন তা সৎভাবে লিখে রাখুন। গ্রাহককে প্রথম অফার দেওয়ার সময় এই সংখ্যা সোনার মতো দামি।

## 5. What can go wrong?

Every project has risks. Write the 5 biggest ones **now**, with a plan B.

| Risk | How likely? | Plan B |
|---|---|---|
| The sensor comes late | high | start with a potentiometer, it gives the same voltage |
| Wi-Fi at the place is weak | medium | measure it this week (Lab 2.1), take a mobile router |
| The user has no time | medium | fix two dates now |
| I break the only board | medium | buy a second one |
| My sensor is not exact enough | medium | compare with a good instrument on day 5 |

**Test the hardest part first.** On day 5 build only the part that you fear most. If it is impossible, you know it in Week 12 and not in Week 14.

> **বাংলা অনুবাদ**
>
> প্রতিটি প্রজেক্টে ঝুঁকি থাকে। সবচেয়ে বড় ৫টি **এখনই** লিখুন, সাথে বিকল্প পরিকল্পনা।
> - সেন্সর দেরিতে এলে: পটেনশিওমিটার দিয়ে শুরু করুন, একই রকম ভোল্টেজ দেয়।
> - জায়গায় Wi-Fi দুর্বল হলে: এই সপ্তাহেই মাপুন, দরকারে মোবাইল রাউটার।
> - ব্যবহারকারীর সময় না থাকলে: এখনই দুটি তারিখ ঠিক করুন।
> - একমাত্র বোর্ড নষ্ট হলে: আগেই আরেকটি কিনুন।
>
> **সবচেয়ে কঠিন অংশ আগে পরীক্ষা করুন।** যেটিকে সবচেয়ে ভয় পান, পঞ্চম দিনে শুধু সেটিই বানান। অসম্ভব হলে তা Week 12 তেই জানবেন, Week 14 তে নয়।

## Result of this week

- [ ] [Proposal](templates/1-proposal.md): one page, the user has read it
- [ ] [Requirements](templates/2-requirements.md): maximum 5 "must" points
- [ ] System drawing and pin table
- [ ] All parts are ordered
- [ ] The hardest part works alone on the table

> **বাংলা:** সপ্তাহ শেষে থাকবে: এক পাতার প্রস্তাব (ব্যবহারকারী পড়েছেন), সর্বোচ্চ ৫টি "লাগবেই" চাহিদা, সিস্টেমের ছবি ও পিনের টেবিল, অর্ডার করা যন্ত্রাংশ, এবং টেবিলে আলাদাভাবে চলা সবচেয়ে কঠিন অংশ।

**Next:** [Week 13: Build](week-13-build.md)
