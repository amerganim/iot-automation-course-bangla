# Example project: smart irrigation

[Back to the final project](../README.md)

A small controller that waters plants when the soil is dry. It protects the pump, works without internet, sends data to your server and calls you when something is wrong.

> **বাংলা:** একটি ছোট কন্ট্রোলার, যা মাটি শুকালে গাছে পানি দেয়। এটি পাম্প রক্ষা করে, ইন্টারনেট ছাড়াও চলে, সার্ভারে ডেটা পাঠায় এবং সমস্যা হলে আপনাকে জানায়।

**What is real here, and what is an example?** The program, wiring, dashboard and report tool are complete. GitHub compiles the program and tests its rules after every change. The customer story and the prices of work are examples. Nobody has run this version on a real pump yet, so **test it yourself** with the list below before you trust it.

> **বাংলা:** প্রোগ্রাম, তারের ছবি, ড্যাশবোর্ড ও রিপোর্ট টুল সম্পূর্ণ। GitHub প্রতিটি পরিবর্তনের পর প্রোগ্রাম কম্পাইল করে ও নিয়মগুলো পরীক্ষা করে। গ্রাহকের গল্প ও কাজের দাম শুধু উদাহরণ। আসল পাম্পে এই ভার্সন এখনো চালানো হয়নি, তাই ভরসা করার আগে নিচের তালিকা দিয়ে **নিজে পরীক্ষা করুন**।

## 1. The problem

Karim (an example) has a plant nursery with 600 pots. One worker waters by hand, about 90 minutes per day. When the worker is ill, plants die. When it rains, they often water too, because nobody thinks about it.

**Success means:** for 7 days nobody waters bed 1 by hand. The soil stays between 35 and 60%. The pump never runs dry.

> **বাংলা অনুবাদ**
>
> করিমের (উদাহরণ) একটি নার্সারিতে ৬০০টি টব আছে। একজন কর্মী দিনে প্রায় ৯০ মিনিট হাতে পানি দেন। তিনি অসুস্থ হলে গাছ মরে যায়। বৃষ্টি হলেও অনেক সময় পানি দেওয়া হয়, কারণ কেউ খেয়াল করে না।
>
> **সাফল্য মানে:** ৭ দিন ১ নম্বর বেডে কেউ হাতে পানি দেবেন না, মাটির আর্দ্রতা ৩৫ থেকে ৬০% এর মধ্যে থাকবে, আর পাম্প কখনো শুকনো চলবে না।

## 2. Parts

| Part | Pieces | About (BDT, Dec 2026) |
|---|---|---|
| ESP32-S3 board (8 MB flash or more) | 1 | 940 to 1,760 |
| Capacitive soil sensor | 1 + 1 spare | 270 to 430 each |
| Flow meter YF-S201 | 1 | 350 to 500 |
| Float switch for the tank | 1 | 110 to 150 |
| Relay module 5 V that works with a 3.3 V signal | 1 | 55 to 120 |
| 12 V DC pump, 12 V supply with fuse, 5 V converter | 1 | ask your shop |
| Button, LED, resistors 220 Ω, 4.7 kΩ, 10 kΩ, 20 kΩ | 1 | ask your shop |
| Box IP65, cable glands, terminals, hose, clips | 1 | ask your shop |

The first five lines are together about 2,000 to 3,400 taka, with the spare sensor. The boring parts (pump, box, supply, hose) can cost as much again.

> **বাংলা:** বাড়তি সেন্সরসহ প্রথম পাঁচটির মোট দাম প্রায় ২,০০০ থেকে ৩,৪০০ টাকা। পাম্প, বাক্স, পাওয়ার সাপ্লাই ও পাইপে আরও ততটাই লাগতে পারে। দাম ডিসেম্বর ২০২৬ এর, কেনার আগে দেখে নিন।

## 3. Wiring

![Wiring of the irrigation controller](images/wiring.svg)

- The YF-S201 gives 5 V pulses, but the ESP32 takes only 3.3 V. So: yellow wire → 10 kΩ → GPIO 7, and 20 kΩ from GPIO 7 to GND. Also put 4.7 kΩ between the yellow and the red wire. Some versions of this sensor can only pull the signal down, and this resistor pulls it up again.
- The pump has its **own** 12 V supply with a fuse. The relay only switches the plus wire of the pump: 12 V plus → fuse → COM, and NO → pump plus ([picture in Week 3](../../week-03-cloud-and-dashboards/class-1.md#5-relay-control-a-big-load)). A diode at the pump protects the relay contact (stripe to plus).
- The relay is on GPIO 41, never on GPIO 40. The chip makes GPIO 40 HIGH at every start, and the pump would run for a moment.
- **A 220 V pump?** Then the relay switches only the coil of a contactor, and a licensed electrician builds this part.

> **বাংলা অনুবাদ**
>
> - YF-S201 এর পালস ৫ ভোল্টের, কিন্তু ESP32 নেয় মাত্র ৩.৩ ভোল্ট। তাই: হলুদ তার → ১০ কিলোওহম → GPIO 7, আর GPIO 7 থেকে GND তে ২০ কিলোওহম। হলুদ ও লাল তারের মাঝেও ৪.৭ কিলোওহম দিন। এই সেন্সরের কিছু ভার্সন সিগন্যাল শুধু নিচে নামাতে পারে, এই রেজিস্টর তাকে আবার উপরে তোলে।
> - পাম্পের **নিজের** ১২ ভোল্ট সাপ্লাই ও ফিউজ থাকবে। রিলে শুধু পাম্পের প্লাস তার অন-অফ করে: ১২ ভোল্টের প্লাস → ফিউজ → COM, আর NO → পাম্পের প্লাস ([Week 3 এর ছবি](../../week-03-cloud-and-dashboards/class-1.md#5-relay-control-a-big-load))। পাম্পের দুই মাথায় একটি ডায়োড দিন (দাগ প্লাসের দিকে)।
> - রিলে থাকে GPIO 41 এ, কখনো GPIO 40 এ নয়। প্রতিবার চালু হওয়ার সময় চিপ GPIO 40 কে HIGH করে দেয়, তখন পাম্প এক মুহূর্ত চলে।
> - **২২০ ভোল্টের পাম্প?** তাহলে রিলে শুধু কন্টাক্টরের কয়েল চালাবে, আর সেই অংশ লাইসেন্সধারী ইলেকট্রিশিয়ান বানাবেন।

## 4. How it thinks

```mermaid
stateDiagram-v2
    [*] --> Waiting
    Waiting --> Pumping: soil under 35 %
    Pumping --> Resting: soil over 60 % or 10 minutes are over
    Resting --> Waiting: after 30 minutes
    Pumping --> Safe_stop: tank empty or sensor fault
    Safe_stop --> Waiting: the problem is gone
    Pumping --> Locked: no water in the pipe, or 3 long runs and still dry
    Locked --> Waiting: a person sends unlock
```

| File | Job |
|---|---|
| [irrigation_logic.h](firmware/capstone_smart_irrigation/irrigation_logic.h) | start, stop, rest, lock. The same file as in Lab 6.2 |
| [flow_logic.h](firmware/capstone_smart_irrigation/flow_logic.h) | is the water really moving? |
| [orders.h](firmware/capstone_smart_irrigation/orders.h) | orders from a person or the server |
| [my_project.h](firmware/capstone_smart_irrigation/my_project.h) | sensors, pump and messages |
| all other files | the template from Week 10, not changed |

**Look at one good idea:** an order can never switch off the safety rules. "Water now" only tells the controller "the soil is very dry". The controller still checks tank, sensor, flow, time and rest.

**And the board does not forget.** Three things stay after a power cut: it is locked, there was no water in the pipe, and automatic mode is off. Power cuts happen often. A restart must never start a broken pump, or a pump that somebody is repairing.

> **বাংলা অনুবাদ**
>
> - মাটি ৩৫% এর নিচে নামলে পাম্প চালু হয়।
> - ৬০% এর ওপরে গেলে বা ১০ মিনিট হয়ে গেলে থামে, তারপর ৩০ মিনিট বিশ্রাম নেয়, যাতে পানি মাটির ভিতরে নামে।
> - ট্যাংক খালি বা সেন্সর নষ্ট হলে সাথে সাথে থামে। সমস্যা মিটলে আবার চলে।
> - পাইপে পানি না এলে, অথবা ৩ বার ১০ মিনিট চলার পরও মাটি শুকনো থাকলে **লক** হয়ে যায়। তখন একজন মানুষ দেখে `unlock` পাঠাবেন।
>
> **একটি ভালো ধারণা:** কোনো নির্দেশই নিরাপত্তার নিয়ম বন্ধ করতে পারে না। "এখন পানি দাও" মানে কন্ট্রোলারকে শুধু বলা "মাটি খুব শুকনো"। ট্যাংক, সেন্সর, পানির প্রবাহ, সময় ও বিশ্রাম সে আগের মতোই দেখে।
>
> **আর বোর্ড ভোলে না।** বিদ্যুৎ গেলেও তিনটি বিষয় মনে থাকে: লক হয়েছে, পাইপে পানি ছিল না, আর স্বয়ংক্রিয় মোড বন্ধ আছে। বিদ্যুৎ তো প্রায়ই যায়। রিস্টার্ট হলেই নষ্ট পাম্প, বা কেউ মেরামত করছেন এমন পাম্প, চালু হওয়া চলবে না।

## 5. Install it step by step

1. Install the libraries **ArduinoMqttClient** and **ArduinoJson**.
2. Open [capstone_smart_irrigation.ino](firmware/capstone_smart_irrigation/capstone_smart_irrigation.ino). Choose the flash size of your board and **Tools > Partition Scheme > 8M with spiffs (3MB APP/1.5MB SPIFFS)**.
3. Change `SETUP_PASSWORD` in [config.h](firmware/capstone_smart_irrigation/config.h).
4. Switch the 12 V supply **off**, then plug in the USB cable and upload. Only one power source at a time! Pull the USB cable out again and switch the 12 V on.
5. Test the relay without a pump. Does it click ON at the start? Then your module works the other way round: in `my_project.h` change `PUMP_ON` to `LOW` and `PUMP_OFF` to `HIGH`, and upload again.
6. Set it up with the phone like in [Lab 10.1](../../week-10-deployment-and-scale/class-1.md): site `farm1`, device `node01`.
7. Start your [server](../../server/README.md) and open the Grafana dashboard **Capstone - Smart irrigation**.

> **বাংলা অনুবাদ**
>
> ১. দুটি লাইব্রেরি ইনস্টল করুন: ArduinoMqttClient ও ArduinoJson।  
> ২. স্কেচটি খুলে Flash Size ও Partition Scheme ঠিক করুন।  
> ৩. `config.h` এ `SETUP_PASSWORD` বদলান।  
> ৪. ১২ ভোল্ট সাপ্লাই **বন্ধ** করে USB ক্যাবল লাগান ও আপলোড করুন। একসাথে শুধু একটি পাওয়ার! তারপর USB ক্যাবল খুলে ১২ ভোল্ট চালু করুন।  
> ৫. পাম্প ছাড়া রিলে পরীক্ষা করুন। শুরুতেই ক্লিক করে চালু হলে আপনার মডিউল উল্টো। তখন `PUMP_ON` কে `LOW` আর `PUMP_OFF` কে `HIGH` করে আবার আপলোড করুন।  
> ৬. Lab 10.1 এর মতো ফোন দিয়ে সেটআপ করুন: সাইট `farm1`, ডিভাইস `node01`।  
> ৭. সার্ভার চালু করে Grafana তে **Capstone - Smart irrigation** ড্যাশবোর্ড খুলুন।

## 6. Orders and answers

Open MQTTX. Listen to `iot/farm1/node01/history` and send orders to `iot/farm1/node01/cmd`:

| Order | What happens |
|---|---|
| `{"water_minutes": 5}` | water for 5 minutes (1 to 10). Not during the 30 minutes of rest |
| `{"water_minutes": 0}` | stop now |
| `{"skip_hours": 12}` | rain is coming: do not start for 12 hours (0 = forget it) |
| `{"auto": 0}` / `{"auto": 1}` | automatic mode off / on. The board remembers it |
| `{"start_below": 30, "stop_above": 55}` | new limits. The board remembers them |
| `{"calibrate": "dry"}` | the sensor is in dry soil **now** |
| `{"calibrate": "wet"}` | the sensor is in wet soil **now** |
| `{"unlock": 1}` | a person checked everything |
| `{"send_seconds": 60}` | send every 60 seconds |

Every message has a number `reason`. It tells you what the controller thinks:

| reason | Meaning | What to do |
|---|---|---|
| 0 | soil is OK | nothing |
| 1 | soil is dry, the pump is running | nothing |
| 2 or 3 | finished: wet, or 10 minutes are over (you see it only for a moment) | nothing |
| 4 | resting | wait |
| 5 | no water: tank is empty, or `flow_fault` is 1 | fill the tank. With `flow_fault`: check the pump, then `unlock` |
| 6 | sensor fault | check cable and sensor |
| 7 | locked | check pump, pipe and sensor, then `unlock` |

> **বাংলা অনুবাদ**
>
> MQTTX এ `iot/farm1/node01/history` শুনুন এবং `iot/farm1/node01/cmd` এ নির্দেশ পাঠান।
> - `water_minutes`: ১ থেকে ১০ মিনিট পানি দাও, ০ মানে এখনই থামো। ৩০ মিনিটের বিশ্রামের সময় চালু হবে না।
> - `skip_hours`: বৃষ্টি আসছে, এত ঘণ্টা চালু হয়ো না।
> - `auto`: স্বয়ংক্রিয় মোড বন্ধ (0) বা চালু (1), বোর্ড মনে রাখে।
> - `start_below`, `stop_above`: নতুন সীমা, বোর্ড মনে রাখে।
> - `calibrate`: সেন্সর এখন শুকনো বা ভেজা মাটিতে আছে।
> - `unlock`: একজন মানুষ সব দেখে নিয়েছেন।
>
> `reason` সংখ্যাটি বলে কন্ট্রোলার কী ভাবছে: ০ সব ঠিক, ১ পাম্প চলছে, ৪ বিশ্রাম, ৫ পানি নেই, ৬ সেন্সরে সমস্যা, ৭ লক হয়ে গেছে।

## 7. Calibrate two things

**The soil sensor** (like Lab 6.1, but over the network):
1. Put the sensor into **dry** soil of the nursery. Wait 1 minute. Send `{"calibrate": "dry"}`.
2. Water a pot well and wait 30 minutes. Put the sensor in. Send `{"calibrate": "wet"}`.
3. Look at `soil_mv` and `soil` in the next message. Wet must show about 100%.

**The flow meter:**
1. Blow strongly into the meter for 5 seconds, in the direction of the arrow. In the next message `liters` is higher. No change? Check the three resistors and the 5 V at the red wire.
2. Note the value `liters`. Pump exactly 10 liters into a bucket. Note `liters` again.
3. New number = 450 × shown liters ÷ 10. Example: it shows 9.0 → 450 × 9.0 ÷ 10 = **405**.
4. Write this number in `PULSES_PER_LITER` and upload again.

> **বাংলা অনুবাদ**
>
> **মাটির সেন্সর:** ১) **শুকনো** মাটিতে সেন্সর দিয়ে ১ মিনিট পর `{"calibrate": "dry"}` পাঠান। ২) একটি টবে ভালো করে পানি দিয়ে ৩০ মিনিট অপেক্ষা করুন, সেন্সর ঢুকিয়ে `{"calibrate": "wet"}` পাঠান। ৩) পরের মেসেজে `soil` দেখুন, ভেজা মাটিতে প্রায় ১০০% দেখাবে।
>
> **ফ্লো মিটার:** ১) তীরের দিকে ৫ সেকেন্ড জোরে ফুঁ দিন, পরের মেসেজে `liters` বাড়বে। না বাড়লে তিনটি রেজিস্টর ও লাল তারের ৫ ভোল্ট দেখুন। ২) ঠিক ১০ লিটার পানি বালতিতে নিন। ৩) নতুন সংখ্যা = ৪৫০ × দেখানো লিটার ÷ ১০। যেমন ৯.০ দেখালে ৪০৫। ৪) এটি `PULSES_PER_LITER` এ লিখে আবার আপলোড করুন।

## 8. Test list

Do all tests with the pump in a bucket. Write your result and the date. After every run the controller rests for 30 minutes. You do not want to wait? Turn the power off and on, then the rest time is over.

| # | I do this | This must happen | My result |
|---|---|---|---|
| 1 | power on, ten times, soil is wet | pump stays OFF, never a short ON | |
| 2 | sensor into dry soil | pump ON in 2 seconds | |
| 3 | sensor into wet soil | pump OFF in 2 seconds | |
| 4 | tank empty (open the float switch) while it pumps | pump OFF in 2 seconds, alert "water tank is empty" | |
| 5 | pull the cable of the soil sensor | pump OFF. If `sensor_ok` stays 1, look at the note below | |
| 6 | close the hose while it pumps | pump OFF after about 20 to 25 seconds, `flow_fault` is 1 | |
| 7 | leave the sensor dry, water runs | pump stops after 10 minutes and rests 30 minutes | |
| 8 | router off for 10 minutes | the rules still work. Later the old data arrives | |
| 9 | `{"water_minutes": 1}` | pump ON for 1 minute, then OFF | |
| 10 | `{"skip_hours": 1}`, soil is dry | pump stays OFF | |
| 11 | `{"start_below": 90, "stop_above": 20}` | nothing changes | |
| 12 | power off and on after new limits | the new limits are still there | |
| 13 | power off and on while `flow_fault` is 1 (do it right after test 6) | `flow_fault` is still 1, the pump stays OFF until `unlock` | |
| 14 | `{"auto": 0}`, then power off and on, soil is dry | pump stays OFF until `{"auto": 1}` | |

**Note for test 5:** a pin without a wire can show any voltage. With a 100 kΩ resistor from GPIO 4 to GND the voltage goes to 0 when the cable is out, and the board sees the fault.

> **বাংলা অনুবাদ**
>
> সব পরীক্ষা বালতিতে পাম্প রেখে করুন এবং ফল ও তারিখ লিখুন। প্রতিবার চলার পর কন্ট্রোলার ৩০ মিনিট বিশ্রাম নেয়। অপেক্ষা করতে না চাইলে বিদ্যুৎ বন্ধ করে আবার চালু করুন। ১ থেকে ৩: চালু, শুকনো, ভেজা। ৪ থেকে ৭: ট্যাংক খালি, সেন্সরের তার খোলা, পাইপ বন্ধ, বেশি সময় চলা। ৮: রাউটার বন্ধ। ৯ থেকে ১১: নির্দেশ ও ভুল নির্দেশ। ১২ থেকে ১৪: বিদ্যুৎ যাওয়ার পরও সেটিংস, পাম্পের সমস্যা ও বন্ধ মোড মনে থাকা। ১৩ নম্বরটি ৬ নম্বরের ঠিক পরেই করুন।
>
> **৫ নম্বর পরীক্ষার নোট:** খালি পিনে যেকোনো ভোল্টেজ দেখাতে পারে। GPIO 4 থেকে GND তে ১০০ কিলোওহম রেজিস্টর দিলে তার খুলে গেলে ভোল্টেজ ০ হয় এবং বোর্ড সমস্যা বুঝতে পারে।

## 9. Ask the data

After some days, run the report tool. The token is `INFLUX_TOKEN` in your `server/settings.env`:

```powershell
python week-12-15-capstone/example-smart-irrigation/analytics/irrigation_report.py --token YOUR_TOKEN --site farm1 --device node01
```

**You should see** something like this:

```text
Messages: 8640   Soil now: 52 %
The soil loses 0.31 % every hour.
Next watering in about 54.8 hours.
Water used in 72 hours: 186 liters
```

How does it know the future? It draws a straight line through the points since the last watering. (52 − 35) ÷ 0.31 = 54.8 hours. This simple forecast is often enough. Hot wind or rain will change it, of course.

**Question for your report:** does the soil dry faster on a hot day? Compare the number "loses … % every hour" with the temperature.

> **বাংলা অনুবাদ**
>
> কয়েক দিন পরে রিপোর্ট টুলটি চালান। এটি বলে: মাটি ঘণ্টায় কত শতাংশ শুকায়, কত ঘণ্টা পরে আবার পানি লাগবে এবং মোট কত লিটার লেগেছে।
>
> ভবিষ্যৎ কীভাবে জানে? শেষবার পানি দেওয়ার পরের বিন্দুগুলোর মধ্য দিয়ে একটি সোজা রেখা টানে। (৫২ − ৩৫) ÷ ০.৩১ = ৫৪.৮ ঘণ্টা। গরম বাতাস বা বৃষ্টি হলে অবশ্য বদলে যাবে।

## 10. Does it pay?

**Example numbers. Ask your own customer!**

| | Taka |
|---|---|
| Parts | 5,500 |
| Work: 12 hours × 500 | 6,000 |
| Visit and travel | 1,500 |
| **Price for one bed** | **13,000** |
| Saved work: 75 minutes per day × 70 taka per hour × 30 days | 2,625 per month |
| **Payback** | **about 5 months** |

The dead plants of one sick week can be worth more than the whole system. But this is hard to prove. So calculate with the saved work, and mention the plants.

> **বাংলা অনুবাদ**
>
> **সংখ্যাগুলো উদাহরণ, নিজের গ্রাহককে জিজ্ঞেস করুন।** এক বেডের দাম ১৩,০০০ টাকা। দিনে ৭৫ মিনিট কাজ বাঁচলে (ঘণ্টায় ৭০ টাকা) মাসে ২,৬২৫ টাকা। টাকা উঠবে **প্রায় ৫ মাসে**।
>
> কর্মী এক সপ্তাহ অসুস্থ থাকলে যে গাছ মরে, তার দাম পুরো সিস্টেমের চেয়ে বেশি হতে পারে। কিন্তু তা প্রমাণ করা কঠিন। তাই হিসাব করুন বাঁচানো কাজ দিয়ে, আর গাছের কথা মুখে বলুন।

## 11. Limits and next steps

- One sensor sees only one pot. For a big bed use 2 or 3 sensors and take the middle value.
- One pump, one zone. For more zones add valves on GPIO 42 and 21.
- The course server speaks MQTT without TLS. Keep it inside your own network ([server guide](../../server/README.md)).

**Ideas for version 2:** Node-RED reads the weather forecast and sends `skip_hours`; a solar panel; LoRa for a field without Wi-Fi.

**For the user:** the wall paper [user guide in Bangla](user-guide-bangla.md) is an example of the one page that every customer must get.

> **বাংলা অনুবাদ**
>
> **সীমাবদ্ধতা:** একটি সেন্সর শুধু একটি টব দেখে। বড় বেডে ২ বা ৩টি সেন্সরের মাঝের মান নিন। একটি পাম্প মানে একটি জোন। কোর্সের সার্ভার নিজের নেটওয়ার্কের ভিতরেই রাখুন।
>
> **ভার্সন ২ এর ধারণা:** Node-RED আবহাওয়ার পূর্বাভাস দেখে `skip_hours` পাঠাবে, সোলার প্যানেল, Wi-Fi ছাড়া মাঠের জন্য LoRa।
>
> **ব্যবহারকারীর জন্য:** [বাংলা ব্যবহারবিধি](user-guide-bangla.md) দেখুন। প্রতিটি গ্রাহককে এমন এক পাতার কাগজ দিন।
