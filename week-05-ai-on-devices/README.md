# Week 5: AI on devices

[Course home](../README.md) · Before: [Week 4](../week-04-security/README.md) · Next: [Week 6](../week-06-precision-agriculture/README.md)

**Goal:** Your device finds a problem before the machine breaks. You collect data, train a small model, and run it on the ESP32.

You do not need difficult mathematics this week. Python does the calculation. You learn to think and to check.

> **বাংলা অনুবাদ**
>
> **লক্ষ্য:** মেশিন নষ্ট হওয়ার আগেই আপনার ডিভাইস সমস্যা ধরবে। আপনি ডেটা সংগ্রহ করবেন, একটি ছোট মডেল ট্রেনিং দেবেন এবং সেটি ESP32 তে চালাবেন।
>
> এই সপ্তাহে কঠিন গণিত লাগবে না। হিসাব করবে Python। আপনি শিখবেন চিন্তা করতে ও যাচাই করতে।

## Plan for this week

| Day | What to do | Time |
|---|---|---|
| 1 | Class 1, parts 1 to 3 | 1.5 h |
| 2 | Class 1, part 4 and Lab 5.1 | 2 h |
| 3 | Class 1, parts 5 and 6 and Lab 5.2 | 3 h |
| 4 | Class 2, parts 1 to 3. Train the model | 2 h |
| 5 | Class 2, part 4 and Lab 5.3 | 2.5 h |
| 6 | Class 2, parts 5 to 7. Homework and quiz | 2 h |

## Lessons

1. [Class 1: Find problems early](class-1.md)
2. [Class 2: Train a model and run it on the ESP32](class-2.md)

## Labs

| Lab | What you build | Code |
|---|---|---|
| 5.1 | A device that learns what is normal | [w05_lab1_anomaly_detector](code/w05_lab1_anomaly_detector/w05_lab1_anomaly_detector.ino) |
| 5.2 | Vibration data from a small fan | [w05_lab2_vibration_logger](code/w05_lab2_vibration_logger/w05_lab2_vibration_logger.ino) |
| 5.3 | Your own model on the ESP32 (TinyML) | [w05_lab3_tinyml_vibration](code/w05_lab3_tinyml_vibration/w05_lab3_tinyml_vibration.ino) |

## Parts for this week

ESP32-S3, MPU6050 vibration sensor, a small USB or 12 V DC fan, tape, 1 **active** buzzer or LED.

No sensor yet? Lab 5.1 needs no wiring. For training you can use the [practice data](code/vibration_sample.csv). A computer made this data. It is not from a real machine.

> **বাংলা:** ESP32-S3, MPU6050 কম্পন সেন্সর, ছোট একটি USB বা ১২ ভোল্টের DC ফ্যান, টেপ এবং একটি **active** বাজার (buzzer) বা LED লাগবে। সেন্সর না থাকলে Lab 5.1 তার ছাড়াই করা যায়, আর ট্রেনিং এর জন্য দেওয়া আছে অনুশীলনের ডেটা। এই ডেটা কম্পিউটারে বানানো, আসল মেশিনের নয়।

## New words

| English | বাংলা | Simple meaning |
|---|---|---|
| Artificial intelligence (AI) | কৃত্রিম বুদ্ধিমত্তা | A computer does work that needs thinking |
| Machine learning (ML) | মেশিন লার্নিং | A computer learns from examples |
| Model | মডেল | The result of learning. It gives answers |
| Training | ট্রেনিং | The computer learns from data |
| Inference | ইনফারেন্স | The model gives an answer |
| Anomaly | অস্বাভাবিকতা | Something that is not normal |
| Feature | বৈশিষ্ট্য | One useful number made from many raw numbers |
| Label | লেবেল | The correct answer for one example |
| False alarm | ভুল অ্যালার্ম | The device says "problem" but all is good |
| Predictive maintenance | আগাম রক্ষণাবেক্ষণ | Repair just before it breaks |
| Vibration | কম্পন | Fast small movement |
| TinyML | টাইনিএমএল | Machine learning on a very small computer |

## Homework

1. In Lab 5.1 change `limit` to 2. What happens? Change it to 10. What happens?
2. Collect your own fan data with 100 lines for each label. Train the model. Write down the four result numbers.
3. A model gives 10% false alarms and checks one time every second. How many false alarms come in one day?
4. Choose one machine near you (water pump, fridge, sewing machine). What can break? Which sensor can see it early?

<details>
<summary>Answers for 1 and 3 (উত্তর)</summary>

**1.** With 2 you get many false alarms, because normal values also reach score 2. With 10 the device misses small problems. There is no perfect number. You choose it for each machine.

২ দিলে অনেক ভুল অ্যালার্ম আসবে, কারণ স্বাভাবিক মানের স্কোরও ২ হয়। ১০ দিলে ছোট সমস্যা ধরা পড়বে না। নিখুঁত কোনো সংখ্যা নেই, প্রতিটি মেশিনের জন্য আলাদা করে বেছে নিতে হয়।

**3.** One day has 86,400 seconds. 10% of this is **8,640 false alarms**. So one bad reading must never make an alarm. In Class 2 you learn the solution.

একদিনে ৮৬,৪০০ সেকেন্ড। এর ১০% হলো **৮,৬৪০টি ভুল অ্যালার্ম**। তাই একটি মাত্র খারাপ রিডিং দেখে কখনো অ্যালার্ম দেওয়া যাবে না। Class 2 তে এর সমাধান শিখবেন।
</details>

## Checklist: can you do this now?

- [ ] I can say when a simple rule is better than AI.
- [ ] I can explain mean, spread and score with an example.
- [ ] I collected data with two labels.
- [ ] I can read the four numbers of the exam result.
- [ ] My ESP32 runs the model without internet.
- [ ] I can explain why "92% correct" is not enough information.

> **বাংলা:** অনেকেই AI নিয়ে বড় বড় কথা বলে। আপনি এখন AI এর **সীমাও** জানেন। গ্রাহক এমন সৎ ইঞ্জিনিয়ারকেই বিশ্বাস করেন।
