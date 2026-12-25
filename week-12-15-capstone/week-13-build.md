# Week 13: Build

[Back to the final project](README.md) · Before: [Week 12](week-12-plan.md) · Next: [Week 14: Test](week-14-test.md)

**This week you will:**
- build in small steps that always work
- save every step with Git
- bring the first real data to the dashboard
- move from the breadboard into a box

| Day | What to do | Time |
|---|---|---|
| 1 | Sensor alone. Then output alone | 3 h |
| 2 | The rule with two limits. Safe start | 3 h |
| 3 | Put it into the template. First data on the server | 3 h |
| 4 | Dashboard and alarm | 3 h |
| 5 | Box, terminals, labels | 3 h |
| 6 | Everything together for 24 hours | 2 h |

> **বাংলা:** এই সপ্তাহে ছোট ছোট ধাপে বানাবেন, প্রতিটি ধাপ Git দিয়ে সংরক্ষণ করবেন, আসল ডেটা ড্যাশবোর্ডে আনবেন এবং ব্রেডবোর্ড থেকে বাক্সে নিয়ে যাবেন।

## 1. One thing at a time

The most common mistake: connect everything, upload everything, nothing works, and nobody knows why.

**The right order:**

1. Sensor alone, number in the Serial Monitor. Is it true? Compare it.
2. Output alone (LED first, relay later). ON for 1 second, OFF for 1 second.
3. The rule on the board, without any network.
4. Network and server.
5. Dashboard.
6. Alarm.
7. Box.

After every step: test, save with Git, drink tea. If step 4 breaks something, you know that the reason is in step 4.

**Use the template from [Week 10](../week-10-deployment-and-scale/class-1.md).** Copy the folder `w10_pro_firmware`, give the folder **and** the `.ino` file the same new name, and write your code only in `my_project.h`.

> **বাংলা অনুবাদ**
>
> সবচেয়ে সাধারণ ভুল: সব একসাথে লাগানো, সব একসাথে আপলোড, কিছুই চলে না, কেন তাও কেউ জানে না।
>
> **সঠিক ক্রম:** ১) শুধু সেন্সর, Serial Monitor এ সংখ্যা, সত্যি কি না মিলিয়ে দেখুন। ২) শুধু আউটপুট (আগে LED, পরে রিলে)। ৩) নেটওয়ার্ক ছাড়া বোর্ডে নিয়ম। ৪) নেটওয়ার্ক ও সার্ভার। ৫) ড্যাশবোর্ড। ৬) অ্যালার্ম। ৭) বাক্স।
>
> প্রতিটি ধাপের পর: পরীক্ষা করুন, Git দিয়ে সংরক্ষণ করুন, চা খান। চতুর্থ ধাপে কিছু ভাঙলে বুঝবেন কারণ চতুর্থ ধাপেই আছে।
>
> **Week 10 এর টেমপ্লেট ব্যবহার করুন।** `w10_pro_firmware` ফোল্ডার কপি করুন, ফোল্ডার **ও** `.ino` ফাইলের একই নতুন নাম দিন, আর শুধু `my_project.h` এ কোড লিখুন।

## 2. Save your work with Git

Git is a time machine for files. Every "commit" is a photo of your project. You can always go back. And GitHub shows the world what you can do.

**One time only:**

1. Install [Git](https://git-scm.com) and make a free account at [github.com](https://github.com).
2. On GitHub press **New repository**. Give it a name, for example `smart-irrigation`. Leave it empty.
3. In PowerShell go to your project folder and tell Git who you are:

```powershell
git config --global user.name "Your Name"
```

```powershell
git config --global user.email "your-email@example.com"
```

This email will be visible to everybody. GitHub can give you a hidden address: **Settings > Emails > Keep my email addresses private**.

**Start the project:**

```powershell
git init -b main
```

```powershell
"secrets.h" | Out-File .gitignore -Encoding ascii
```

```powershell
git remote add origin https://github.com/YOUR_NAME/smart-irrigation.git
```

**Every day, three commands:**

```powershell
git add .
```

```powershell
git commit -m "Pump stops when the tank is empty"
```

```powershell
git push -u origin main
```

**Before every push ask:** is there a password, a Wi-Fi name, a token or a phone number in my files? Deleting it later does **not** help, because Git remembers everything. If it happens, change the password at once.

> **বাংলা অনুবাদ**
>
> Git হলো ফাইলের টাইম মেশিন। প্রতিটি "commit" আপনার প্রজেক্টের একটি ছবি। যেকোনো সময় আগের অবস্থায় ফেরা যায়। আর GitHub সবাইকে দেখায় আপনি কী পারেন।
>
> **শুধু একবার:** Git ইনস্টল করুন, github.com এ অ্যাকাউন্ট খুলুন, **New repository** চেপে খালি একটি রিপোজিটরি বানান। তারপর PowerShell এ নিজের নাম ও ইমেইল দিন। এই ইমেইল সবাই দেখতে পাবে। GitHub এর **Settings > Emails > Keep my email addresses private** থেকে লুকানো ঠিকানা নিতে পারেন।
>
> **প্রতিদিন তিনটি কমান্ড:** `git add .` (সব ফাইল নাও), `git commit -m "কী করলাম"` (ছবি তোলো), `git push` (GitHub এ পাঠাও)।
>
> **প্রতিবার push এর আগে জিজ্ঞেস করুন:** ফাইলে কি কোনো পাসওয়ার্ড, Wi-Fi এর নাম, টোকেন বা ফোন নম্বর আছে? পরে মুছলে **লাভ নেই**, কারণ Git সব মনে রাখে। ভুল হয়ে গেলে সাথে সাথে পাসওয়ার্ড বদলান।

## 3. From the breadboard to the box

A breadboard is for the table only. The wires fall out when somebody closes the door.

1. **Before you solder:** let the circuit run on the breadboard for one day. New to soldering? Read [Solder your first pins](../reference/soldering.md).
2. Use a prototype board and **screw terminals** for every cable that goes outside.
3. Put the ESP32 on **pin sockets**, so you can change it in one minute.
4. Power: a good 5 V supply with 2 A or more. A relay and Wi-Fi together need short, strong pulses. Put a 470 µF capacitor near the board.
5. A fuse at the input.
6. Drill the holes at the **bottom** of the box. Use cable glands.
7. The antenna of the ESP32 looks to the outside, away from metal. In a metal box you need a board with an external antenna.
8. Labels on every cable. Take a photo.

**220 V?** If your project switches 220 V, a licensed electrician makes this part, in a separate box with a contactor ([Week 6](../week-06-precision-agriculture/class-1.md)). For the presentation a 12 V pump or a lamp is enough.

> **বাংলা অনুবাদ**
>
> ব্রেডবোর্ড শুধু টেবিলের জন্য। দরজা জোরে বন্ধ করলেও তার খুলে যায়।  
> ১. ঝালাইয়ের আগে ব্রেডবোর্ডে এক দিন চালিয়ে দেখুন। ঝালাই নতুন হলে [এই পাতাটি](../reference/soldering.md) পড়ুন।  
> ২. প্রোটোটাইপ বোর্ড ব্যবহার করুন, বাইরে যাওয়া প্রতিটি তারের জন্য **স্ক্রু টার্মিনাল**।  
> ৩. ESP32 **পিন সকেটে** বসান, যাতে এক মিনিটে বদলানো যায়।  
> ৪. ভালো ৫ ভোল্ট ২ অ্যাম্পিয়ার সাপ্লাই নিন। বোর্ডের কাছে ৪৭০ µF ক্যাপাসিটর দিন।  
> ৫. ইনপুটে একটি ফিউজ।  
> ৬. বাক্সের **নিচে** ছিদ্র করুন, ক্যাবল গ্ল্যান্ড লাগান।  
> ৭. ESP32 এর অ্যান্টেনা বাইরের দিকে ও ধাতু থেকে দূরে রাখুন।  
> ৮. প্রতিটি তারে লেবেল দিন, ছবি তুলুন।
>
> **২২০ ভোল্ট?** লাগলে লাইসেন্সধারী ইলেকট্রিশিয়ান আলাদা বাক্সে কন্টাক্টরসহ সেই অংশ বানাবেন। উপস্থাপনার জন্য ১২ ভোল্টের পাম্প বা বাতিই যথেষ্ট।

## 4. Dashboard and alarm

1. Start your server ([guide](../server/README.md)). Your device appears in **IoT Course - Device health** by itself.
2. In Grafana open **IoT Course - Overview** and save a copy with your own name.
3. Answer three questions on the first screen: **Is everything OK? What is happening now? What was the last 24 hours like?** Delete everything else.
4. Add one alarm in Node-RED (Week 3, Lab 3.3). Copy a rule and change it. An alarm has a start and an end, so the phone does not ring 100 times.
5. Ask the user to look at the dashboard for 10 seconds. Then ask: "What did you see?" If the answer is wrong, make it simpler.

> **বাংলা অনুবাদ**
>
> ১. সার্ভার চালু করুন। ডিভাইসটি নিজে থেকেই **Device health** ড্যাশবোর্ডে দেখা যাবে।  
> ২. Grafana তে **Overview** ড্যাশবোর্ড খুলে নিজের নামে একটি কপি সংরক্ষণ করুন।  
> ৩. প্রথম স্ক্রিনে তিনটি প্রশ্নের উত্তর রাখুন: **সব ঠিক আছে? এখন কী হচ্ছে? গত ২৪ ঘণ্টা কেমন ছিল?** বাকি সব মুছে দিন।  
> ৪. Node-RED এ একটি অ্যালার্ম যোগ করুন। অ্যালার্মের শুরু ও শেষ থাকবে, যাতে ফোন ১০০ বার না বাজে।  
> ৫. ব্যবহারকারীকে ১০ সেকেন্ড ড্যাশবোর্ড দেখতে দিন। তারপর জিজ্ঞেস করুন: "কী দেখলেন?" ভুল বললে আরও সহজ করুন।

## 5. When nothing works

Do not change ten things at once. **Cut the problem in half.**

| Question | If no |
|---|---|
| 1. Does the board print something in the Serial Monitor? | power, cable, port, upload |
| 2. Is the sensor number right in the Serial Monitor? | sensor wiring, pin number |
| 3. Is the device connected to Wi-Fi? | name, password, only 2.4 GHz |
| 4. Does the message arrive in MQTTX? | server address, user, topic |
| 5. Is the value in InfluxDB? | JSON format, topic plan |
| 6. Is it on the dashboard? | time range, site and device name |

Look for the **first "no"**. The mistake is there, not later.

**The rubber duck trick:** explain the problem aloud, line by line, to a friend or a toy duck. Many mistakes show themselves while you talk.

**Ask for help like a professional:** what I want, what I see (exact text), what I tried, a photo of the wiring, the shortest program that shows the problem.

> **বাংলা অনুবাদ**
>
> একসাথে দশটি জিনিস বদলাবেন না। **সমস্যাকে অর্ধেক করুন।** ধাপে ধাপে দেখুন:  
> ১. Serial Monitor এ কিছু লেখা আসে? না হলে: পাওয়ার, তার, পোর্ট।  
> ২. সেন্সরের সংখ্যা ঠিক? না হলে: সেন্সরের তার, পিন নম্বর।  
> ৩. Wi-Fi যুক্ত? না হলে: নাম, পাসওয়ার্ড, শুধু ২.৪ GHz।  
> ৪. MQTTX এ মেসেজ আসে? না হলে: সার্ভারের ঠিকানা, ইউজার, টপিক।  
> ৫. InfluxDB তে মান আছে? না হলে: JSON এর গঠন, টপিকের নিয়ম।  
> ৬. ড্যাশবোর্ডে আছে? না হলে: সময়সীমা, সাইট ও ডিভাইসের নাম।
>
> **প্রথম "না"** কোথায় খুঁজুন। ভুল সেখানেই, পরে নয়।
>
> **রাবারের হাঁসের কৌশল:** সমস্যাটি জোরে জোরে, লাইন ধরে ধরে বন্ধু বা খেলনা হাঁসকে বোঝান। বলতে বলতেই অনেক ভুল ধরা পড়ে।
>
> **পেশাদারের মতো সাহায্য চান:** কী চাই, কী দেখছি (হুবহু লেখা), কী চেষ্টা করেছি, তারের ছবি, আর সবচেয়ে ছোট প্রোগ্রাম যাতে সমস্যাটি দেখা যায়।

## Result of this week

- [ ] The rule works without internet
- [ ] Data is on the dashboard, one alarm works
- [ ] The device is in a box with labels
- [ ] It ran for 24 hours
- [ ] At least 5 commits on GitHub, no passwords inside

> **বাংলা:** সপ্তাহ শেষে: নিয়ম ইন্টারনেট ছাড়াও চলে, ড্যাশবোর্ডে ডেটা ও একটি অ্যালার্ম আছে, ডিভাইস লেবেলসহ বাক্সে, ২৪ ঘণ্টা চলেছে, GitHub এ অন্তত ৫টি commit এবং কোনো পাসওয়ার্ড নেই।

**Next:** [Week 14: Test](week-14-test.md)
