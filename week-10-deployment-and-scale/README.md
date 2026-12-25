# Week 10: Deployment and scale

[Course home](../README.md) · Before: [Week 9](../week-09-energy-management/README.md) · Next: [Week 11](../week-11-ethics-and-sustainability/README.md)

**Goal:** You turn a lab project into a product. You can install one device well, and then one hundred devices without chaos.

> **বাংলা অনুবাদ**
>
> **লক্ষ্য:** আপনি ল্যাবের প্রজেক্টকে আসল পণ্যে পরিণত করবেন। একটি ডিভাইস ভালোভাবে বসাতে পারবেন, তারপর গোলমাল ছাড়াই একশটি।

This is the most important week for your business. Many people can make a sensor work on a table. Few people can make it work for 3 years on a wall.

> **বাংলা:** ব্যবসার জন্য এটি সবচেয়ে গুরুত্বপূর্ণ সপ্তাহ। টেবিলে সেন্সর চালাতে অনেকেই পারে। কিন্তু দেয়ালে ৩ বছর চালিয়ে রাখতে পারে খুব কম মানুষ।

## Plan for this week

| Day | What to do | Time |
|---|---|---|
| 1 | Class 1, parts 1 and 2 and Lab 10.1 | 3 h |
| 2 | Class 1, part 3 and Lab 10.2 | 3 h |
| 3 | Lab 10.3: all 8 tests | 3 h |
| 4 | Class 1, parts 4 and 5. Look inside a real panel, together with an electrician and with the power off | 2 h |
| 5 | Class 2, parts 1 to 3 | 2 h |
| 6 | Class 2, parts 4 to 7. Homework | 3 h |

## Lessons

1. [Class 1: From prototype to product](class-1.md)
2. [Class 2: From 1 device to 100](class-2.md)

## Labs

All labs use the same program, the professional template: [w10_pro_firmware](code/w10_pro_firmware/w10_pro_firmware.ino).

| Lab | What you do |
|---|---|
| 10.1 | Set up a device with your phone. No password in the code |
| 10.2 | Put your own project into one file |
| 10.3 | Torture test: 8 ways to break it |

## Parts for this week

ESP32-S3 with 8 MB flash or more, 1 button, 1 LED, 1 relay module, your server from Week 3.

> **বাংলা:** কমপক্ষে ৮ MB ফ্ল্যাশের ESP32-S3, ১টি বোতাম, ১টি LED, ১টি রিলে মডিউল এবং Week 3 এর সার্ভার লাগবে।

## New words

| English | বাংলা | Simple meaning |
|---|---|---|
| Prototype | প্রোটোটাইপ | The first test version |
| Deployment | স্থাপন | Installing in the real place |
| Watchdog | ওয়াচডগ | A timer that restarts a hanging program |
| Rollback | রোলব্যাক | Going back to the old version |
| Fleet | ফ্লিট | All your devices together |
| Pilot | পাইলট | A small first installation |
| Site survey | সাইট সার্ভে | Looking at the place before you plan |
| Commissioning | কমিশনিং | Starting and testing at the customer |
| FAT / SAT | এফএটি / এসএটি | Acceptance test in your workshop / at the site |
| Enclosure | এনক্লোজার | The protective box |
| IP rating | আইপি রেটিং | How well a box stops dust and water |
| SLA | এসএলএ | A written promise: how fast you help |

## Homework

1. Write the site survey (Class 2, part 1) for a real place: your home, a shop or a farm.
2. Make a device list for 10 devices: name, place, version, installation date.
3. 250 devices send one message every 60 seconds. How many messages per day? One message has 200 bytes. How many gigabytes per month?
4. Write a one-page user guide in Bangla for your Lab 10.2 device. Give it to a family member. Can they use it without your help?

<details>
<summary>Answer for 3 (উত্তর)</summary>

One device: 1,440 messages per day. 250 devices: **360,000 messages per day**. × 200 bytes = 72 MB per day = about **2.2 GB per month** (30 days).

একটি ডিভাইস দিনে ১,৪৪০টি মেসেজ পাঠায়। ২৫০টি ডিভাইস দিনে **৩,৬০,০০০টি**। ২০০ বাইট করে দিনে ৭২ MB, মাসে প্রায় **২.২ GB**।
</details>

## Checklist: can you do this now?

- [ ] I set up a device with my phone in 2 minutes.
- [ ] My device passed all 8 torture tests.
- [ ] I can explain FAT and SAT.
- [ ] I can choose the right box for a wet place.
- [ ] I see the health of all my devices on one page.
- [ ] A stranger can use my device with the written guide.

> **বাংলা:** ৪ নম্বর হোমওয়ার্কটি বাদ দেবেন না। পরিবারের কেউ আপনার সাহায্য ছাড়া ডিভাইসটি চালাতে পারলে গ্রাহকও পারবেন।
