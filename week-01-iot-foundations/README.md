# Week 1: IoT foundations

[Course home](../README.md) · Before: [Week 0](../week-00-basics/README.md) · Next: [Week 2](../week-02-wireless-and-networks/README.md)

**Goal:** You connect real sensors to the ESP32-S3. You read industrial signals (0–10 V and 4–20 mA). You send data to the internet in two ways: HTTP and MQTT.

> **বাংলা অনুবাদ**
>
> **লক্ষ্য:** আপনি ESP32-S3 এর সাথে আসল সেন্সর যুক্ত করবেন। কারখানায় ব্যবহৃত ০–১০ ভোল্ট ও ৪–২০ মিলিঅ্যাম্পিয়ার সিগন্যাল পড়বেন। এরপর দুই উপায়ে (HTTP ও MQTT) ইন্টারনেটে ডেটা পাঠাবেন।

## Plan for this week

| Day | What to do | Time |
|---|---|---|
| 1 | Class 1, parts 1 to 5 and Lab 1.1 | 2.5 h |
| 2 | Class 1, parts 6 to 9 and Labs 1.2, 1.3, 1.4 | 3 h |
| 3 | Repeat all labs of Class 1 without looking at the page | 1.5 h |
| 4 | Class 2, parts 1 to 3 and Labs 1.5, 1.6, 1.7 | 3 h |
| 5 | Class 2, parts 4 to 7 and Lab 1.8 | 2 h |
| 6 | Homework, quiz and notes | 2 h |

## Lessons

1. [Class 1: What is IoT? Boards, sensors and signals](class-1.md)
2. [Class 2: Digital sensors, HTTP, MQTT and actuators](class-2.md)

## Labs

| Lab | What you build | Code |
|---|---|---|
| 1.1 | Two jobs at the same time | [w01_lab1_blink_without_delay](code/w01_lab1_blink_without_delay/w01_lab1_blink_without_delay.ino) |
| 1.2 | Button counter | [w01_lab2_digital_input](code/w01_lab2_digital_input/w01_lab2_digital_input.ino) |
| 1.3 | Read a 0–10 V sensor | [w01_lab3_analog_0_10v](code/w01_lab3_analog_0_10v/w01_lab3_analog_0_10v.ino) |
| 1.4 | Read a 4–20 mA sensor | [w01_lab4_current_4_20ma](code/w01_lab4_current_4_20ma/w01_lab4_current_4_20ma.ino) |
| 1.5 A | Temperature with SHT31 | [w01_lab5_sht31_i2c](code/w01_lab5_sht31_i2c/w01_lab5_sht31_i2c.ino) |
| 1.5 B | Temperature with DHT22 | [w01_lab5_dht22](code/w01_lab5_dht22/w01_lab5_dht22.ino) |
| 1.6 | Send data with HTTPS | [w01_lab6_http_thingspeak](code/w01_lab6_http_thingspeak/w01_lab6_http_thingspeak.ino) |
| 1.7 | Talk with your phone by MQTT | [w01_lab7_mqtt_hello](code/w01_lab7_mqtt_hello/w01_lab7_mqtt_hello.ino) |
| 1.8 | Control brightness with PWM | [w01_lab8_pwm_dimmer](code/w01_lab8_pwm_dimmer/w01_lab8_pwm_dimmer.ino) |

## Parts for this week

ESP32-S3 board, breadboard, wires, 1 button, 1 LED, resistors (220 Ω, 10 kΩ, 27 kΩ, 120 Ω 1%), one 10 kΩ potentiometer, one SHT31 **or** DHT22.

> **বাংলা:** একটি বাটন, একটি LED, রেজিস্টর (২২০ ওহম, ১০ কিলোওহম, ২৭ কিলোওহম, ১২০ ওহম ১%), ১০ কিলোওহমের একটি পটেনশিওমিটার, আর SHT31 **অথবা** DHT22 সেন্সর লাগবে। শিল্পকারখানার আসল সেন্সর না থাকলেও চলবে। পটেনশিওমিটার দিয়ে নকল সিগন্যাল বানিয়ে শিখতে পারবেন।

## New words

| English | বাংলা | Simple meaning |
|---|---|---|
| Sensor | সেন্সর | Measures something |
| Actuator | অ্যাকচুয়েটর | Does something: pump, valve, motor |
| GPIO | জিপিআইও পিন | A pin that you can control |
| Digital signal | ডিজিটাল সিগন্যাল | Only ON or OFF |
| Analog signal | অ্যানালগ সিগন্যাল | Any value between low and high |
| ADC | এডিসি | Changes voltage into a number |
| Voltage divider | ভোল্টেজ ডিভাইডার | Two resistors that make a voltage smaller |
| Pull-up resistor | পুল-আপ রেজিস্টর | Holds a pin at HIGH |
| Debounce | ডিবাউন্স | Ignore the shaking of a button |
| Client / Server | ক্লায়েন্ট / সার্ভার | The one who asks / the one who answers |
| Publish / Subscribe | পাবলিশ / সাবস্ক্রাইব | Send to a topic / listen to a topic |
| Broker | ব্রোকার | The post office of MQTT |
| PWM | পিডব্লিউএম | Very fast ON and OFF to control power |

## Homework

1. Lab 1.1: add a third job. Print the word `alive` every 7 seconds.
2. A level sensor gives 4–20 mA for 0–5 meters of water. You read 12 mA. What is the water level?
3. Put your real sensor code from Lab 1.5 into Lab 1.7. Send the real temperature with MQTT.
4. Write one page: "One problem in my area that IoT can solve." Use the 5 questions from Class 2, part 7. Keep this page. You need it for your final project.

<details>
<summary>Answer for number 2 (উত্তর)</summary>

(12 − 4) ÷ 16 × 5 m = **2.5 m**. 12 mA is exactly the middle, so the tank is half full.

(১২ − ৪) ÷ ১৬ × ৫ = ২.৫ মিটার। ১২ mA ঠিক মাঝামাঝি, তাই ট্যাংক অর্ধেক ভরা।
</details>

## Checklist: can you do this now?

- [ ] I can draw the parts of an IoT system from memory.
- [ ] I can write a program without `delay()`.
- [ ] I can explain why 4–20 mA starts at 4 and not at 0.
- [ ] I can calculate a voltage divider.
- [ ] I can send data with HTTP and with MQTT, and I know the difference.
- [ ] I never connect 24 V or 10 V directly to the ESP32.

> **বাংলা:** সবগুলো ঘরে টিক দিতে পারলে Week 2 শুরু করুন। কোনোটি না পারলে শুধু সেই অংশটি আবার করুন।
