# 40 interview questions with answers

[Career guide](README.md) · Before: [Portfolio and jobs](portfolio-and-jobs.md) · Next: [Business guide](../business/README.md)

**How to practice:** read the question. Say your answer **loudly**, in English, in less than one minute. Then open the answer and compare. Mark the question green, yellow or red. Repeat only yellow and red the next day.

> **বাংলা:** প্রশ্নটি পড়ুন। এক মিনিটের কম সময়ে ইংরেজিতে **জোরে** উত্তর দিন। তারপর উত্তর খুলে মিলিয়ে দেখুন। প্রতিটি প্রশ্নে সবুজ, হলুদ বা লাল চিহ্ন দিন। পরের দিন শুধু হলুদ ও লালগুলো আবার করুন।

Do not learn the sentences by heart. The interviewer hears it at once. Use your **own** project as the example in every answer.

> **বাংলা:** বাক্য মুখস্থ করবেন না, যিনি ইন্টারভিউ নেন তিনি সাথে সাথে বুঝে যান। প্রতিটি উত্তরে **নিজের** প্রজেক্টের উদাহরণ দিন।

## A. Electricity and signals

<details>
<summary>1. What is IoT? Explain it so that a shop owner understands it.</summary>

A thing measures or switches something and talks over a network, so a person or a program can act. Example: "A fridge measures its temperature and calls you before the medicine is spoiled."

> **বাংলা:** একটি যন্ত্র কিছু মাপে বা অন-অফ করে এবং নেটওয়ার্কে কথা বলে, যাতে মানুষ বা প্রোগ্রাম ব্যবস্থা নিতে পারে। যেমন: ফ্রিজ নিজের তাপমাত্রা মাপে এবং ওষুধ নষ্ট হওয়ার আগে আপনাকে জানায়।
</details>

<details>
<summary>2. An LED needs 2 V and 10 mA. Your pin gives 3.3 V. Which resistor?</summary>

R = (3.3 − 2) ÷ 0.010 = 130 Ω. Take the next bigger standard value: 150 Ω. In this course we use 220 Ω. Then about 6 mA flow, and that is bright enough.

> **বাংলা:** R = (৩.৩ − ২) ÷ ০.০১০ = ১৩০ ওহম। এর পরের বড় মান ১৫০ ওহম নিন। এই কোর্সে আমরা ২২০ ওহম ব্যবহার করি, তখন প্রায় ৬ mA যায়, আলোর জন্য যথেষ্ট।
</details>

<details>
<summary>3. Why does a button need a pull-up resistor?</summary>

An open pin hangs in the air. It reads HIGH or LOW by chance. The resistor pulls the pin gently to 3.3 V. When you press the button, the pin is connected to GND and reads LOW. The ESP32 has pull-ups inside: `INPUT_PULLUP`.

> **বাংলা:** খোলা পিন বাতাসে ঝুলে থাকে, তাই এলোমেলো HIGH বা LOW পড়ে। রেজিস্টর পিনটিকে হালকাভাবে ৩.৩ ভোল্টে টেনে রাখে। বোতাম চাপলে GND এর সাথে যুক্ত হয়ে LOW হয়। ESP32 এর ভিতরেই পুল-আপ আছে: `INPUT_PULLUP`।
</details>

<details>
<summary>4. Why does industry use 4–20 mA and not 0–20 mA?</summary>

With 4–20 mA, 0 mA means "the cable is broken". So you can tell a real zero from a fault. A current is also the same in the whole cable, so a long cable does not change the value. Example: a sensor for 0–10 bar gives 12 mA. That is 5 bar.

> **বাংলা:** ৪–২০ mA তে ০ mA মানে "তার ছেঁড়া"। তাই আসল শূন্য আর সমস্যা আলাদা করা যায়। লম্বা তারেও কারেন্ট একই থাকে, মান বদলায় না। উদাহরণ: ০–১০ বারের সেন্সর ১২ mA দিলে চাপ ৫ বার।
</details>

<details>
<summary>5. What is PWM?</summary>

The pin switches ON and OFF very fast. The part of the time that it is ON is the duty cycle. With 25% duty an LED is dim, with 100% it is fully bright. You use PWM for LEDs, DC motors and valves.

> **বাংলা:** পিন খুব দ্রুত অন-অফ হয়। কত ভাগ সময় অন থাকে, সেটিই ডিউটি সাইকেল। ২৫% হলে LED মৃদু, ১০০% হলে পুরো উজ্জ্বল। LED, DC মোটর ও ভালভে ব্যবহার হয়।
</details>

<details>
<summary>6. How do you connect a 24 V sensor to an ESP32?</summary>

Never directly. A pin takes only 3.3 V. For ON/OFF signals I use an optocoupler. It also separates the two circuits, so a fault in the machine does not kill the board. For 4–20 mA I use a resistor of 120 Ω: 20 mA × 120 Ω = 2.4 V.

> **বাংলা:** কখনো সরাসরি নয়, কারণ পিন মাত্র ৩.৩ ভোল্ট নেয়। অন-অফ সিগন্যালে অপটোকাপলার দিই। এটি দুই সার্কিটকে আলাদাও রাখে। ৪–২০ mA এর জন্য ১২০ ওহম রেজিস্টর: ২০ mA × ১২০ = ২.৪ ভোল্ট।
</details>

## B. Programming the device

<details>
<summary>7. Why do you not use <code>delay()</code> in a real product?</summary>

During `delay()` the program can do nothing else: no button, no alarm, no network. I use `millis()`: "Is it already time?" If not, I continue with the next job.

> **বাংলা:** `delay()` চলার সময় প্রোগ্রাম আর কিছুই করতে পারে না: বোতাম, অ্যালার্ম, নেটওয়ার্ক কিছুই না। আমি `millis()` ব্যবহার করি: "সময় হয়েছে কি?" না হলে পরের কাজে যাই।
</details>

<details>
<summary>8. Your counter counts 3 when somebody presses the button one time. Why?</summary>

The metal contact jumps for some milliseconds. This is called bounce. I accept a change only if the signal stays the same for about 30 to 50 ms. For a fast sensor I use a shorter time, or an interrupt with a minimum distance.

> **বাংলা:** ধাতব কন্টাক্ট কয়েক মিলিসেকেন্ড লাফায়, একে বাউন্স বলে। সিগন্যাল ৩০ থেকে ৫০ ms একই থাকলে তবেই পরিবর্তনটি গ্রহণ করি।
</details>

<details>
<summary>9. What is an interrupt, and what must you not do inside it?</summary>

A signal stops the normal program for a moment and runs a small function, for example to count a pulse. Keep it very short: count, set a flag, leave. No `Serial.print`, no `delay`, no network inside.

> **বাংলা:** একটি সিগন্যাল সাধারণ প্রোগ্রামকে মুহূর্তের জন্য থামিয়ে ছোট একটি ফাংশন চালায়, যেমন পালস গোনা। খুব ছোট রাখুন: গুনুন, ফ্ল্যাগ দিন, বের হন। ভিতরে `Serial.print`, `delay` বা নেটওয়ার্কের কাজ নয়।
</details>

<details>
<summary>10. What is a watchdog?</summary>

A timer that restarts the board when the program hangs. The program must say "I am alive" again and again. No sign of life for some seconds? Then restart. For a device on a roof this saves a visit.

> **বাংলা:** একটি টাইমার, যা প্রোগ্রাম আটকে গেলে বোর্ড রিস্টার্ট করে। প্রোগ্রামকে বারবার বলতে হয় "আমি বেঁচে আছি"। কয়েক সেকেন্ড সাড়া না পেলে রিস্টার্ট। ছাদের ওপরের ডিভাইসে এটি একবার যাওয়ার কষ্ট বাঁচায়।
</details>

<details>
<summary>11. A device uses 0.5 mA on average. The battery has 2,000 mAh. How long does it run?</summary>

2,000 ÷ 0.5 = 4,000 hours, about 167 days. In real life less, because of temperature, age and self-discharge. To make it longer: sleep more and send less.

> **বাংলা:** ২,০০০ ÷ ০.৫ = ৪,০০০ ঘণ্টা, প্রায় ১৬৭ দিন। বাস্তবে কম, কারণ তাপমাত্রা, বয়স ও নিজে নিজে চার্জ কমা। বাড়াতে চাইলে বেশি ঘুমান, কম পাঠান।
</details>

<details>
<summary>12. What must an output do after a power cut?</summary>

It must start in the **safe** state, normally OFF. The first two lines of the program do this: `pinMode`, then at once `digitalWrite` with OFF. The pin itself must also be quiet while the chip starts. Then it waits. It must not continue where it stopped, because a person can have a hand in the machine now. And if it was locked because of a fault, it must still be locked.

> **বাংলা:** **নিরাপদ** অবস্থায় শুরু করবে, সাধারণত OFF। প্রোগ্রামের প্রথম দুই লাইনেই তা হয়: `pinMode`, তারপর সাথে সাথে OFF দিয়ে `digitalWrite`। চিপ চালু হওয়ার সময় পিনটিও শান্ত থাকতে হবে। তারপর অপেক্ষা করে। আগের জায়গা থেকে চালু হওয়া যাবে না, কারণ তখন কারও হাত মেশিনের ভিতরে থাকতে পারে। আর সমস্যার কারণে আগে লক হয়ে থাকলে লকই থাকতে হবে।
</details>

## C. Communication

<details>
<summary>13. UART, I2C, SPI: what is the difference?</summary>

UART: 2 wires, two partners. I2C: 2 wires, many chips, each with an address, short distance. SPI: 4 wires, one extra select wire per chip, very fast, for displays and memory cards.

> **বাংলা:** UART: ২ তার, দুজনের মধ্যে। I2C: ২ তার, অনেক চিপ, প্রতিটির ঠিকানা আছে, অল্প দূরত্ব। SPI: ৪ তার, প্রতি চিপে একটি বাড়তি সিলেক্ট তার, খুব দ্রুত, ডিসপ্লে ও মেমোরি কার্ডের জন্য।
</details>

<details>
<summary>14. What are RS-485 and Modbus RTU?</summary>

RS-485 is the **cable and the voltage**: two wires, A and B, up to about 1,200 meters. Modbus RTU is the **language** on this cable: the master asks one device for registers, and the device answers. All devices need the same baud rate and parity, and each needs its own address.

> **বাংলা:** RS-485 হলো **তার ও ভোল্টেজ**: A ও B দুটি তার, প্রায় ১,২০০ মিটার পর্যন্ত। Modbus RTU হলো সেই তারের **ভাষা**: মাস্টার রেজিস্টার চায়, ডিভাইস উত্তর দেয়। সবার বড রেট ও প্যারিটি একই, আর প্রত্যেকের ঠিকানা আলাদা হতে হবে।
</details>

<details>
<summary>15. The Modbus meter does not answer. What do you check?</summary>

In this order: (1) power of the meter, (2) A and B swapped, (3) address, (4) baud rate, parity, stop bits, (5) correct function code and register, some manuals start counting at 1 and some at 0, (6) 120 Ω at both ends of a long cable, (7) only one device on the cable, then one more, then one more.

> **বাংলা:** এই ক্রমে: ১) মিটারের বিদ্যুৎ, ২) A ও B উল্টো, ৩) ঠিকানা, ৪) বড রেট, প্যারিটি, স্টপ বিট, ৫) সঠিক ফাংশন কোড ও রেজিস্টার (কোনো ম্যানুয়াল ০ থেকে, কোনোটি ১ থেকে গোনে), ৬) লম্বা তারের দুই মাথায় ১২০ ওহম, ৭) আগে একটি ডিভাইস, তারপর একটি একটি করে বাড়ান।
</details>

<details>
<summary>16. Explain MQTT.</summary>

All devices talk only to a **broker**, like a post office. A device **publishes** a message to a topic, for example `iot/farm1/node01/telemetry`. Everybody who **subscribed** to this topic gets it. Sender and receiver do not need to know each other.

> **বাংলা:** সব ডিভাইস শুধু **ব্রোকারের** সাথে কথা বলে, যেন পোস্ট অফিস। ডিভাইস একটি টপিকে মেসেজ **পাবলিশ** করে, আর যারা সেই টপিক **সাবস্ক্রাইব** করেছেন তারা পান। প্রেরক ও প্রাপকের একে অন্যকে চেনার দরকার নেই।
</details>

<details>
<summary>17. What are QoS, retained message and Last Will?</summary>

QoS 0: maybe it arrives. QoS 1: it arrives, but perhaps two times. QoS 2: exactly one time, but slow. **Retained:** the broker keeps the last message for new listeners. **Last Will:** the broker sends "offline" for me when my connection breaks.

> **বাংলা:** QoS 0: হয়তো পৌঁছায়। QoS 1: পৌঁছায়, তবে দুবারও আসতে পারে। QoS 2: ঠিক একবার, কিন্তু ধীর। **Retained:** নতুন শ্রোতার জন্য ব্রোকার শেষ মেসেজটি রেখে দেয়। **Last Will:** আমার সংযোগ কেটে গেলে ব্রোকার আমার হয়ে "offline" পাঠায়।
</details>

<details>
<summary>18. When do you use HTTP, and when MQTT?</summary>

HTTP: one question, one answer. Good for a web page, a weather service or one value per hour. MQTT: the connection stays open. Good for live data and for orders to the device, also behind a router.

> **বাংলা:** HTTP: একটি প্রশ্ন, একটি উত্তর। ওয়েব পাতা, আবহাওয়ার সেবা বা ঘণ্টায় একটি মানের জন্য ভালো। MQTT: সংযোগ খোলা থাকে। সরাসরি ডেটা ও ডিভাইসে নির্দেশ পাঠানোর জন্য ভালো, রাউটারের পিছনেও কাজ করে।
</details>

<details>
<summary>19. Wi-Fi, LoRa, mobile network or cable: how do you decide?</summary>

I ask four questions: how far, how much data, is there power, and who pays every month? Machine in a hall: cable (RS-485 or Ethernet). House: Wi-Fi. Field, 1 km, few bytes: LoRa. Truck: mobile network. If a cable is possible, I take the cable.

> **বাংলা:** চারটি প্রশ্ন করি: কত দূর, কত ডেটা, বিদ্যুৎ আছে কি, মাসে মাসে কে টাকা দেবে? হলের মেশিন: তার (RS-485 বা ইথারনেট)। বাড়ি: Wi-Fi। ১ কিমি দূরের মাঠ, অল্প ডেটা: LoRa। ট্রাক: মোবাইল নেটওয়ার্ক। তার দেওয়া সম্ভব হলে তারই নিই।
</details>

## D. Data and server

<details>
<summary>20. Why do you use a time series database and not Excel?</summary>

One device that sends every 10 seconds makes 8,640 rows per day. Excel becomes slow after some months, and only one person can work with it. A time series database is made for "value + time": it saves space, makes averages fast and can delete old data by itself.

> **বাংলা:** ১০ সেকেন্ড পর পর পাঠালে একটি ডিভাইস দিনে ৮,৬৪০ সারি তৈরি করে। কয়েক মাসে Excel ধীর হয়ে যায়, আর একবারে একজনই কাজ করতে পারে। টাইম সিরিজ ডেটাবেস "মান + সময়" এর জন্যই তৈরি: কম জায়গা, দ্রুত গড়, পুরনো ডেটা নিজেই মোছে।
</details>

<details>
<summary>21. The internet is off for 2 hours. How do you not lose data?</summary>

Store and forward. The device writes every value with **its own time** into flash or a memory card. When the network is back, it sends the old values in order. It deletes a value only after the broker has confirmed it (QoS 1).

> **বাংলা:** স্টোর অ্যান্ড ফরওয়ার্ড। ডিভাইস প্রতিটি মান **নিজের সময়সহ** ফ্ল্যাশ বা মেমোরি কার্ডে লেখে। নেটওয়ার্ক ফিরলে পুরনো মানগুলো ক্রমে পাঠায়। ব্রোকার নিশ্চিত করার পরই (QoS 1) মোছে।
</details>

<details>
<summary>22. What is Docker good for?</summary>

A program and everything it needs are in one box. One file starts the broker, the database and the dashboard in the same way on every computer. For a customer I can build the same server again in 10 minutes.

> **বাংলা:** প্রোগ্রাম ও তার প্রয়োজনীয় সবকিছু একটি বাক্সে থাকে। একটি ফাইল দিয়েই ব্রোকার, ডেটাবেস ও ড্যাশবোর্ড সব কম্পিউটারে একইভাবে চালু হয়। গ্রাহকের জন্য ১০ মিনিটে একই সার্ভার আবার বানানো যায়।
</details>

<details>
<summary>23. How often should a device send data?</summary>

As often as somebody can **use** it. A room gets warm slowly: one value per minute is enough. A motor that vibrates needs hundreds of values per second, but then I calculate on the device and send only the result. More data costs money and battery.

> **বাংলা:** যত ঘন ঘন কেউ সত্যিই **কাজে লাগাতে** পারে। ঘর ধীরে গরম হয়: মিনিটে একটি মানই যথেষ্ট। মোটরের কম্পনে সেকেন্ডে শত শত মান লাগে, তবে তখন ডিভাইসেই হিসাব করে শুধু ফল পাঠাই। বেশি ডেটা মানে বেশি টাকা ও ব্যাটারি খরচ।
</details>

<details>
<summary>24. The customer gets 50 alarms per day and does not read them any more. What do you do?</summary>

An alarm must need an action by a person. I remove all others. Then I add a delay ("over 8 °C for 10 minutes"), two limits so that it does not switch on and off, and levels: message, call. After two weeks we look at the list again together.

> **বাংলা:** যে অ্যালার্মে মানুষের কিছু করার নেই, সেটি বাদ। তারপর বিলম্ব দিই ("১০ মিনিট ধরে ৮ ডিগ্রির বেশি"), দুটি সীমা দিই যাতে বারবার অন-অফ না হয়, আর স্তর ভাগ করি: মেসেজ, ফোন কল। দুই সপ্তাহ পরে গ্রাহকের সাথে আবার তালিকাটি দেখি।
</details>

## E. Automation in the factory

<details>
<summary>25. Why does a machine have a PLC and not an ESP32?</summary>

A PLC is made for this place: 24 V inputs and outputs, heat, electrical noise, a fixed cycle time, spare parts for 10 years, and every technician can read the program. I use the ESP32 **beside** the PLC, to collect data. It does not control a dangerous machine.

> **বাংলা:** PLC এই জায়গার জন্যই তৈরি: ২৪ ভোল্টের ইনপুট-আউটপুট, গরম, বৈদ্যুতিক গোলমাল, নির্দিষ্ট সাইকেল সময়, ১০ বছর পার্টস পাওয়া যায়, আর প্রোগ্রাম সব টেকনিশিয়ান পড়তে পারেন। আমি ESP32 বসাই PLC এর **পাশে**, ডেটা নেওয়ার জন্য। বিপজ্জনক মেশিন সে নিয়ন্ত্রণ করে না।
</details>

<details>
<summary>26. What is the scan cycle of a PLC?</summary>

The PLC repeats four steps many times per second: read all inputs, run the program from top to bottom, write all outputs, do its own housekeeping. So a signal that is shorter than one cycle can be lost. For fast pulses you use a fast counter input.

> **বাংলা:** PLC সেকেন্ডে অনেকবার চারটি ধাপ করে: সব ইনপুট পড়া, ওপর থেকে নিচে প্রোগ্রাম চালানো, সব আউটপুট লেখা, নিজের ভিতরের কাজ। তাই এক সাইকেলের চেয়ে ছোট সিগন্যাল হারিয়ে যেতে পারে। দ্রুত পালসের জন্য হাই-স্পিড কাউন্টার ইনপুট ব্যবহার করতে হয়।
</details>

<details>
<summary>27. Why is the emergency stop button "normally closed"?</summary>

Current flows all the time through the closed contact. When you press the button **or** when a wire breaks, the current stops and the machine stops too. With a normally open contact, a broken wire would be invisible until the day of the accident. And: an emergency stop is hard wiring. It never goes over Wi-Fi.

> **বাংলা:** বন্ধ কন্টাক্টের ভিতর দিয়ে সবসময় কারেন্ট চলে। বোতাম চাপলে **অথবা** তার ছিঁড়লে কারেন্ট বন্ধ হয়, মেশিনও থামে। Normally open হলে ছেঁড়া তার দুর্ঘটনার দিন পর্যন্ত চোখেই পড়ত না। আর ইমার্জেন্সি স্টপ সরাসরি তারের কাজ, কখনো Wi-Fi দিয়ে নয়।
</details>

<details>
<summary>28. Relay, contactor, overload relay: who does what?</summary>

A small relay switches small loads or the coil of a contactor. A contactor is a strong relay for motors. The overload relay measures the motor current and switches off when it is too high for too long. A fuse or breaker protects the **cable** against a short circuit. You need all of them.

> **বাংলা:** ছোট রিলে ছোট লোড বা কন্টাক্টরের কয়েল চালায়। কন্টাক্টর হলো মোটরের জন্য শক্তিশালী রিলে। ওভারলোড রিলে মোটরের কারেন্ট মাপে, বেশি সময় বেশি থাকলে বন্ধ করে। ফিউজ বা ব্রেকার শর্ট সার্কিট থেকে **তার** রক্ষা করে। সবগুলোই লাগে।
</details>

<details>
<summary>29. How does a VFD save energy?</summary>

It changes the speed of the motor. For a fan or a centrifugal pump, the power goes with the third power of the speed. With 80% speed: 0.8 × 0.8 × 0.8 = 0.51. So the fan needs only about half of the power. For a conveyor or a lift this rule is not true.

> **বাংলা:** এটি মোটরের গতি বদলায়। ফ্যান বা সেন্ট্রিফিউগাল পাম্পে পাওয়ার গতির তিন ঘাতে চলে। ৮০% গতিতে ০.৮ × ০.৮ × ০.৮ = ০.৫১, মানে প্রায় অর্ধেক পাওয়ার। কনভেয়র বা লিফটে এই নিয়ম খাটে না।
</details>

<details>
<summary>30. PNP or NPN: how do you find out without a manual?</summary>

Brown to +24 V, blue to 0 V. Put metal in front of the sensor and measure between black and blue. 24 V means PNP. If it stays near 0 V, connect a resistor of 10 kΩ between brown and black: when 24 V goes down to 0 V with metal, it is NPN.

> **বাংলা:** বাদামি তার +২৪ ভোল্টে, নীল তার ০ ভোল্টে। সেন্সরের সামনে ধাতু ধরে কালো ও নীলের মাঝে মাপুন। ২৪ ভোল্ট হলে PNP। ০ এর কাছে থাকলে বাদামি ও কালোর মাঝে ১০ কিলোওহম দিন: ধাতু ধরলে ২৪ থেকে ০ তে নামলে সেটি NPN।
</details>

<details>
<summary>31. Why does a good controller use two limits?</summary>

With one limit (35%) the pump switches on and off every few seconds, because the value always moves a little. With two limits (start under 35%, stop over 60%) it runs quietly. This distance is called hysteresis.

> **বাংলা:** একটি সীমা (৩৫%) থাকলে মান সামান্য নড়লেই পাম্প কয়েক সেকেন্ড পর পর অন-অফ হয়। দুটি সীমা (৩৫% এর নিচে চালু, ৬০% এর ওপরে বন্ধ) থাকলে শান্তভাবে চলে। এই ব্যবধানকে হিস্টেরেসিস বলে।
</details>

<details>
<summary>32. What is OEE? Give an example.</summary>

One number for a machine: availability × performance × quality. Example: it runs 90% of the planned time, with 80% of the ideal speed, and 98% of the pieces are good. 0.90 × 0.80 × 0.98 = 0.71, so 71%. The number is only the start. The useful question is: which of the three is lowest, and why?

> **বাংলা:** মেশিনের একটি সংখ্যা: উপস্থিতি × গতি × মান। উদাহরণ: পরিকল্পিত সময়ের ৯০% চলে, আদর্শ গতির ৮০%, ৯৮% পণ্য ভালো। ০.৯০ × ০.৮০ × ০.৯৮ = ০.৭১, মানে ৭১%। আসল প্রশ্ন: তিনটির মধ্যে কোনটি সবচেয়ে কম, এবং কেন?
</details>

## F. Security and safety

<details>
<summary>33. Name five things that make an IoT device more secure.</summary>

(1) Every device has its own password, no default password. (2) TLS, and the certificate is checked. (3) Signed updates. (4) No secrets in the code or on GitHub. (5) An own network for machines, and only the rights that are needed.

> **বাংলা:** ১) প্রতিটি ডিভাইসের আলাদা পাসওয়ার্ড, ডিফল্ট পাসওয়ার্ড নয়। ২) TLS, এবং সার্টিফিকেট যাচাই। ৩) স্বাক্ষর করা আপডেট। ৪) কোডে বা GitHub এ কোনো গোপন তথ্য নয়। ৫) মেশিনের জন্য আলাদা নেটওয়ার্ক এবং শুধু দরকারি অনুমতি।
</details>

<details>
<summary>34. What does TLS give you?</summary>

Three things: nobody can read the data on the way, nobody can change it on the way, and the device knows that it talks to the **right** server. The third one works only if the device checks the certificate. With `setInsecure()` it is lost.

> **বাংলা:** তিনটি জিনিস: পথে কেউ ডেটা পড়তে পারে না, বদলাতে পারে না, আর ডিভাইস জানে যে সে **সঠিক** সার্ভারের সাথে কথা বলছে। তৃতীয়টি তখনই কাজ করে যখন ডিভাইস সার্টিফিকেট যাচাই করে। `setInsecure()` দিলে সেটি হারিয়ে যায়।
</details>

<details>
<summary>35. How do you update 100 devices without a disaster?</summary>

First my test device, then 1, 5, 20, all. The device downloads into a second place in flash, checks the program, starts it and tests the connection. No connection? Then it goes back to the old program by itself. I look at the health page after every step.

> **বাংলা:** আগে আমার পরীক্ষার ডিভাইস, তারপর ১, ৫, ২০, সব। ডিভাইস ফ্ল্যাশের দ্বিতীয় জায়গায় প্রোগ্রাম নামায়, যাচাই করে, চালু করে এবং সংযোগ পরীক্ষা করে। সংযোগ না পেলে নিজেই পুরনো প্রোগ্রামে ফেরে। প্রতি ধাপের পরে আমি health পাতা দেখি।
</details>

<details>
<summary>36. You must work inside a machine. What do you do first?</summary>

I speak with the responsible person. Then: switch off the main switch, **lock** it with a padlock, hang up a tag with my name, let out the air pressure, wait, and **test** that there is no voltage. In a panel with 220 V or 400 V a licensed electrician does the work. If somebody says "it takes only a minute", the answer is still no.

> **বাংলা:** আগে দায়িত্বপ্রাপ্ত মানুষের সাথে কথা বলি। তারপর: মেইন সুইচ বন্ধ, তালা দিয়ে **লক**, নিজের নামসহ ট্যাগ, বাতাসের চাপ ছেড়ে দেওয়া, অপেক্ষা, এবং ভোল্টেজ নেই তা **মেপে দেখা**। ২২০ বা ৪০০ ভোল্টের প্যানেলে কাজ করবেন লাইসেন্সধারী ইলেকট্রিশিয়ান। কেউ "এক মিনিটের কাজ" বললেও উত্তর না।
</details>

## G. Projects and customers

<details>
<summary>37. A customer says: "I want AI in my factory." What do you answer?</summary>

"Good. Which problem costs you the most money at the moment?" Then I look whether there is any data. Often a counter and an alarm already solve a big part of the problem. AI comes later, when we have good data and a question that a simple rule cannot answer.

> **বাংলা:** "ভালো। এই মুহূর্তে কোন সমস্যায় আপনার সবচেয়ে বেশি টাকা যাচ্ছে?" তারপর দেখি কোনো ডেটা আছে কি না। অনেক সময় একটি কাউন্টার ও একটি অ্যালার্মেই সমস্যার বড় অংশ মিটে যায়। AI পরে আসবে, যখন ভালো ডেটা থাকবে এবং এমন প্রশ্ন থাকবে যার উত্তর সহজ নিয়মে মেলে না।
</details>

<details>
<summary>38. A system costs 60,000 taka and saves 8,000 taka per month. Is it a good investment?</summary>

Payback = 60,000 ÷ 8,000 = 7.5 months. Under one year is usually very good. But I also ask: is the saving **measured** or guessed? What does the support cost per month? With 1,000 taka per month for support: 60,000 ÷ 7,000 = 8.6 months.

> **বাংলা:** টাকা ওঠার সময় = ৬০,০০০ ÷ ৮,০০০ = ৭.৫ মাস। এক বছরের কম সাধারণত খুব ভালো। তবে আমি আরও জিজ্ঞেস করি: সাশ্রয় **মাপা**, নাকি অনুমান? মাসে সাপোর্টের খরচ কত? মাসে ১,০০০ টাকা সাপোর্ট হলে ৬০,০০০ ÷ ৭,০০০ = ৮.৬ মাস।
</details>

<details>
<summary>39. Tell me about a mistake that you made.</summary>

Tell a **real** one, in four sentences: what happened, what was the reason, how did I repair it, what do I do differently now. Example: "My device lost all data when the router was off. I had tested only with a good network. I added a memory with 10,000 values. Since then I pull the plug in every test."

> **বাংলা:** একটি **সত্যি** ভুলের কথা চার বাক্যে বলুন: কী হয়েছিল, কারণ কী, কীভাবে ঠিক করেছি, এখন কী আলাদা করি। উদাহরণ: "রাউটার বন্ধ হলে আমার ডিভাইসের সব ডেটা হারিয়ে গিয়েছিল। আমি শুধু ভালো নেটওয়ার্কে পরীক্ষা করেছিলাম। পরে ১০,০০০ মানের মেমোরি যোগ করি। এখন প্রতিটি পরীক্ষায় নিজেই প্লাগ খুলে দেখি।"
</details>

<details>
<summary>40. The customer calls at 10 in the evening: "Nothing works!" What do you do?</summary>

Stay calm and ask three questions: "Is anybody in danger? Is the production standing? What exactly do you see, what color is the lamp?" First make the process run again, by hand if necessary. Then look at the health page. Find the reason tomorrow, write it down, and tell the customer honestly what it was.

> **বাংলা:** শান্ত থেকে তিনটি প্রশ্ন: "কেউ কি বিপদে আছেন? উৎপাদন কি বন্ধ? ঠিক কী দেখছেন, বাতির রঙ কী?" আগে কাজ চালু করুন, দরকার হলে হাতে। তারপর health পাতা দেখুন। কারণ খুঁজুন পরের দিন, লিখে রাখুন এবং গ্রাহককে সৎভাবে জানান কী হয়েছিল।
</details>

## Five practical tasks

In a good interview you must also **do** something. Practice these with a clock:

| Task | Time | Practice with |
|---|---|---|
| Connect a button and count presses without mistakes | 15 min | [Lab 1.2](../week-01-iot-foundations/class-1.md) |
| Read one value from an unknown Modbus device with its manual | 30 min | [Lab 2.6](../week-02-wireless-and-networks/class-2.md) |
| Draw a start-stop circuit for a motor with overload | 10 min | [Week 7](../week-07-smart-factory/class-1.md) |
| Find the error in a program of 30 lines | 15 min | [Week 0](../week-00-basics/class-2.md) |
| Plan a system for a cold room on one page | 20 min | [Week 8](../week-08-logistics-and-garments/class-2.md) |

> **বাংলা:** ভালো ইন্টারভিউতে হাতে-কলমেও কিছু **করতে** হয়। ঘড়ি ধরে অনুশীলন করুন: বোতাম যুক্ত করে ভুল ছাড়া গোনা (১৫ মিনিট), ম্যানুয়াল দেখে অচেনা Modbus ডিভাইস থেকে একটি মান পড়া (৩০ মিনিট), ওভারলোডসহ মোটরের স্টার্ট-স্টপ সার্কিট আঁকা (১০ মিনিট), ৩০ লাইনের প্রোগ্রামে ভুল খোঁজা (১৫ মিনিট), হিমাগারের জন্য এক পাতার পরিকল্পনা (২০ মিনিট)।

**Next:** [Business guide: start your own company](../business/README.md)
