# Week 4, Class 2: Updates, secrets, networks and law

[Back to Week 4](README.md) · Before: [Class 1](class-1.md)

**Today you will learn:**
- how to update 100 devices without visiting them
- how to keep passwords out of your code
- how to separate networks and give small rights
- what privacy law asks from you
- how to check a system with a checklist

## 1. Safe updates over the internet (OTA)

Every program has mistakes. One day you must repair yours. With 100 devices in 20 villages, you cannot go with a USB cable. **OTA** (over the air) sends the new program through the internet.

OTA is also the biggest door for an attacker. If attackers can send a program, they own all your devices. So a safe update has these steps:

```mermaid
flowchart TD
    A[Read manifest.json by HTTPS] --> B{Is the version newer?}
    B -->|no| Z[Stop. Nothing to do]
    B -->|yes| C[Download to the free half of the flash]
    C --> D{Is the SHA-256 right?}
    D -->|no| E[Throw it away. Keep the old program]
    D -->|yes| F[Restart with the new program]
    F --> G{Can it reach the server?}
    G -->|no| H[Go back to the old program]
    G -->|yes| I[Accept the new program]
```

The flash memory has two places for a program. The old one stays until the new one is good. If the power goes off in the middle, nothing is lost.

Lab 4.3 does all steps up to the restart. The last part, going back to the old program by itself, is in the template of [Week 10](../week-10-deployment-and-scale/class-2.md#4-managing-a-fleet).

**Never update all devices together.** First 1 device, then 5, then 20, then all. Wait one day between the steps.

> **বাংলা অনুবাদ**
>
> প্রতিটি প্রোগ্রামেই ভুল থাকে। একদিন তা ঠিক করতেই হবে। ২০টি গ্রামে ১০০টি ডিভাইস থাকলে USB তার নিয়ে সব জায়গায় যাওয়া সম্ভব নয়। **OTA** ইন্টারনেট দিয়ে নতুন প্রোগ্রাম পাঠায়।
>
> আক্রমণকারীর জন্যও OTA সবচেয়ে বড় দরজা। সে প্রোগ্রাম পাঠাতে পারলে আপনার সব ডিভাইস তার হয়ে যাবে। তাই নিরাপদ আপডেটের ধাপ:
>
> ১. HTTPS দিয়ে `manifest.json` পড়া।  
> ২. ভার্সন নতুন কি না দেখা।  
> ৩. ফ্ল্যাশের খালি অংশে ডাউনলোড করা।  
> ৪. SHA-256 মিলিয়ে দেখা, না মিললে ফেলে দেওয়া।  
> ৫. নতুন প্রোগ্রাম দিয়ে রিস্টার্ট করা।  
> ৬. সার্ভারে পৌঁছাতে না পারলে পুরনো প্রোগ্রামে ফিরে যাওয়া।
>
> ফ্ল্যাশ মেমরিতে প্রোগ্রামের জন্য দুটি জায়গা থাকে। নতুনটি ভালো প্রমাণিত না হওয়া পর্যন্ত পুরনোটি থেকে যায়।
>
> Lab 4.3 এ রিস্টার্ট পর্যন্ত সব ধাপ আছে। শেষ অংশটি, অর্থাৎ নিজে নিজে পুরনো প্রোগ্রামে ফিরে যাওয়া, আছে [Week 10](../week-10-deployment-and-scale/class-2.md#4-managing-a-fleet) এর টেমপ্লেটে।
>
> **কখনো সব ডিভাইস একসাথে আপডেট করবেন না।** প্রথমে ১টি, তারপর ৫টি, তারপর ২০টি, তারপর সব। প্রতি ধাপের মাঝে একদিন অপেক্ষা করুন।

### Lab 4.3: Your first update over the internet

**Warning:** in this lab the program contains your Wi-Fi password. Anybody can read it from the `.bin` file. So use a **phone hotspot with a temporary password**. Change the password after the lab. In Lab 4.4 you solve this problem.

1. Make a public GitHub repository with the name `my-updates`.
2. In `secrets.h` of [w04_lab3_secure_ota](code/w04_lab3_secure_ota) write the hotspot name, the temporary password, and this address with your GitHub name:
   `https://raw.githubusercontent.com/YOUR_NAME/my-updates/main/manifest.json`
3. Upload [version 1.0.0](code/w04_lab3_secure_ota/w04_lab3_secure_ota.ino) with the USB cable.
4. Now make version 1.0.1. Change `MY_VERSION` to `"1.0.1"`. Choose **Sketch > Export Compiled Binary**. In the `build` folder find the file that ends with `.ino.bin`. Copy it and name it `firmware.bin`.
5. Get its SHA-256:

```powershell
(Get-FileHash firmware.bin -Algorithm SHA256).Hash
```

6. Write `manifest.json`:

```json
{
  "version": "1.0.1",
  "url": "https://raw.githubusercontent.com/YOUR_NAME/my-updates/main/firmware.bin",
  "sha256": "PASTE_THE_HASH_HERE"
}
```

7. Upload `firmware.bin` first, and then `manifest.json` to your repository. Wait up to 5 minutes.

**You should see:** `My version: 1.0.0   Server version: 1.0.1`, then `New program is ready. Restarting...`, then `Program version 1.0.1`.

8. **Test the protection.** Make version 1.0.2, but change one letter of the hash in the manifest. The board must say `Wrong SHA-256!` and keep the old program.

After the lab delete the repository and change the hotspot password.

> **বাংলা অনুবাদ**
>
> **সতর্কতা:** এই ল্যাবে প্রোগ্রামের ভিতরে আপনার Wi-Fi পাসওয়ার্ড থাকে। `.bin` ফাইল থেকে যে কেউ তা পড়তে পারে। তাই **অস্থায়ী পাসওয়ার্ডের ফোন হটস্পট** ব্যবহার করুন এবং ল্যাব শেষে পাসওয়ার্ড বদলে ফেলুন। Lab 4.4 এ এই সমস্যার সমাধান শিখবেন।
>
> ১. GitHub এ `my-updates` নামে একটি পাবলিক রিপোজিটরি বানান।  
> ২. `secrets.h` এ হটস্পটের তথ্য ও manifest এর ঠিকানা লিখুন।  
> ৩. USB দিয়ে ১.০.০ ভার্সন আপলোড করুন।  
> ৪. `MY_VERSION` বদলে ১.০.১ করুন, **Sketch > Export Compiled Binary** চাপুন, `.ino.bin` ফাইলটির নাম দিন `firmware.bin`।  
> ৫. উপরের কমান্ড দিয়ে SHA-256 বের করুন।  
> ৬. `manifest.json` ফাইলটি লিখুন।  
> ৭. আগে `firmware.bin`, তারপর `manifest.json` আপলোড করুন এবং ৫ মিনিট পর্যন্ত অপেক্ষা করুন। বোর্ড নিজে নিজে আপডেট হবে।  
> ৮. **সুরক্ষা পরীক্ষা:** ১.০.২ বানিয়ে manifest এ হ্যাশের একটি অক্ষর বদলে দিন। বোর্ড `Wrong SHA-256!` বলে পুরনো প্রোগ্রাম রেখে দেবে।
>
> শেষে রিপোজিটরি মুছে ফেলুন এবং হটস্পটের পাসওয়ার্ড বদলান।

**For a real product** you need one more lock. An attacker who controls your server can change the file **and** the hash. So companies **sign** the firmware with a private key that is never on the server.

> **বাংলা:** আসল পণ্যে আরও একটি তালা লাগে। কেউ আপনার সার্ভার দখল করলে ফাইল **ও** হ্যাশ দুটিই বদলে দিতে পারে। তাই কোম্পানিগুলো এমন একটি গোপন চাবি দিয়ে ফার্মওয়্যারে **স্বাক্ষর** করে, যা কখনো সার্ভারে রাখা হয় না।

## 2. Keep secrets out of the code

Every day people upload passwords to GitHub by mistake. Robots find them in some minutes.

**Rules:**
1. Never write a password in the `.ino` file.
2. Better: keep it in `secrets.h` and write `secrets.h` in the `.gitignore` file.
3. Best: the device keeps its own settings in flash. The program has no secret inside.
4. Already uploaded by mistake? **Change the password at once.** To delete the file is not enough. The old version stays in the Git history.

> **বাংলা অনুবাদ**
>
> প্রতিদিন মানুষ ভুল করে GitHub এ পাসওয়ার্ড আপলোড করে। রোবট কয়েক মিনিটেই তা খুঁজে পায়।
>
> **নিয়ম:**  
> ১. `.ino` ফাইলে কখনো পাসওয়ার্ড লিখবেন না।  
> ২. ভালো উপায়: `secrets.h` ফাইলে রাখুন এবং `.gitignore` এ তার নাম লিখুন।  
> ৩. সবচেয়ে ভালো: ডিভাইস নিজের সেটিংস ফ্ল্যাশে রাখবে, প্রোগ্রামে কোনো গোপন তথ্য থাকবে না।  
> ৪. ভুল করে আপলোড হয়ে গেছে? **সাথে সাথে পাসওয়ার্ড বদলান।** শুধু ফাইল মুছলে হবে না, কারণ Git এর পুরনো ইতিহাসে তা থেকে যায়।

### Lab 4.4: Settings in flash

1. Upload [w04_lab4_settings_in_flash.ino](code/w04_lab4_settings_in_flash/w04_lab4_settings_in_flash.ino).
2. In the Serial Monitor choose **New Line** and 115200.
3. Type `name=YOUR_WIFI`, then `pass=YOUR_PASSWORD`, then `connect`.
4. Press RST. The board connects by itself. The password is not in the program.
5. Type `clear`. Now you can give the board to another person.

In Week 10 you make this even better: a web page on the phone, no cable.

> **বাংলা:** Serial Monitor এ নাম ও পাসওয়ার্ড লিখে `connect` দিন। RST চাপলেও বোর্ড নিজে নিজে যুক্ত হবে, অথচ প্রোগ্রামে পাসওয়ার্ড নেই। বোর্ড কাউকে দেওয়ার আগে `clear` লিখুন। Week 10 এ ফোনের ওয়েব পেজ দিয়ে তার ছাড়াই এই কাজ করবেন।

## 3. When somebody steals the device

A person with your device in the hand can connect a cable and read the flash. The ESP32-S3 has two strong protections:

- **Flash encryption:** the flash content is locked. A copy is useless.
- **Secure boot:** the chip starts only programs with your signature.

**Careful:** these settings burn small fuses inside the chip. **You cannot undo it.** A mistake makes the board dead forever. Learn it with a cheap extra board and read the official Espressif guide first.

Always do the simple things too: a closed box, no open USB port, and a different password for every device. Then one stolen device does not open the others.

> **বাংলা অনুবাদ**
>
> কেউ আপনার ডিভাইস হাতে পেলে তার লাগিয়ে ফ্ল্যাশ পড়তে পারে। ESP32-S3 এ দুটি শক্তিশালী সুরক্ষা আছে:
>
> - **ফ্ল্যাশ এনক্রিপশন:** ফ্ল্যাশের ভিতরের সবকিছু তালাবদ্ধ থাকে। কপি করলেও কাজে লাগে না।
> - **সিকিউর বুট:** চিপ শুধু আপনার স্বাক্ষর করা প্রোগ্রাম চালায়।
>
> **সাবধান:** এগুলো চালু করলে চিপের ভিতরের ছোট ফিউজ স্থায়ীভাবে পুড়ে যায়। **এটি আর ফেরানো যায় না।** ভুল হলে বোর্ড চিরতরে নষ্ট। আগে সস্তা একটি বাড়তি বোর্ডে শিখুন এবং Espressif এর অফিসিয়াল গাইড পড়ুন।
>
> সহজ কাজগুলোও করুন: বন্ধ বাক্স, খোলা USB পোর্ট না রাখা, আর প্রতিটি ডিভাইসে আলাদা পাসওয়ার্ড। তাহলে একটি চুরি হলেও বাকিগুলো নিরাপদ থাকে।

## 4. Separate the networks

In many offices the printer, the guests' phones and the PLC are in one network. If one phone has a virus, the virus can reach the machines.

```mermaid
flowchart TD
    M[Machine network<br>PLC, sensors] --> F{Firewall}
    O[Office network] --> F
    F --> S[IoT server]
    F --> I[Internet]
```

- Machines get their own network. This is called a **zone** or VLAN.
- A firewall stands between the zones. It opens only the needed ports.
- Guests get an extra Wi-Fi. It goes only to the internet, never to the machines.
- Devices talk **out** to the server. Nobody from the internet talks **in** to a machine.
- Engineers connect from outside only with a **VPN**.

The international standard for this is **IEC 62443**. You do not need all of it now. But if you say this name to a factory IT manager, you are taken seriously.

> **বাংলা অনুবাদ**
>
> অনেক অফিসে প্রিন্টার, অতিথির ফোন আর PLC একই নেটওয়ার্কে থাকে। একটি ফোনে ভাইরাস থাকলে তা মেশিনেও পৌঁছাতে পারে।
>
> - মেশিনের জন্য আলাদা নেটওয়ার্ক রাখুন। একে **জোন** বা VLAN বলে।
> - জোনগুলোর মাঝে ফায়ারওয়াল থাকবে, যা শুধু দরকারি পোর্ট খুলবে।
> - অতিথিদের জন্য আলাদা Wi-Fi থাকবে। সেটি শুধু ইন্টারনেটে যাবে, কখনো মেশিনে নয়।
> - ডিভাইস নিজে **বাইরের** সার্ভারের সাথে কথা বলবে। ইন্টারনেট থেকে কেউ মেশিনের **ভিতরে** ঢুকবে না।
> - ইঞ্জিনিয়াররা বাইরে থেকে শুধু **VPN** দিয়ে যুক্ত হবেন।
>
> এর আন্তর্জাতিক মানদণ্ড হলো **IEC 62443**। এখনই পুরোটা জানতে হবে না। তবে কারখানার IT ম্যানেজারকে এই নামটি বললে তিনি আপনাকে গুরুত্ব দেবেন।

## 5. Give only small rights

In our course server all devices use one user. This is fine for learning. In a real project every device has its **own user** and may use only **its own topics**.

Mosquitto does this with a small rights file:

```text
user farm1-node01
topic write iot/farm1/node01/telemetry
topic write iot/farm1/node01/status
topic read iot/farm1/node01/cmd
```

Now a stolen `node01` can never open the valve of `node02`. This idea is called **least privilege**: give only what is needed, nothing more.

> **বাংলা অনুবাদ**
>
> আমাদের কোর্স সার্ভারে সব ডিভাইস একই ইউজার ব্যবহার করে। শেখার জন্য এটি ঠিক আছে। কিন্তু আসল প্রজেক্টে প্রতিটি ডিভাইসের **নিজের ইউজার** থাকে এবং সে শুধু **নিজের টপিক** ব্যবহার করতে পারে।
>
> তাহলে `node01` চুরি হলেও সে কখনো `node02` এর ভালভ খুলতে পারবে না। এই ধারণাকে **least privilege** বলে: যতটুকু দরকার, শুধু ততটুকু অনুমতি দিন।

## 6. Privacy and law

A temperature is not private. But "Worker 105 went to the toilet 6 times" **is personal data**. Also names, faces, phone numbers, location and health.

**Before you collect personal data, ask:**
1. Do we really need it? Can we do it without names?
2. Did the person agree, in clear words, and can say no?
3. Who can see it? How long do we keep it?
4. Can the person ask us to show or delete it?

**Bangladesh:** Parliament passed a Personal Data Protection Act in 2026, and the cyber security law also changed in 2026. Read the [official text of the data law](http://bdlaws.minlaw.gov.bd/act-1692.html). The site does not open? Try again later. For a real project with personal data, ask a lawyer.

**Customers in Europe?** Then GDPR (personal data) and the Cyber Resilience Act (security of products) also matter.

> **বাংলা অনুবাদ**
>
> তাপমাত্রা ব্যক্তিগত তথ্য নয়। কিন্তু "১০৫ নম্বর শ্রমিক ৬ বার টয়লেটে গেছেন" **ব্যক্তিগত তথ্য**। নাম, মুখের ছবি, ফোন নম্বর, অবস্থান ও স্বাস্থ্যের তথ্যও তাই।
>
> **ব্যক্তিগত তথ্য নেওয়ার আগে প্রশ্ন করুন:**  
> ১. আসলেই দরকার আছে? নাম ছাড়া কি কাজ হয় না?  
> ২. ব্যক্তি কি স্পষ্টভাবে সম্মতি দিয়েছেন? তিনি কি না বলতে পারেন?  
> ৩. কে দেখতে পারবে? কতদিন রাখা হবে?  
> ৪. ব্যক্তি কি তার তথ্য দেখতে বা মুছতে বলতে পারেন?
>
> **বাংলাদেশ:** ২০২৬ সালে সংসদে ব্যক্তিগত উপাত্ত সুরক্ষা আইন পাস হয়েছে এবং সাইবার নিরাপত্তা আইনেও পরিবর্তন এসেছে। [আইনের মূল লেখা](http://bdlaws.minlaw.gov.bd/act-1692.html) পড়ুন। সাইটটি না খুললে পরে আবার চেষ্টা করুন। আসল প্রজেক্টে ব্যক্তিগত তথ্য থাকলে আইনজীবীর পরামর্শ নিন।
>
> **ইউরোপের গ্রাহক থাকলে** GDPR এবং Cyber Resilience Act এর নিয়মও মানতে হতে পারে।

## 7. Security audit checklist

Give 1 point for every "yes". Use this list for your own project and for customers.

| # | Question | Yes = 1 |
|---|---|---|
| 1 | All default passwords are changed | |
| 2 | Every device has its own password | |
| 3 | No password in the program or on GitHub | |
| 4 | Messages use TLS (8883 or 443) | |
| 5 | The device checks the server certificate | |
| 6 | Devices can get updates | |
| 7 | An update is checked before it starts | |
| 8 | Machines are in a separate network | |
| 9 | No machine or dashboard is open to the whole internet | |
| 10 | Every user has only the needed rights | |
| 11 | People who left the company cannot log in | |
| 12 | There is a backup, and somebody tested it | |
| 13 | The machine stays safe when the network is down | |
| 14 | The box is closed and locked | |
| 15 | There is a written plan for an attack | |

**0 to 5:** dangerous. **6 to 10:** needs work. **11 to 15:** good.

> **বাংলা অনুবাদ**
>
> প্রতিটি "হ্যাঁ" এর জন্য ১ পয়েন্ট দিন:
>
> ১. সব ডিফল্ট পাসওয়ার্ড বদলানো হয়েছে। ২. প্রতিটি ডিভাইসের আলাদা পাসওয়ার্ড আছে। ৩. প্রোগ্রামে বা GitHub এ পাসওয়ার্ড নেই। ৪. মেসেজে TLS আছে। ৫. ডিভাইস সার্ভারের সার্টিফিকেট যাচাই করে। ৬. ডিভাইস আপডেট নিতে পারে। ৭. আপডেট চালুর আগে যাচাই হয়। ৮. মেশিন আলাদা নেটওয়ার্কে আছে। ৯. কোনো মেশিন বা ড্যাশবোর্ড পুরো ইন্টারনেটে খোলা নেই। ১০. প্রত্যেকের শুধু দরকারি অনুমতি আছে। ১১. চাকরি ছেড়ে যাওয়া কেউ লগইন করতে পারে না। ১২. ব্যাকআপ আছে এবং তা পরীক্ষা করা হয়েছে। ১৩. নেটওয়ার্ক বন্ধ হলেও মেশিন নিরাপদ থাকে। ১৪. বাক্স বন্ধ ও তালাবদ্ধ। ১৫. আক্রমণ হলে কী করতে হবে তা লেখা আছে।
>
> **০ থেকে ৫:** বিপজ্জনক। **৬ থেকে ১০:** কাজ বাকি আছে। **১১ থেকে ১৫:** ভালো।

## 8. When something bad happens

Panic makes it worse. Write this plan **before** the attack:

1. **Safe:** put the machines in a safe state by hand.
2. **Separate:** take the attacked device out of the network. Do not turn it off yet. You may need the proof.
3. **Tell:** who must know? Owner, IT, customer. Write names and phone numbers.
4. **Repair:** change passwords, install a clean program, use the backup.
5. **Learn:** what happened? What do we change? Write it down. Do not blame a person.

> **বাংলা অনুবাদ**
>
> আতঙ্কে পরিস্থিতি আরও খারাপ হয়। তাই আক্রমণের **আগেই** এই পরিকল্পনা লিখে রাখুন:
>
> ১. **নিরাপদ করুন:** মেশিন হাতে চালিয়ে নিরাপদ অবস্থায় নিন।  
> ২. **আলাদা করুন:** আক্রান্ত ডিভাইস নেটওয়ার্ক থেকে সরান। এখনই বন্ধ করবেন না, প্রমাণ লাগতে পারে।  
> ৩. **জানান:** মালিক, IT, গ্রাহক। আগে থেকে নাম ও ফোন নম্বর লিখে রাখুন।  
> ৪. **ঠিক করুন:** পাসওয়ার্ড বদলান, পরিষ্কার প্রোগ্রাম দিন, ব্যাকআপ ব্যবহার করুন।  
> ৫. **শিখুন:** কী ঘটেছিল, কী বদলাতে হবে তা লিখুন। কাউকে দোষ দেবেন না।

## Quiz

1. Why do we update only one device first?
2. You uploaded a password to GitHub and deleted the file. Is it safe now?
3. What is dangerous when you turn on flash encryption?
4. `node01` may write only to its own topics. What is this idea called?
5. Is "room temperature 28 °C" personal data? Is "Worker 105 arrived at 8:12" personal data?

<details>
<summary>Answers (উত্তর)</summary>

1. If the new program is bad, only one device has a problem. (নতুন প্রোগ্রাম খারাপ হলে শুধু একটি ডিভাইসে সমস্যা হবে।)
2. No. It stays in the history. Change the password. (না। ইতিহাসে থেকে যায়। পাসওয়ার্ড বদলান।)
3. You cannot undo it, and a mistake can kill the board. (এটি ফেরানো যায় না, ভুল হলে বোর্ড নষ্ট হতে পারে।)
4. Least privilege. (যতটুকু দরকার ততটুকু অনুমতি।)
5. No. Yes. (প্রথমটি না, দ্বিতীয়টি হ্যাঁ।)
</details>

**Next:** [Week 5: AI on devices](../week-05-ai-on-devices/README.md)
