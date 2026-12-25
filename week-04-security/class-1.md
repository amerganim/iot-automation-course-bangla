# Week 4, Class 1: Attacks, TLS and signatures

[Back to Week 4](README.md) · Next: [Class 2](class-2.md)

**Today you will learn:**
- how IoT devices are attacked
- how to think like an attacker, so you can protect
- how TLS locks a connection
- how a signature proves who sent a message

## 1. A true story: Mirai

In 2016 a program called **Mirai** searched the internet for cameras and routers. It did not use a clever trick. It only tried about 60 famous passwords, like `admin` / `admin`. Hundreds of thousands of devices opened the door. Then all of them together attacked websites, and big services stopped working for hours.

The owners did not know that their cameras took part in the attack.

**Lesson:** the most common problem is not a genius hacker. It is a **default password** that nobody changed.

> **বাংলা অনুবাদ**
>
> ২০১৬ সালে **Mirai** নামের একটি প্রোগ্রাম ইন্টারনেটে ক্যামেরা ও রাউটার খুঁজে বেড়াত। এটি কোনো চালাক কৌশল ব্যবহার করেনি। শুধু `admin` / `admin` এর মতো প্রায় ৬০টি পরিচিত পাসওয়ার্ড চেষ্টা করেছিল। লাখ লাখ ডিভাইসে ঢুকে পড়তে পেরেছিল। তারপর সবগুলো একসাথে বিভিন্ন ওয়েবসাইটে আক্রমণ করে, আর বড় বড় সেবা কয়েক ঘণ্টা বন্ধ থাকে।
>
> ক্যামেরার মালিকেরা জানতেনই না যে তাদের ক্যামেরা আক্রমণে অংশ নিচ্ছে।
>
> **শিক্ষা:** সবচেয়ে সাধারণ সমস্যা প্রতিভাবান হ্যাকার নয়। সমস্যা হলো না বদলানো **ডিফল্ট পাসওয়ার্ড**।

## 2. What do we protect?

Security has three goals:

| Goal | Question | IoT example |
|---|---|---|
| **Confidentiality** | Can strangers read it? | production numbers of a factory |
| **Integrity** | Can strangers change it? | "2 °C" changed to "8 °C" |
| **Availability** | Does it work when we need it? | an alarm that does not come |

In an office, secret data is the most important. In automation, **availability and integrity** are often more important. A wrong value can open a wrong valve.

> **বাংলা অনুবাদ**
>
> নিরাপত্তার তিনটি লক্ষ্য:
>
> - **গোপনীয়তা (Confidentiality):** অপরিচিত কেউ কি পড়তে পারে? যেমন কারখানার উৎপাদনের হিসাব।
> - **অখণ্ডতা (Integrity):** অপরিচিত কেউ কি বদলাতে পারে? যেমন "২ ডিগ্রি" কে "৮ ডিগ্রি" করে দেওয়া।
> - **প্রাপ্যতা (Availability):** দরকারের সময় কাজ করে কি? যেমন অ্যালার্ম না আসা।
>
> অফিসে গোপন তথ্যই সবচেয়ে জরুরি। কিন্তু অটোমেশনে **প্রাপ্যতা ও অখণ্ডতা** বেশি জরুরি হয়। একটি ভুল মান ভুল ভালভ খুলে দিতে পারে।

## 3. Think like an attacker

Before you protect, draw your system. At every part ask: "What can a bad person do here?" This is called **threat modelling**.

| Part | Attack | Protection |
|---|---|---|
| Device in the field | open the box, copy the program | locked box, no secrets in the code, flash encryption |
| Wi-Fi | guess the password | long password, WPA2 or WPA3 |
| Message on the way | read or change it | TLS |
| Broker | log in as another device | one user for every device, small rights |
| Dashboard | try passwords | long password, second factor, not open to the internet |
| Update | send a fake program | HTTPS, SHA-256, signature |
| People | "I am from IT, give me the password" | training, clear rules |

You cannot protect everything. Start with the attack that is **easy** and **expensive for you**.

> **বাংলা অনুবাদ**
>
> সুরক্ষা দেওয়ার আগে সিস্টেমের ছবি আঁকুন। প্রতিটি অংশে প্রশ্ন করুন: "খারাপ লোক এখানে কী করতে পারে?" একে **থ্রেট মডেলিং** বলে।
>
> - **মাঠের ডিভাইস:** বাক্স খুলে প্রোগ্রাম কপি করতে পারে। তাই তালা দেওয়া বাক্স এবং কোডে কোনো পাসওয়ার্ড না রাখা।
> - **Wi-Fi:** পাসওয়ার্ড অনুমান করতে পারে। তাই লম্বা পাসওয়ার্ড।
> - **পথের মেসেজ:** পড়তে বা বদলাতে পারে। তাই TLS।
> - **ব্রোকার:** অন্য ডিভাইস সেজে ঢুকতে পারে। তাই প্রতিটি ডিভাইসের আলাদা ইউজার।
> - **ড্যাশবোর্ড:** পাসওয়ার্ড চেষ্টা করতে পারে। তাই লম্বা পাসওয়ার্ড ও দ্বিতীয় ধাপের যাচাই।
> - **আপডেট:** নকল প্রোগ্রাম পাঠাতে পারে। তাই HTTPS, SHA-256 ও স্বাক্ষর।
> - **মানুষ:** "আমি IT থেকে বলছি, পাসওয়ার্ড দিন" বলে ঠকাতে পারে। তাই প্রশিক্ষণ ও স্পষ্ট নিয়ম।
>
> সবকিছু রক্ষা করা যায় না। যে আক্রমণ **সহজ** এবং **আপনার ক্ষতি বেশি**, সেটি দিয়ে শুরু করুন।

## 4. TLS: a locked pipe

Without TLS, a message is like a postcard. Every person on the way can read it. With **TLS**, it is in a locked box.

TLS gives three things:

1. **Encryption:** nobody in the middle can read.
2. **Integrity:** nobody can change it without being noticed.
3. **Identity:** the server shows a **certificate**. This is its ID card. A trusted company (a **CA**) signed it.

The device must check the certificate. If you write `setInsecure()`, the device accepts every ID card, also a fake one. Then an attacker can stand in the middle. You will see `setInsecure()` in many internet examples. Use it only for a short test at home.

The device must also know the **time**, because an ID card has an end date.

| Without TLS | With TLS |
|---|---|
| MQTT port 1883 | MQTT port **8883** |
| HTTP port 80 | HTTPS port **443** |

> **বাংলা অনুবাদ**
>
> TLS ছাড়া মেসেজ হলো খোলা পোস্টকার্ডের মতো। পথের সবাই পড়তে পারে। **TLS** থাকলে মেসেজটি তালাবদ্ধ বাক্সে থাকে।
>
> TLS তিনটি জিনিস দেয়:  
> ১. **এনক্রিপশন:** মাঝখানের কেউ পড়তে পারে না।  
> ২. **অখণ্ডতা:** কেউ বদলালে ধরা পড়ে।  
> ৩. **পরিচয়:** সার্ভার তার **সার্টিফিকেট** দেখায়। এটি তার পরিচয়পত্র, যা একটি বিশ্বস্ত প্রতিষ্ঠান (**CA**) স্বাক্ষর করে দিয়েছে।
>
> ডিভাইসকে সার্টিফিকেট যাচাই করতেই হবে। `setInsecure()` লিখলে ডিভাইস যেকোনো পরিচয়পত্র মেনে নেয়, নকল হলেও। তখন আক্রমণকারী মাঝখানে বসে যেতে পারে। ইন্টারনেটের অনেক উদাহরণে এটি দেখবেন। শুধু বাসায় অল্প সময়ের পরীক্ষায় ব্যবহার করুন।
>
> ডিভাইসকে **সময়ও** জানতে হবে, কারণ পরিচয়পত্রের মেয়াদ থাকে।

### Lab 4.1: MQTT with TLS

1. Make `secrets.h` in the folder [w04_lab1_mqtt_tls](code/w04_lab1_mqtt_tls). Keep the host `broker.hivemq.com`.
2. Upload [w04_lab1_mqtt_tls.ino](code/w04_lab1_mqtt_tls/w04_lab1_mqtt_tls.ino).

**You should see:**

```text
Getting the time... OK
Opening a locked connection... OK. The server certificate is good.
Sent (locked): {"uptime":14}
```

3. **Now test the protection.** Change the host to `test.mosquitto.org`. This server uses its own certificate, and no public company signed it. The board must say `failed`. It refuses to talk. This is correct!

**Good to know:** never install a product that you did not test with a bad certificate.

> **বাংলা অনুবাদ**
>
> প্রথমে host `broker.hivemq.com` রেখে আপলোড করুন। "The server certificate is good" দেখাবে।
>
> **এবার সুরক্ষা পরীক্ষা করুন।** host বদলে `test.mosquitto.org` দিন। এই সার্ভার নিজের বানানো সার্টিফিকেট ব্যবহার করে, কোনো পাবলিক প্রতিষ্ঠান এটি স্বাক্ষর করেনি। তাই বোর্ড `failed` দেখাবে এবং কথা বলতে অস্বীকার করবে। এটাই সঠিক আচরণ!
>
> **মনে রাখুন:** খারাপ সার্টিফিকেট দিয়ে পরীক্ষা না করে কোনো পণ্য বসাবেন না।

## 5. Hash, encryption and signature

People often mix these three words:

| Word | Example from life | Can you go back? | Use |
|---|---|---|---|
| **Hash** (SHA-256) | fingerprint | No | Is the file complete and unchanged? |
| **Encryption** | locked box | Yes, with the key | Nobody can read it |
| **Signature** (HMAC) | signature on a cheque | - | Who sent it? Was it changed? |

If you change one letter in a file, the hash becomes totally different.

**Replay attack.** An attacker cannot read or change your message `pump=on`. But the attacker can record it and send it again tomorrow! So every message needs a **counter**. The receiver accepts only a bigger number than before.

> **বাংলা অনুবাদ**
>
> এই তিনটি শব্দ অনেকেই গুলিয়ে ফেলেন:
>
> - **হ্যাশ (SHA-256):** আঙুলের ছাপের মতো। এটি থেকে আসল ডেটা ফেরত পাওয়া যায় না। ফাইলটি পুরো এসেছে কি না এবং বদলেছে কি না, তা যাচাই করে।
> - **এনক্রিপশন:** তালাবদ্ধ বাক্স। চাবি থাকলে খোলা যায়। কেউ পড়তে পারে না।
> - **স্বাক্ষর (HMAC):** চেকের স্বাক্ষরের মতো। কে পাঠিয়েছে এবং কেউ বদলেছে কি না, তা প্রমাণ করে।
>
> ফাইলের একটি অক্ষর বদলালেও হ্যাশ সম্পূর্ণ আলাদা হয়ে যায়।
>
> **রিপ্লে আক্রমণ।** আক্রমণকারী আপনার `pump=on` মেসেজ পড়তে বা বদলাতে পারে না। কিন্তু সে এটি রেকর্ড করে আগামীকাল আবার পাঠাতে পারে! তাই প্রতিটি মেসেজে একটি **কাউন্টার** থাকে। রিসিভার শুধু আগের চেয়ে বড় সংখ্যা গ্রহণ করে।

### Lab 4.2: Sign a message

Upload [w04_lab2_signed_message.ino](code/w04_lab2_signed_message/w04_lab2_signed_message.ino). No wiring is needed.

**You should see:**

```text
Message:   1;pump=on
Signature: cf3d6e2f33ce0c4aa9f7e7531853f026dd2b4b9f304ca774c962c2ef6803ed0f

1) The real message
   ACCEPTED
2) An attacker changes the message
   REFUSED: wrong signature
3) An attacker sends the old message again
   REFUSED: old message. Somebody is repeating it.
4) A new real message
   ACCEPTED
```

Now check it on your PC. The PC and the board must make the same signature:

```powershell
python tools/check_signature.py --key practice-key-change-me --message "1;pump=on"
```

> **বাংলা:** বোর্ড চারটি পরীক্ষা করে: আসল মেসেজ গ্রহণ করে, বদলানো মেসেজ ফিরিয়ে দেয়, পুরনো মেসেজ আবার এলে ফিরিয়ে দেয়, আর নতুন আসল মেসেজ গ্রহণ করে। এরপর পিসিতে একই স্বাক্ষর তৈরি করে মিলিয়ে দেখুন। দুটি একই হতে হবে।

## Quiz

1. What did the Mirai attack use to enter devices?
2. Why does a device need the correct time for TLS?
3. What is wrong with `setInsecure()` in a real product?
4. You want to know if a file was damaged in the download. Hash or encryption?
5. How do you stop a replay attack?

<details>
<summary>Answers (উত্তর)</summary>

1. Default passwords. (ডিফল্ট পাসওয়ার্ড।)
2. A certificate has a start and an end date. (সার্টিফিকেটের মেয়াদ থাকে।)
3. It accepts a fake server. (এটি নকল সার্ভারও মেনে নেয়।)
4. Hash. (হ্যাশ।)
5. With a counter that only goes up. (এমন কাউন্টার দিয়ে, যা শুধু বাড়ে।)
</details>

**Next:** [Class 2: Updates, secrets, networks and law](class-2.md)
