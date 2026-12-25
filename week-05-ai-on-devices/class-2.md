# Week 5, Class 2: Train a model and run it on the ESP32

[Back to Week 5](README.md) · Before: [Class 1](class-1.md)

**Today you will learn:**
- how a model learns, and why it needs an exam
- how to read the exam result
- how to run the model on the ESP32
- where AI helps on a farm and in a factory, and where it does not

## 1. Training and exam

Think about school. The teacher gives 100 questions with answers for practice. The exam has **new** questions. With the same questions, students only learn the answers by heart.

A model is the same. We split the data:

| Part | How much | Use |
|---|---|---|
| Training data | 75% | The model learns |
| Test data | 25% | The exam. The model has never seen it |

There are two different steps:
- **Training** needs much calculation. Your PC does it one time.
- **Inference** (using the model) needs little calculation. The ESP32 does it every second.

> **বাংলা অনুবাদ**
>
> স্কুলের কথা ভাবুন। শিক্ষক অনুশীলনের জন্য উত্তরসহ ১০০টি প্রশ্ন দেন। পরীক্ষায় দেন **নতুন** প্রশ্ন। একই প্রশ্ন দিলে ছাত্ররা শুধু মুখস্থ করবে।
>
> মডেলের ক্ষেত্রেও তাই। ডেটা দুই ভাগ করি:
> - **ট্রেনিং ডেটা (৭৫%):** এটি দেখে মডেল শেখে।
> - **টেস্ট ডেটা (২৫%):** এটি পরীক্ষা। মডেল আগে কখনো দেখেনি।
>
> দুটি আলাদা ধাপ আছে:
> - **ট্রেনিং:** অনেক হিসাব লাগে। আপনার পিসি একবার করে।
> - **ইনফারেন্স (মডেল ব্যবহার):** অল্প হিসাব লাগে। ESP32 প্রতি সেকেন্ডে করে।

## 2. Train your first model

You need only Python. No other package. Run this in the course folder:

```powershell
python tools/train_vibration_model.py week-05-ai-on-devices/code/vibration_sample.csv --out model.h
```

**You should see:**

```text
225 lines for training, 75 lines for the exam.
Exam result: 92 % correct
  normal and said normal : 36
  problem and found it   : 33
  false alarm            : 4
  missed problem         : 2
Saved model.h
```

The file `model.h` has only some numbers. This is your model! For every feature there is a **weight**. A big weight means: this feature is important for the decision.

Now use your own file: write `my_data.csv` in place of the sample file.

> **বাংলা অনুবাদ**
>
> শুধু Python লাগবে, অন্য কোনো প্যাকেজ নয়। কোর্সের ফোল্ডারে কমান্ডটি চালান।
>
> `model.h` ফাইলে শুধু কিছু সংখ্যা আছে। এটাই আপনার মডেল! প্রতিটি ফিচারের একটি **weight** বা ওজন আছে। ওজন বেশি মানে সিদ্ধান্তে সেই ফিচারের গুরুত্ব বেশি।
>
> এবার নমুনা ফাইলের জায়গায় আপনার নিজের `my_data.csv` দিয়ে চালান।

## 3. Read the exam result like a professional

"92% correct" sounds good. But it does not tell the whole story. Put the four numbers in a table. It is called a **confusion matrix**:

| | Model says: normal | Model says: problem |
|---|---|---|
| **Really normal** (40) | 36 correct | **4 false alarms** |
| **Really a problem** (35) | **2 missed** | 33 found |

- Problems found: 33 of 35 = **94%**
- False alarms: 4 of 40 = **10%**

**Which mistake is worse?** It depends on the job:

| Job | Worse mistake |
|---|---|
| Fire alarm | A missed fire |
| Message to a manager at night | A false alarm. After 10 false alarms the manager turns it off |

**A famous trap.** A machine is good for 99 days and bad for 1 day. A stupid model that always says "normal" is 99% correct. And it is useless. So never look only at "percent correct".

> **বাংলা অনুবাদ**
>
> "৯২% সঠিক" শুনতে ভালো, কিন্তু পুরো সত্য বলে না। চারটি সংখ্যা একটি টেবিলে সাজান। একে **কনফিউশন ম্যাট্রিক্স** বলে।
>
> - আসল সমস্যার মধ্যে ধরা পড়েছে: ৩৫টির মধ্যে ৩৩টি = **৯৪%**
> - ভুল অ্যালার্ম: ৪০টির মধ্যে ৪টি = **১০%**
>
> **কোন ভুল বেশি খারাপ?** কাজের ওপর নির্ভর করে। আগুনের অ্যালার্মে আগুন ধরতে না পারা বেশি খারাপ। রাতে ম্যানেজারকে মেসেজ পাঠানোর ক্ষেত্রে ভুল অ্যালার্ম বেশি খারাপ, কারণ ১০টি ভুল অ্যালার্মের পর তিনি ফোনই বন্ধ করে দেবেন।
>
> **একটি বিখ্যাত ফাঁদ:** মেশিন ৯৯ দিন ভালো, ১ দিন খারাপ। যে বোকা মডেল সবসময় "স্বাভাবিক" বলে, সে ৯৯% সঠিক। অথচ একদম অকেজো। তাই কখনো শুধু "কত শতাংশ সঠিক" দেখবেন না।

**How to get fewer false alarms:**

1. **Several in a row.** If 1 of 10 answers is a false alarm, then 3 in a row is about 1 of 1000. With one answer every second this is still about 80 false alarms per day! With **10 in a row** almost none are left. The alarm comes only 10 seconds later. For a motor this is no problem.
2. **A higher limit.** Alarm at 80% and not at 50%. But then you miss more small problems.
3. **Better data.** This is always the best way.

> **বাংলা অনুবাদ**
>
> **ভুল অ্যালার্ম কমানোর উপায়:**  
> ১. **পরপর কয়েকবার।** ১০টির মধ্যে ১টি ভুল হলে পরপর ৩টি ভুল হয় প্রায় ১০০০ এ ১ বার। প্রতি সেকেন্ডে একটি উত্তর হলে তবুও দিনে প্রায় ৮০টি ভুল অ্যালার্ম! **পরপর ১০টি** চাইলে প্রায় শূন্য। অ্যালার্ম আসবে মাত্র ১০ সেকেন্ড পরে, মোটরের জন্য এটি কোনো সমস্যা নয়।  
> ২. **সীমা বাড়ানো।** ৫০% এর বদলে ৮০% এ অ্যালার্ম। তবে তখন ছোট সমস্যা বেশি বাদ পড়বে।  
> ৩. **আরও ভালো ডেটা।** এটিই সবসময় সেরা উপায়।

## 4. TinyML: the model on the ESP32

Our model is **logistic regression**, one of the smallest models. The whole calculation is:

1. Take 5 features.
2. Multiply each one with its weight and add everything.
3. Change the sum into a number from 0 to 1. 0 = normal, 1 = problem.

A big camera model has millions of weights. Ours has 5. For many machine problems a small model is enough. It needs very little time and memory.

> **বাংলা অনুবাদ**
>
> আমাদের মডেলের নাম **লজিস্টিক রিগ্রেশন**, সবচেয়ে ছোট মডেলগুলোর একটি। পুরো হিসাব:
>
> ১. ৫টি ফিচার নেওয়া।  
> ২. প্রতিটিকে তার ওজন দিয়ে গুণ করে সব যোগ করা।  
> ৩. যোগফলকে ০ থেকে ১ এর মধ্যে আনা। ০ মানে স্বাভাবিক, ১ মানে সমস্যা।
>
> ক্যামেরার বড় মডেলে লাখ লাখ ওজন থাকে, আমাদেরটিতে মাত্র ৫টি। মেশিনের অনেক সমস্যার জন্য ছোট মডেলই যথেষ্ট। এতে সময় ও মেমরি খুব কম লাগে।

### Lab 5.3: Your model on the board

1. Copy your new `model.h` into the folder [w05_lab3_tinyml_vibration](code/w05_lab3_tinyml_vibration). It replaces the old file.
2. The wiring is the same as Lab 5.2. Add an **active** buzzer or an LED (with 220 Ω) on **GPIO 39**.
3. Upload [w05_lab3_tinyml_vibration.ino](code/w05_lab3_tinyml_vibration/w05_lab3_tinyml_vibration.ino). Pull out the Wi-Fi router if you like. The board does not need it.
4. Run the fan normally. Then put the tape on the blade again.

**You should see** lines in this form. The problem number is low for the normal fan and high for the fan with tape:

```text
problem:   4 %   thinking time: ... us   ok
problem:  97 %   thinking time: ... us   ALARM
```

The thinking time is in microseconds. 1000 microseconds are 1 millisecond.

The program waits for 3 bad seconds one after another, so you see the alarm quickly. For a real machine write `NEED_IN_ROW = 10` (see part 3).

5. **Test like a professional:** try 5 situations that were not in your training. Hold the table. Change the fan speed. Put the fan on a soft cloth. When does the model fail? Write it down.

> **বাংলা অনুবাদ**
>
> ১. নতুন `model.h` ফাইলটি ল্যাবের ফোল্ডারে কপি করুন। পুরনোটির জায়গায় বসবে।  
> ২. সংযোগ Lab 5.2 এর মতোই। **GPIO 39** এ একটি **active** বাজার (buzzer) বা LED লাগান।  
> ৩. আপলোড করুন। ইন্টারনেট লাগবে না।  
> ৪. ফ্যান স্বাভাবিক চালান, তারপর আবার পাখায় টেপ লাগিয়ে চালান। সমস্যা হলে শতাংশ বেড়ে যাবে এবং ALARM আসবে। এই প্রোগ্রাম পরপর ৩টি খারাপ সেকেন্ডের অপেক্ষা করে। আসল মেশিনের জন্য `NEED_IN_ROW = 10` লিখুন।  
> ৫. **পেশাদারের মতো পরীক্ষা করুন:** ট্রেনিং এ ছিল না এমন ৫টি অবস্থা চেষ্টা করুন। টেবিল ধরে রাখুন, ফ্যানের গতি বদলান, নরম কাপড়ের ওপর রাখুন। মডেল কখন ভুল করে তা লিখে রাখুন।

## 5. Two diseases of a model

**Overfitting.** The model learned the examples by heart. It is perfect in training and bad in the exam. The cure: more and more different data, or a smaller model.

**Drift.** The model was good last year. But the machine is older now, the season is different, or somebody moved the sensor. The model becomes worse, slowly and silently. The cure: check it every month with some new examples. Train it again when needed.

A model is not like a chair that you sell and forget. It is like a garden. Somebody must take care of it. This is a good reason for a **monthly service contract**.

> **বাংলা অনুবাদ**
>
> **ওভারফিটিং:** মডেল উদাহরণগুলো মুখস্থ করে ফেলেছে। ট্রেনিং এ নিখুঁত, কিন্তু পরীক্ষায় খারাপ। সমাধান: আরও বেশি ও নানা ধরনের ডেটা, অথবা ছোট মডেল।
>
> **ড্রিফট:** গত বছর মডেল ভালো ছিল। এখন মেশিন পুরনো হয়েছে, ঋতু বদলেছে, অথবা কেউ সেন্সর সরিয়েছে। মডেল ধীরে ধীরে, নীরবে খারাপ হতে থাকে। সমাধান: প্রতি মাসে নতুন কিছু উদাহরণ দিয়ে যাচাই করা, দরকার হলে আবার ট্রেনিং দেওয়া।
>
> মডেল চেয়ারের মতো নয় যে বিক্রি করে ভুলে যাবেন। এটি বাগানের মতো, যত্ন নিতে হয়। তাই **মাসিক সার্ভিস চুক্তি** করার এটি একটি ভালো কারণ।

## 6. Bigger models: photos and sound

For photos and sound you need a bigger model (a neural network). You do not have to write it from zero:

| Tool | What it does | Cost |
|---|---|---|
| [Edge Impulse](https://edgeimpulse.com) | Collect, train and download as an Arduino library | free plan for developers |
| [Teachable Machine](https://teachablemachine.withgoogle.com) | Train a photo model in the browser in 10 minutes | free |
| [LiteRT for Microcontrollers](https://ai.google.dev/edge/litert/microcontrollers/overview) (before: TensorFlow Lite Micro) | Run neural networks on small chips | free, needs programming |

**On the farm**

- **Sick leaves.** Take photos of healthy and sick leaves with a phone. Train a model. It works well only for the same crop, similar light and similar camera. Always test it in a real field, not only with internet photos. For the final decision ask an agriculture officer.
- **Yield prediction** (how much rice will we get?). You need weather, soil, fertilizer and the real harvest of **several seasons**. With one season of data nobody can make a good prediction. So start to collect today.
- **Livestock.** A collar with a movement sensor learns the normal day of a cow. If she lies much more than normal, look at her. This is anomaly detection again.

**In the factory**

- **Quality control.** A camera finds a missing button or a stain on fabric. Good and constant light is more important than an expensive camera.
- **Predictive maintenance.** Vibration, temperature and current of motors.
- **Safety.** A camera sees a person without a helmet. Think about privacy first (Week 4).

> **বাংলা অনুবাদ**
>
> ছবি ও শব্দের জন্য বড় মডেল (নিউরাল নেটওয়ার্ক) লাগে। শূন্য থেকে লিখতে হবে না। **Edge Impulse** দিয়ে ডেটা সংগ্রহ, ট্রেনিং ও Arduino লাইব্রেরি নামানো যায়। **Teachable Machine** দিয়ে ব্রাউজারেই ১০ মিনিটে ছবির মডেল বানানো যায়।
>
> **খামারে**
> - **রোগাক্রান্ত পাতা:** ফোন দিয়ে ভালো ও রোগাক্রান্ত পাতার ছবি তুলে মডেল ট্রেনিং দিন। একই ফসল, একই রকম আলো ও ক্যামেরায় এটি ভালো কাজ করে। শুধু ইন্টারনেটের ছবি দিয়ে নয়, আসল জমিতে পরীক্ষা করুন। শেষ সিদ্ধান্তের জন্য কৃষি কর্মকর্তার পরামর্শ নিন।
> - **ফলনের পূর্বাভাস:** আবহাওয়া, মাটি, সার ও **কয়েক মৌসুমের** আসল ফলনের তথ্য লাগে। এক মৌসুমের ডেটা দিয়ে ভালো পূর্বাভাস সম্ভব নয়। তাই আজই ডেটা জমানো শুরু করুন।
> - **গবাদিপশু:** গলার বেল্টের সেন্সর গরুর স্বাভাবিক দিন শিখে নেয়। গরু স্বাভাবিকের চেয়ে অনেক বেশি শুয়ে থাকলে খোঁজ নিন।
>
> **কারখানায়**
> - **মান নিয়ন্ত্রণ:** ক্যামেরা না থাকা বোতাম বা কাপড়ের দাগ ধরে। দামি ক্যামেরার চেয়ে ভালো ও স্থির আলো বেশি জরুরি।
> - **আগাম রক্ষণাবেক্ষণ:** মোটরের কম্পন, তাপমাত্রা ও কারেন্ট।
> - **নিরাপত্তা:** হেলমেট ছাড়া মানুষ শনাক্ত করা। আগে গোপনীয়তার কথা ভাবুন (Week 4)।

## 7. AI in the device or on the server?

| | In the device (edge) | On the server or cloud |
|---|---|---|
| Speed | very fast | slower, needs the network |
| Without internet | works | does not work |
| Privacy | data stays there | data travels |
| Model size | small | very big |
| Update | more difficult | easy |

**Good mix:** the device finds "something is strange" and sends only those seconds. The server or a person looks at the details.

**What about AI chat assistants?** They are great helpers for you as an engineer. They explain errors, write a first version of code, and translate manuals. But check every line. And never let a chat assistant open a valve or start a motor directly. For safety use a simple tested rule in the device.

> **বাংলা অনুবাদ**
>
> - **ডিভাইসে (edge):** খুব দ্রুত, ইন্টারনেট ছাড়া চলে, ডেটা বাইরে যায় না। তবে মডেল ছোট হতে হয় এবং আপডেট করা কঠিন।
> - **সার্ভারে বা ক্লাউডে:** মডেল অনেক বড় হতে পারে, আপডেট সহজ। তবে নেটওয়ার্ক লাগে এবং ডেটা বাইরে যায়।
>
> **ভালো মিশ্রণ:** ডিভাইস শুধু "কিছু একটা অস্বাভাবিক" ধরবে এবং সেই কয়েক সেকেন্ডের ডেটা পাঠাবে। বিস্তারিত দেখবে সার্ভার বা মানুষ।
>
> **AI চ্যাট সহকারী?** ইঞ্জিনিয়ার হিসেবে আপনার জন্য এগুলো দারুণ সাহায্যকারী। ভুল বোঝায়, কোডের প্রথম খসড়া লেখে, ম্যানুয়াল অনুবাদ করে। কিন্তু প্রতিটি লাইন নিজে যাচাই করুন। আর কখনো চ্যাট সহকারীকে সরাসরি ভালভ খুলতে বা মোটর চালাতে দেবেন না। নিরাপত্তার জন্য ডিভাইসে সহজ ও পরীক্ষিত নিয়ম রাখুন।

## 8. How to sell AIoT honestly

1. **Do not promise "AI predicts everything".** You do not have data yet.
2. **First sell measuring.** Sensors, dashboard, fixed limits. This already helps from the first day.
3. **After 3 to 6 months** you have normal data. Add anomaly detection.
4. **After some real faults** you have labels. Now you can train a real model.
5. Write in the contract: the model helps people, but it does not replace safety devices.

> **বাংলা অনুবাদ**
>
> ১. **"AI সব আগেই বলে দেবে" এমন প্রতিশ্রুতি দেবেন না।** আপনার কাছে এখনো ডেটা নেই।  
> ২. **আগে মাপার ব্যবস্থা বিক্রি করুন।** সেন্সর, ড্যাশবোর্ড, নির্দিষ্ট সীমা। প্রথম দিন থেকেই এগুলো কাজে লাগে।  
> ৩. **৩ থেকে ৬ মাস পর** স্বাভাবিক ডেটা জমবে। তখন anomaly detection যোগ করুন।  
> ৪. **কয়েকটি আসল সমস্যা ঘটার পর** লেবেল পাবেন। তখন আসল মডেল ট্রেনিং দিতে পারবেন।  
> ৫. চুক্তিতে লিখুন: মডেল মানুষকে সাহায্য করে, কিন্তু নিরাপত্তা যন্ত্রের বিকল্প নয়।

## Quiz

1. Why do we keep 25% of the data for the exam?
2. A model has 50 correct "normal", 10 false alarms, 5 missed, 35 found. How many percent are correct?
3. A model that always says "normal" is 99% correct. Is it good?
4. The model is perfect in training and bad in the exam. What is the name of this problem?
5. A factory has no data of broken motors. How do you start?

<details>
<summary>Answers (উত্তর)</summary>

1. To test with examples that the model has never seen. (যাতে মডেল আগে দেখেনি এমন উদাহরণ দিয়ে পরীক্ষা করা যায়।)
2. (50 + 35) ÷ 100 = 85%. (৮৫%।)
3. No. It finds no problem at all. (না। এটি একটি সমস্যাও ধরতে পারে না।)
4. Overfitting. (ওভারফিটিং।)
5. With measuring, fixed limits and anomaly detection. (মাপা, নির্দিষ্ট সীমা ও anomaly detection দিয়ে।)
</details>

**Next:** [Week 6: Precision agriculture](../week-06-precision-agriculture/README.md)
