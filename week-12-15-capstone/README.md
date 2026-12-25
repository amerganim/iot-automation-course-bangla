# Weeks 12 to 15: Final project

[Course home](../README.md) · Before: [Week 11](../week-11-ethics-and-sustainability/README.md) · Next: [Week 16](../week-16-industry/README.md)

**Goal:** You build one complete IoT system for a **real person with a real problem**. After 4 weeks you have a working device, a dashboard, a report and a talk. This is the best page in your portfolio.

> **বাংলা অনুবাদ**
>
> **লক্ষ্য:** **আসল মানুষের আসল সমস্যার** জন্য আপনি একটি সম্পূর্ণ IoT সিস্টেম বানাবেন। ৪ সপ্তাহ পরে আপনার হাতে থাকবে একটি চালু ডিভাইস, একটি ড্যাশবোর্ড, একটি রিপোর্ট ও একটি উপস্থাপনা। এটিই হবে আপনার পোর্টফোলিওর সেরা পাতা।

## The plan for 4 weeks

| Week | Work | Result at the end | Guide |
|---|---|---|---|
| 12 | choose and plan | one-page proposal, parts are ordered | [Week 12: Plan](week-12-plan.md) |
| 13 | build | the first real data is on the dashboard | [Week 13: Build](week-13-build.md) |
| 14 | test and install | it runs 7 days, test report | [Week 14: Test](week-14-test.md) |
| 15 | analyse and present | report and a 10-minute talk | [Week 15: Present](week-15-present.md) |

> **বাংলা:** সপ্তাহ ১২: বেছে নেওয়া ও পরিকল্পনা। সপ্তাহ ১৩: বানানো। সপ্তাহ ১৪: পরীক্ষা ও স্থাপন। সপ্তাহ ১৫: বিশ্লেষণ ও উপস্থাপনা। প্রতি সপ্তাহের শেষে একটি নির্দিষ্ট ফল থাকবে।

## What must be inside?

| # | Part | Minimum | Better |
|---|---|---|---|
| 1 | Edge device | 1 ESP32, 1 sensor, 1 output | 2 or more devices |
| 2 | Decision on the device | a rule with two limits, works without internet | the [professional template](../week-10-deployment-and-scale/class-1.md) |
| 3 | Data transfer | MQTT to your server | offline queue, LoRa or Modbus |
| 4 | Remote monitoring | a Grafana dashboard | an alert on the phone |
| 5 | Analytics | one question answered with your own data | a forecast or a small AI model |
| 6 | Security | own passwords, no secrets on GitHub | TLS, one user per device |
| 7 | Documents | README, wiring, parts list, test report | user guide in Bangla |
| 8 | Presentation | 10 minutes with a live demo | a video |

> **বাংলা অনুবাদ**
>
> আপনার প্রজেক্টে ৮টি অংশ থাকবে:  
> ১. এজ ডিভাইস: অন্তত ১টি ESP32, ১টি সেন্সর, ১টি আউটপুট।  
> ২. ডিভাইসেই সিদ্ধান্ত: দুই সীমার নিয়ম, ইন্টারনেট ছাড়াও চলে।  
> ৩. ডেটা পাঠানো: MQTT দিয়ে সার্ভারে।  
> ৪. দূর থেকে দেখা: Grafana ড্যাশবোর্ড।  
> ৫. বিশ্লেষণ: নিজের ডেটা দিয়ে অন্তত একটি প্রশ্নের উত্তর।  
> ৬. নিরাপত্তা: নিজের পাসওয়ার্ড, GitHub এ কোনো গোপন তথ্য নয়।  
> ৭. কাগজপত্র: README, তারের ছবি, যন্ত্রাংশের তালিকা, পরীক্ষার রিপোর্ট।  
> ৮. উপস্থাপনা: লাইভ ডেমোসহ ১০ মিনিট।

## Twelve project ideas

Level 1 is easy, level 3 is hard. For a first project take level 1 or 2.

| # | Project | Who needs it? | Labs to start from | Level |
|---|---|---|---|---|
| 1 | Water tank and pump manager for a building | every building owner | 6.2, 7.1 | 1 |
| 2 | Temperature and power alarm for a shop freezer | food and medicine shops | 1.5, 3.3, 8.2 | 1 |
| 3 | Smart irrigation with weather forecast | nursery, roof garden, greenhouse | 6.1, 6.2, 6.3 | 2 |
| 4 | Soil monitoring of 3 fields with LoRa | pump owner, large farm | 2.4, 2.5, 6.1 | 2 |
| 5 | Poultry house guard: heat, humidity, power cut | poultry farmer | 1.5, 3.3, 6.2 | 2 |
| 6 | Fish pond guard: is the aerator running at night? | fish farmer | 7.1, 3.3 | 2 |
| 7 | Cold chain logger for a transport box | pharmacy, ice cream seller | 8.2 | 2 |
| 8 | Output counter with OEE for one line | small factory | 7.1, 8.3 | 2 |
| 9 | Energy monitor with cost per piece | workshop, small factory | 2.6, 9.1 | 3 |
| 10 | Machine health with vibration | factory maintenance | 5.1, 5.3, 7.3 | 3 |
| 11 | Animal collar that learns normal movement | dairy farm | 5.2, 5.3 | 3 |
| 12 | Yield forecast or pest photos from a drone | large farm, research | Week 5 | 3 |

**Careful with number 12:** one harvest gives only one yield number per year, so you need data from many years. For a drone you need permission. These are good topics for a research team, but not for a 4-week project.

> **বাংলা অনুবাদ**
>
> লেভেল ১ সহজ, লেভেল ৩ কঠিন। প্রথম প্রজেক্টের জন্য লেভেল ১ বা ২ নিন। যেমন: ভবনের পানির ট্যাংক ও পাম্প, দোকানের ফ্রিজের তাপমাত্রা ও বিদ্যুৎ অ্যালার্ম, আবহাওয়া দেখে সেচ, LoRa দিয়ে ৩ জমির মাটি পর্যবেক্ষণ, মুরগির ঘরের পাহারাদার, রাতে মাছের পুকুরের এয়ারেটর চলছে কি না, কোল্ড চেইন লগার, একটি লাইনের OEE।
>
> **১২ নম্বরে সাবধান:** এক মৌসুমে ফলনের মাত্র একটি সংখ্যা পাওয়া যায়, তাই অনেক বছরের ডেটা লাগে। আর ড্রোন ওড়াতে অনুমতি লাগে। গবেষক দলের জন্য ভালো বিষয়, কিন্তু ৪ সপ্তাহের প্রজেক্ট নয়।

## Check yourself: 100 points

| Topic | Points |
|---|---|
| You talked with the user and know what success means | 10 |
| Clean and safe hardware, in a box | 15 |
| Program: safe start, two limits, works without internet | 20 |
| Data, dashboard and alarm | 15 |
| Security | 10 |
| Tests, written down with date and result | 10 |
| Analytics: one real answer from the data | 10 |
| Documents: another person can build it again | 5 |
| Presentation | 5 |
| **Sum** | **100** |

70 points are good. 85 points: show it to a customer.

> **বাংলা:** নিজেকে নম্বর দিন। ৭০ হলে ভালো। ৮৫ হলে গ্রাহককে দেখানোর মতো। সবচেয়ে বেশি নম্বর প্রোগ্রামে (নিরাপদ শুরু, দুই সীমা, ইন্টারনেট ছাড়া চলা), তারপর হার্ডওয়্যার ও ডেটায়।

## The complete example

You do not start from zero. This folder has a complete project with program, wiring, dashboard, tests and report tool:

**[Example: smart irrigation](example-smart-irrigation/README.md)**

You may copy it and change it. But write in your report what is new from you.

> **বাংলা:** শূন্য থেকে শুরু করতে হবে না। এই ফোল্ডারে প্রোগ্রাম, তারের ছবি, ড্যাশবোর্ড, পরীক্ষা ও রিপোর্ট টুলসহ একটি সম্পূর্ণ প্রজেক্ট আছে। কপি করে বদলাতে পারেন। তবে রিপোর্টে লিখবেন কোন অংশটি আপনার নিজের।

## Templates

| Paper | When |
|---|---|
| [1. Proposal](templates/1-proposal.md) | Week 12 |
| [2. Requirements and parts](templates/2-requirements.md) | Week 12 |
| [3. Test report](templates/3-test-report.md) | Week 14 |
| [4. Final report](templates/4-final-report.md) | Week 15 |
| [5. Presentation](templates/5-presentation.md) | Week 15 |

> **বাংলা:** পাঁচটি কাগজের টেমপ্লেট দেওয়া আছে: প্রস্তাব, চাহিদা ও যন্ত্রাংশ, পরীক্ষার রিপোর্ট, চূড়ান্ত রিপোর্ট এবং উপস্থাপনা। কপি করে নিজের তথ্য বসান।

## Five golden rules

1. **Small and finished is better than big and half.** One sensor that works for 7 days beats ten sensors on a table.
2. **Talk with the user every week.** Show the thing, not slides.
3. **Save your work every day** with Git (Week 13).
4. **Stop adding new functions after Week 13.** Then only test and repair.
5. **Write the truth.** "It lost 3% of the messages on day 4, because the router was off" is a strong sentence.

> **বাংলা অনুবাদ**
>
> ১. **ছোট কিন্তু শেষ করা কাজ, বড় কিন্তু অর্ধেক কাজের চেয়ে ভালো।** টেবিলে দশটি সেন্সরের চেয়ে ৭ দিন ঠিকমতো চলা একটি সেন্সর ভালো।  
> ২. **প্রতি সপ্তাহে ব্যবহারকারীর সাথে কথা বলুন।** স্লাইড নয়, জিনিসটি দেখান।  
> ৩. **প্রতিদিন কাজ সংরক্ষণ করুন** Git দিয়ে (Week 13)।  
> ৪. **Week 13 এর পর নতুন ফাংশন যোগ করা বন্ধ করুন।** তারপর শুধু পরীক্ষা ও মেরামত।  
> ৫. **সত্যি লিখুন।** "চতুর্থ দিনে ৩% মেসেজ হারিয়েছে, কারণ রাউটার বন্ধ ছিল", এটি একটি শক্তিশালী বাক্য।

## Checklist: is my project finished?

- [ ] A real person used it, without my help.
- [ ] It ran for 7 days. I have the graph.
- [ ] Power off, Wi-Fi off, sensor off: it stays safe.
- [ ] All papers are in one GitHub folder, without passwords.
- [ ] I presented it to at least 3 people and wrote down their questions.

> **বাংলা:** শেষ পরীক্ষা: আপনার সাহায্য ছাড়া একজন মানুষ এটি ব্যবহার করেছেন, ৭ দিন চলেছে, বিদ্যুৎ বা Wi-Fi গেলেও নিরাপদ থেকেছে, আর সব কাগজ পাসওয়ার্ড ছাড়া GitHub এ আছে।
