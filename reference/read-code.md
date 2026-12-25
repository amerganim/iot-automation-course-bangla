# How to read a program

[Reference](README.md) · [Course home](../README.md)

Nobody knows all signs on the first day. Read parts 1 and 2 in Week 0. Come back when you see a new sign.

**Go to:** [The order](#1-read-in-this-order) · [Signs](#2-signs) · [Boxes](#3-boxes-for-values) · [Steering words](#4-words-that-steer-the-program) · [printf](#5-printf-text-with-holes) · [Later weeks](#6-signs-of-the-later-weeks) · [Line by line](#7-a-program-line-by-line) · [Your turn](#8-your-turn)

> **বাংলা:** প্রথম দিনে কেউ সব চিহ্ন জানে না। Week 0 তে ১ ও ২ নম্বর অংশ পড়ুন। নতুন কোনো চিহ্ন দেখলে আবার এই পাতায় আসুন।

## 1. Read in this order

1. **The notes at the top** (`//`). What does the program do? Which wire goes where?
2. **The lines with `const`.** Here are the pins, limits and times. These are the lines that you change.
3. **`setup()`.** What happens one time at the start?
4. **`loop()`.** What happens again and again?
5. **The other functions.** Read only their names first. The name `connectWiFi()` tells you enough for the moment.

You do not understand one line? Go on. First find out **what** the program does, then **how**.

The best teacher is a small test: change **one** number, upload, and look what is different.

> **বাংলা অনুবাদ**
>
> ১. **উপরের নোট** (`//`): প্রোগ্রামটি কী করে? কোন তার কোথায় যায়?  
> ২. **`const` লেখা লাইন:** এখানে থাকে পিন, সীমা ও সময়। এই লাইনগুলোই আপনি বদলাবেন।  
> ৩. **`setup()`:** শুরুতে একবার কী হয়?  
> ৪. **`loop()`:** বারবার কী হয়?  
> ৫. **অন্য ফাংশন:** আগে শুধু নাম পড়ুন। `connectWiFi()` নামটি দেখেই আপাতত কাজটি বোঝা যায়।
>
> একটি লাইন বুঝতে পারছেন না? এগিয়ে যান। আগে বুঝুন প্রোগ্রাম **কী** করে, তারপর **কীভাবে** করে।
>
> সবচেয়ে ভালো শিক্ষক হলো ছোট পরীক্ষা: **একটি** সংখ্যা বদলে আপলোড করুন, তারপর দেখুন কী বদলাল।

## 2. Signs

| Sign | Say it like this | Example |
|---|---|---|
| `//` | a note for people. The board does not read it | `// LED on` |
| `;` | end of the order | `delay(500);` |
| `{ }` | these lines belong together | `if (hot) { ... }` |
| `=` | put the value into the box | `fanOn = true;` |
| `==` and `!=` | is it the same? Is it different? | `if (count == 3)` |
| `<` and `<=` | smaller, smaller or the same. `>` and `>=` in the same way | `if (t >= 30)` |
| `&&` | **and**: both must be true | `if (hot && doorClosed)` |
| `\|\|` | **or**: one is enough | `if (smoke \|\| tooHot)` |
| `!` | **not**: the opposite | `ledOn = !ledOn;` |
| `++` | one more | `count++;` |
| `+=` | add this to the box | `sum += value;` |
| `%` | the rest after dividing | `7 % 3` is 1 |
| `a ? b : c` | is `a` true? Then `b`, if not `c` | `ledOn ? HIGH : LOW` |

**A trap:** `1 / 2` is **0**, because both are whole numbers. Write `1.0 / 2`, then you get 0.5.

> **বাংলা অনুবাদ**
>
> - `//` মানুষের জন্য নোট, বোর্ড এটি পড়ে না। `;` নির্দেশের শেষ। `{ }` এর ভিতরের লাইনগুলো একটি দল।
> - `=` বাক্সে মান রাখে। `==` জিজ্ঞেস করে "সমান কি না?", `!=` জিজ্ঞেস করে "আলাদা কি না?"।
> - `<` ছোট, `<=` ছোট বা সমান। `>` ও `>=` একইভাবে বড়।
> - `&&` মানে **এবং**: দুটিই সত্য হতে হবে। `||` মানে **অথবা**: একটি সত্য হলেই চলে। `!` মানে **না**: উল্টো করে দেয়।
> - `++` মান এক বাড়ায়। `+=` বাক্সের মানের সাথে যোগ করে।
> - `%` ভাগ করার পর যা বাকি থাকে: `7 % 3` হলো ১।
> - `a ? b : c` মানে: a সত্য হলে b, না হলে c।
>
> **একটি ফাঁদ:** `1 / 2` এর ফল **০**, কারণ দুটিই পূর্ণ সংখ্যা। `1.0 / 2` লিখলে ০.৫ পাবেন।

## 3. Boxes for values

| Word | The box keeps | Used for |
|---|---|---|
| `int` | a whole number, also with minus | pins, counters |
| `float` | a number with a point | temperature |
| `bool` | `true` or `false` | is the pump on? |
| `String` | text that can change | messages |
| `const char *` | text that stays the same | the name of a server |
| `unsigned long` or `uint32_t` | a whole number from 0 to about 4.3 billion | time from `millis()` |
| `uint8_t` | 0 to 255 (one byte) | raw data |
| `uint16_t` | 0 to 65,535 | one Modbus register |
| `float t[3]` | a row of 3 boxes (array): `t[0]`, `t[1]`, `t[2]` | many readings |
| `struct` | some boxes with one name together | `message.temperature` |
| `enum` | names in place of numbers | the state of a machine |

`const` before the word: this value never changes. `static` in a function: the box keeps its value until the next time.

> **বাংলা অনুবাদ**
>
> - `int`: পূর্ণ সংখ্যা, মাইনাসও হতে পারে। পিন ও গণনার জন্য।
> - `float`: দশমিক সংখ্যা, যেমন তাপমাত্রা। `bool`: `true` (সত্য) বা `false` (মিথ্যা)।
> - `String`: বদলানো যায় এমন লেখা। `const char *`: যে লেখা বদলায় না, যেমন সার্ভারের নাম।
> - `unsigned long` বা `uint32_t`: ০ থেকে প্রায় ৪৩০ কোটি। `millis()` এর সময় রাখার জন্য।
> - `uint8_t`: ০ থেকে ২৫৫ (এক বাইট)। `uint16_t`: ০ থেকে ৬৫,৫৩৫ (একটি Modbus রেজিস্টার)।
> - `float t[3]`: এক সারিতে ৩টি বাক্স (অ্যারে): `t[0]`, `t[1]`, `t[2]`।
> - `struct`: এক নামে কয়েকটি বাক্স একসাথে। ভিতরের বাক্সের নাম ডটের পরে লেখা হয়: `message.temperature`।
> - `enum`: সংখ্যার বদলে নাম, যেমন মেশিনের অবস্থা।
> - সামনে `const` থাকলে মান আর বদলায় না। ফাংশনের ভিতরে `static` থাকলে বাক্সটি পরের বার পর্যন্ত মান মনে রাখে।

## 4. Words that steer the program

| Word | Meaning |
|---|---|
| `if` and `else` | when this is true, do this. If not, do that |
| `for` | repeat and count |
| `while (x)` | repeat as long as `x` is true |
| `switch (x)` and `case` | look at `x` and jump to the right place. `break` means: leave |
| `continue` | skip the rest, take the next one |
| `return` | leave this function now. `return x;` also gives a value back |
| `void` | nothing comes back |
| `#include <DHT.h>` | use this library |
| `#include "secrets.h"` | use this file from the same folder |
| `#define USB_PRACTICE 0` | a switch that you set before the upload |

> **বাংলা অনুবাদ**
>
> - `if` ও `else`: সত্য হলে এটি করো, না হলে ওটি করো।
> - `for`: গুনে গুনে বারবার করো। `while (x)`: `x` যতক্ষণ সত্য, ততক্ষণ বারবার করো।
> - `switch (x)` ও `case`: `x` এর মান দেখে ঠিক জায়গায় যাও। `break` মানে সেখান থেকে বের হও।
> - `continue`: এবারের বাকি কাজ বাদ দিয়ে পরেরটিতে যাও।
> - `return`: ফাংশন থেকে এখনই বের হও। `return x;` সাথে একটি মান ফেরত দেয়। `void`: কিছুই ফেরত আসে না।
> - `#include <DHT.h>`: এই লাইব্রেরি ব্যবহার করো। `#include "secrets.h"`: একই ফোল্ডারের এই ফাইলটি ব্যবহার করো।
> - `#define USB_PRACTICE 0`: একটি সুইচ, আপলোডের আগে আপনি ঠিক করে দেন।

## 5. printf: text with holes

`printf` writes a text with holes. The values come after the text, in the same order as the holes.

```cpp
Serial.printf("Node %d: %.1f C, %s\n", 3, 28.46, "OK");   // Node 3: 28.5 C, OK
```

| Hole | For |
|---|---|
| `%d` | a whole number |
| `%u` and `%lu` | a whole number that is never under 0. `%lu` is for `unsigned long` |
| `%.1f` | a number with **one** digit after the point. `%.2f` has two |
| `%s` | text |
| `%%` | the sign % |
| `\n` | go to a new line |

> **বাংলা অনুবাদ**
>
> `printf` হলো ফাঁকা ঘরসহ লেখা। মানগুলো লেখার পরে দেওয়া হয়, ফাঁকা ঘরের একই ক্রমে।
>
> - `%d`: পূর্ণ সংখ্যা। `%u` ও `%lu`: যে পূর্ণ সংখ্যা কখনো শূন্যের নিচে যায় না।
> - `%.1f`: দশমিকের পরে **এক** ঘর, `%.2f`: দুই ঘর।
> - `%s`: লেখা। `%%`: শতকরা চিহ্ন। `\n`: নতুন লাইন।

## 6. Signs of the later weeks

| You see | Meaning | From week |
|---|---|---|
| `isnan(t)` | "is not a number": the sensor gave no value | 1 |
| `String(t, 1)` | make text from a number, with one digit after the point | 1 |
| `constrain(x, 0, 100)` | keep `x` between 0 and 100 | 1 |
| `map(x, 0, 3100, 0, 100)` | change the range: 0 to 3100 becomes 0 to 100 | 1 |
| `(int)x` | use `x` as a whole number. Everything after the point is cut off | 2 |
| `&message` | the address of the box, so that another function can write into it | 2 |
| `info->name` | like `info.name`, when `info` is an address | 2 |
| `RTC_DATA_ATTR` | this box keeps its value in deep sleep | 2 |
| `volatile` | this value can change at any moment, for example when a pulse comes | 2 |
| `doc["soil"] = 35;` | write the field `soil` of a JSON message | 3 |
| `class` | a `struct` that has its own functions | 5 |
| `[&]() { ... }` | a small function without a name | 10 |

> **বাংলা অনুবাদ**
>
> - `isnan(t)`: "সংখ্যা নয়", অর্থাৎ সেন্সর কোনো মান দেয়নি।
> - `String(t, 1)`: সংখ্যা থেকে লেখা বানায়, দশমিকের পরে এক ঘর।
> - `constrain(x, 0, 100)`: `x` কে ০ থেকে ১০০ এর মধ্যে রাখে।
> - `map(x, 0, 3100, 0, 100)`: মাপ বদলায়, ০ থেকে ৩১০০ হয়ে যায় ০ থেকে ১০০।
> - `(int)x`: `x` কে পূর্ণ সংখ্যা হিসেবে ব্যবহার করে, দশমিকের পরের অংশ বাদ যায়।
> - `&message`: বাক্সের ঠিকানা, যাতে অন্য ফাংশন সেখানে লিখতে পারে। `info->name`: `info` ঠিকানা হলে `info.name` এর বদলে এভাবে লেখা হয়।
> - `RTC_DATA_ATTR`: ডিপ স্লিপেও এই বাক্সের মান থাকে। `volatile`: এই মান যেকোনো মুহূর্তে বদলাতে পারে, যেমন পালস এলে।
> - `doc["soil"] = 35;`: JSON মেসেজের `soil` ঘরে মান লেখে।
> - `class`: নিজের ফাংশনসহ একটি `struct`। `[&]() { ... }`: নামহীন ছোট ফাংশন।

## 7. A program line by line

This is a real thermostat. You find the file here: [thermostat.ino](code/thermostat/thermostat.ino). The LED is the fan. Connect the DHT22 like in [Lab 1.5](../week-01-iot-foundations/class-2.md) and the LED like in [Lab 0.1](../week-00-basics/class-1.md). No parts yet? Then only read it.

```cpp
// A small thermostat: the fan runs when the room is too hot.
// Wiring: DHT22 DATA -> GPIO 6 (like Lab 1.5)
//         GPIO 15 -> 220 ohm resistor -> LED (+), LED (-) -> GND. The LED is our fan.

#include <DHT.h>

const int FAN_PIN = 15;
const float TOO_HOT = 30.0;            // degrees Celsius
const unsigned long PAUSE = 2000;      // milliseconds

DHT sensor(6, DHT22);
unsigned long lastRead = 0;
bool fanOn = false;

void setup() {
  Serial.begin(115200);
  pinMode(FAN_PIN, OUTPUT);
  sensor.begin();
}

void loop() {
  unsigned long now = millis();
  if (now - lastRead < PAUSE) return;
  lastRead = now;

  float t = sensor.readTemperature();
  if (isnan(t)) {
    Serial.println("No answer from the sensor");
    return;
  }

  fanOn = t > TOO_HOT;
  digitalWrite(FAN_PIN, fanOn ? HIGH : LOW);
  Serial.printf("%.1f C, fan %s\n", t, fanOn ? "ON" : "OFF");
}
```

| Line | What it does |
|---|---|
| `#include <DHT.h>` | uses the library of the sensor. You must install it first |
| `const float TOO_HOT = 30.0;` | the limit. For another customer you change only this line |
| `DHT sensor(6, DHT22);` | makes a sensor with the name `sensor`: type DHT22, at GPIO 6 |
| `unsigned long lastRead = 0;` | remembers the time of the last reading |
| `if (now - lastRead < PAUSE) return;` | not yet 2 seconds? Then leave. `loop()` starts again at once, and the board stays free |
| `float t = sensor.readTemperature();` | asks the sensor and puts the answer into the box `t` |
| `if (isnan(t)) { ... }` | no number came: say it and leave. Never work with a wrong value! |
| `fanOn = t > TOO_HOT;` | is `t` higher than the limit? The answer `true` or `false` goes into the box |
| `digitalWrite(FAN_PIN, fanOn ? HIGH : LOW);` | fan on? Then HIGH, if not LOW |
| `Serial.printf(...)` | writes one line, see below |

**You should see:** `28.4 C, fan OFF`. Hold the sensor in your warm hand for a minute: `30.2 C, fan ON`, and the LED turns on. Is your room already warmer than 30 °C? Then write a limit one degree above your room.

> **বাংলা অনুবাদ**
>
> এটি একটি সত্যিকারের থার্মোস্ট্যাট। এখানে LED হলো ফ্যান। যন্ত্রাংশ না থাকলে শুধু পড়ুন।
>
> - `#include <DHT.h>`: সেন্সরের লাইব্রেরি ব্যবহার করে। আগে ইনস্টল করতে হবে।
> - `const float TOO_HOT = 30.0;`: সীমা। অন্য গ্রাহকের জন্য শুধু এই লাইনটি বদলাবেন।
> - `DHT sensor(6, DHT22);`: `sensor` নামে একটি সেন্সর বানায়: ধরন DHT22, পিন GPIO 6।
> - `lastRead`: শেষ কখন পড়েছি, সেই সময় মনে রাখে।
> - `if (now - lastRead < PAUSE) return;`: ২ সেকেন্ড হয়নি? তাহলে বের হয়ে যাও। `loop()` সাথে সাথে আবার শুরু হয়, তাই বোর্ড আটকে থাকে না।
> - `float t = sensor.readTemperature();`: সেন্সরকে জিজ্ঞেস করে উত্তর `t` বাক্সে রাখে।
> - `if (isnan(t)) { ... }`: সংখ্যা আসেনি: জানাও এবং বের হও। ভুল মান নিয়ে কখনো কাজ করবেন না!
> - `fanOn = t > TOO_HOT;`: `t` কি সীমার চেয়ে বেশি? উত্তর `true` বা `false` বাক্সে যায়।
> - `digitalWrite(...)`: ফ্যান চালু হলে HIGH, না হলে LOW।
>
> **ফলাফল:** `28.4 C, fan OFF`। সেন্সরটি এক মিনিট গরম হাতে ধরে রাখুন: LED জ্বলবে। ঘর আগেই ৩০ ডিগ্রির বেশি গরম? তাহলে ঘরের চেয়ে এক ডিগ্রি বেশি সীমা লিখুন।

## 8. Your turn

1. The fan must start at 28 °C. Which line do you change?
2. Read the sensor only every 10 seconds. Which line?
3. Near 30 °C the fan goes on and off all the time. Make a gap: ON above 30, OFF below 29.
4. The sensor breaks while the fan is off. The room gets hot and nobody knows. Make the program safe.

<details>
<summary>Answers (উত্তর)</summary>

**1.** `const float TOO_HOT = 28.0;`

**2.** `const unsigned long PAUSE = 10000;`

**3.** Take out `fanOn = t > TOO_HOT;` and write two lines. Between 29 and 30 nothing changes.

```cpp
if (t > TOO_HOT) fanOn = true;
if (t < TOO_HOT - 1.0) fanOn = false;
```

**4.** Write this line before the `return;` of the sensor fault. Now the fan runs when the sensor is broken:

```cpp
digitalWrite(FAN_PIN, HIGH);
```

A professional always asks: what is the **safe** state? For a fan it is ON. For a pump or a heater it is OFF.

> **বাংলা:** ৩) `fanOn = t > TOO_HOT;` লাইনটি তুলে দুটি লাইন লিখুন। ২৯ থেকে ৩০ এর মধ্যে কিছুই বদলাবে না, তাই ফ্যান বারবার অন-অফ হবে না। ৪) সেন্সর নষ্ট হলে ফ্যান চালু রাখুন। পেশাদার মানুষ সবসময় ভাবেন: **নিরাপদ** অবস্থা কোনটি? ফ্যানের জন্য চালু, পাম্প বা হিটারের জন্য বন্ধ।
</details>

> **বাংলা অনুবাদ**
>
> ১. ফ্যান ২৮ ডিগ্রিতে চালু হবে। কোন লাইন বদলাবেন?  
> ২. প্রতি ১০ সেকেন্ডে একবার সেন্সর পড়ুন। কোন লাইন?  
> ৩. ৩০ ডিগ্রির কাছে ফ্যান বারবার অন-অফ হয়। ফাঁক রাখুন: ৩০ এর উপরে চালু, ২৯ এর নিচে বন্ধ।  
> ৪. ফ্যান বন্ধ থাকার সময় সেন্সর নষ্ট হলো। ঘর গরম হচ্ছে, কেউ জানে না। প্রোগ্রামটি নিরাপদ করুন।
