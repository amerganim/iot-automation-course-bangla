# Week 4: Security and privacy

[Course home](../README.md) · Before: [Week 3](../week-03-cloud-and-dashboards/README.md) · Next: [Week 5](../week-05-ai-on-devices/README.md)

**Goal:** You protect a device, its messages and its updates. You can check a system and find its weak points.

Security is not an extra. If somebody opens a valve in a factory from the internet, people can be hurt.

> **বাংলা অনুবাদ**
>
> **লক্ষ্য:** আপনি ডিভাইস, মেসেজ ও আপডেট সুরক্ষিত রাখতে শিখবেন। একটি সিস্টেম পরীক্ষা করে দুর্বল জায়গা খুঁজে বের করতে পারবেন।
>
> নিরাপত্তা বাড়তি কিছু নয়। ইন্টারনেট থেকে কেউ কারখানার ভালভ খুলে দিলে মানুষ আহত হতে পারে।

## Plan for this week

| Day | What to do | Time |
|---|---|---|
| 1 | Class 1, parts 1 to 3 | 1.5 h |
| 2 | Class 1, parts 4 and 5 and Labs 4.1, 4.2 | 3 h |
| 3 | Class 2, parts 1 and 2 and Labs 4.3, 4.4 | 3 h |
| 4 | Class 2, parts 3 to 6 | 2 h |
| 5 | Class 2, parts 7 and 8. Check your own home | 2 h |

## Lessons

1. [Class 1: Attacks, TLS and signatures](class-1.md)
2. [Class 2: Updates, secrets, networks and law](class-2.md)

## Labs

| Lab | What you build | Code |
|---|---|---|
| 4.1 | Locked MQTT connection (TLS) | [w04_lab1_mqtt_tls](code/w04_lab1_mqtt_tls/w04_lab1_mqtt_tls.ino) |
| 4.2 | Signed message (HMAC) | [w04_lab2_signed_message](code/w04_lab2_signed_message/w04_lab2_signed_message.ino) |
| 4.3 | Safe update over the internet | [w04_lab3_secure_ota](code/w04_lab3_secure_ota/w04_lab3_secure_ota.ino) |
| 4.4 | Settings in flash, not in the code | [w04_lab4_settings_in_flash](code/w04_lab4_settings_in_flash/w04_lab4_settings_in_flash.ino) |

## Parts for this week

Only one ESP32-S3 and your PC.

> **বাংলা:** এই সপ্তাহে শুধু একটি ESP32-S3 এবং আপনার পিসি লাগবে।

## New words

| English | বাংলা | Simple meaning |
|---|---|---|
| Attack | আক্রমণ | Somebody tries to steal or break |
| Encryption | এনক্রিপশন | Locking data with a key |
| Certificate | সার্টিফিকেট | The ID card of a server |
| TLS | টিএলএস | The lock for internet messages |
| Hash | হ্যাশ | The fingerprint of data |
| Signature | ডিজিটাল স্বাক্ষর | Proof of who sent it |
| OTA update | ওটিএ আপডেট | New program over the air |
| Firmware | ফার্মওয়্যার | The program inside a device |
| Authentication | পরিচয় যাচাই | Who are you? |
| Authorization | অনুমতি যাচাই | What may you do? |
| Privacy | গোপনীয়তা | The right to control your own data |
| Audit | নিরীক্ষা | A planned check of a system |

## Homework

1. Use the checklist from Class 2, part 7 on your own home: router, camera, smart TV. Write the points.
2. In Lab 4.2 write the wrong key on purpose in the PC tool. What does it say?
3. A garment factory wants to count the toilet breaks of workers with RFID cards. Write 3 problems with this idea.
4. Write the incident plan (Class 2, part 8) for a cold store with 10 sensors. One page is enough.

<details>
<summary>Ideas for number 3 (উত্তরের ধারণা)</summary>

It takes away dignity and private life. Workers did not agree freely. The data can be used to punish sick or pregnant workers. It may be against labour and data protection law. A better way: count only the total number of people in an area, without names, to plan more toilets.

এতে মানুষের মর্যাদা ও ব্যক্তিগত জীবন ক্ষুণ্ন হয়। শ্রমিক স্বাধীনভাবে সম্মতি দেয়নি। অসুস্থ বা গর্ভবতী শ্রমিককে শাস্তি দিতে এই তথ্য ব্যবহার হতে পারে। এটি শ্রম ও ডেটা সুরক্ষা আইনের বিরুদ্ধে যেতে পারে। ভালো উপায়: নাম ছাড়া শুধু মোট সংখ্যা গুনে আরও টয়লেটের পরিকল্পনা করা।
</details>

## Checklist: can you do this now?

- [ ] I can explain hash, encryption and signature with my own examples.
- [ ] My board refuses a server with a bad certificate.
- [ ] My code on GitHub has no password.
- [ ] I can make a new firmware version and its SHA-256.
- [ ] I can name 5 weak points in a normal IoT project.

> **বাংলা:** নিরাপত্তা জানা ইঞ্জিনিয়ারের সংখ্যা কম। এই সপ্তাহটি ভালোভাবে শিখলে চাকরি ও ব্যবসায় আপনি অন্যদের চেয়ে এগিয়ে থাকবেন।
