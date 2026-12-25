# Week 11, Class 1: People and their data

[Back to Week 11](README.md) · Next: [Class 2](class-2.md)

**Today you will learn:**
- why an engineer must think about people
- who owns the data
- what the new data law in Bangladesh asks
- why an AI can be unfair
- when an engineer must say no

## 1. Technology is power

You install a small sensor. Now somebody can see something that was hidden before. This is power. Power can help, and power can hurt.

| The same sensor | Helps | Hurts |
|---|---|---|
| Counter at a machine | find out why the machine stops | punish the slowest worker |
| GPS in a truck | the customer knows when it arrives | follow the driver on a free day |
| Camera with AI | see a person who fell down | collect faces in secret |
| Smart meter | find waste | see when nobody is at home |

The sensor is not good or bad. **The use decides.** And you, the engineer, are the first person who sees how it could be used.

**The newspaper test:** Imagine that a newspaper writes about your system tomorrow, with your name. Are you proud, or do you want to hide?

> **বাংলা অনুবাদ**
>
> আপনি একটি ছোট সেন্সর বসালেন। এখন কেউ এমন কিছু দেখতে পাচ্ছে যা আগে লুকানো ছিল। এটি এক ধরনের ক্ষমতা। ক্ষমতা উপকারও করে, ক্ষতিও করে।
>
> - **মেশিনের কাউন্টার:** মেশিন কেন থামে তা জানা যায়, আবার সবচেয়ে ধীর শ্রমিককে শাস্তি দিতেও ব্যবহার হতে পারে।
> - **ট্রাকের GPS:** গ্রাহক জানেন পণ্য কখন আসবে, আবার ছুটির দিনে চালকের পিছু নেওয়াও যায়।
> - **AI ক্যামেরা:** কেউ পড়ে গেলে বোঝা যায়, আবার গোপনে মুখের ছবি জমানোও যায়।
> - **স্মার্ট মিটার:** অপচয় ধরা যায়, আবার বাসায় কখন কেউ নেই তাও বোঝা যায়।
>
> সেন্সর নিজে ভালো বা খারাপ নয়। **ব্যবহারই ঠিক করে দেয়।** আর এর ব্যবহার কেমন হতে পারে, তা সবার আগে দেখেন আপনি, অর্থাৎ ইঞ্জিনিয়ার।
>
> **খবরের কাগজের পরীক্ষা:** ভাবুন, আগামীকাল পত্রিকায় আপনার নামসহ আপনার সিস্টেম নিয়ে লেখা হলো। আপনি কি গর্বিত হবেন, নাকি লুকাতে চাইবেন?

## 2. Fair systems at work

Workers are often afraid of new sensors: "Will this machine take my job? Will it watch me?" If they are afraid, they switch it off, cover it or enter wrong data. Then your project fails.

**Five rules for a fair system:**

1. **Tell them first.** Before the installation, explain in Bangla: what is measured, what is not measured, who sees it.
2. **Measure machines and places, not people.** "Line 3 waits for fabric" is useful. "Rahim is slow" is not.
3. **Give something back.** Show the numbers on a screen that the workers also see. Use the andon button (Week 8), so they can ask for help.
4. **A person decides.** Never let a computer punish or dismiss somebody alone.
5. **Train people for the new work.** Somebody must clean the sensors, read the dashboard and repair the machine. The worker who knows the machine for 10 years is the best candidate.

> **বাংলা অনুবাদ**
>
> শ্রমিকরা নতুন সেন্সর দেখে প্রায়ই ভয় পান: "এই যন্ত্র কি আমার চাকরি খাবে? আমার ওপর নজর রাখবে?" ভয় পেলে তারা সেটি বন্ধ করে দেন, ঢেকে রাখেন বা ভুল তথ্য দেন। তখন আপনার প্রজেক্ট ব্যর্থ হয়।
>
> **ন্যায্য সিস্টেমের পাঁচ নিয়ম:**  
> ১. **আগে জানান।** বসানোর আগে বাংলায় বুঝিয়ে বলুন: কী মাপা হবে, কী মাপা হবে না, কে দেখবে।  
> ২. **মেশিন ও জায়গা মাপুন, মানুষ নয়।** "৩ নম্বর লাইন কাপড়ের জন্য অপেক্ষা করছে" কাজের তথ্য। "রহিম ধীর" কাজের তথ্য নয়।  
> ৩. **বিনিময়ে কিছু দিন।** সংখ্যাগুলো এমন স্ক্রিনে দেখান যা শ্রমিকরাও দেখেন। অ্যান্ডন বোতাম দিন, যাতে তারা সাহায্য চাইতে পারেন।  
> ৪. **সিদ্ধান্ত নেবে মানুষ।** কম্পিউটারকে একা কাউকে শাস্তি দিতে বা চাকরি থেকে বাদ দিতে দেবেন না।  
> ৫. **নতুন কাজের প্রশিক্ষণ দিন।** সেন্সর পরিষ্কার, ড্যাশবোর্ড দেখা ও মেরামতের লোক লাগবে। যিনি ১০ বছর ধরে মেশিনটি চেনেন, তিনিই সবচেয়ে যোগ্য।

## 3. Who owns the data?

You measure a fish pond with your device and your server. Whose data is it?

**The simple answer: the data belongs to the customer.** You only take care of it, like a bank takes care of money.

**Data governance** means: these questions have a written answer **before** the first message is sent.

| Question | Example answer |
|---|---|
| Who owns it? | the farm |
| Why do we collect it? | to keep the oxygen safe |
| Who can see it? | the owner and the pond worker |
| Can we use it for other things? | only without names, and only if the farm agrees in writing |
| Where is it stored? | on a server in Dhaka |
| How long? | detailed values 1 year, daily averages 5 years |
| What happens at the end? | the farm gets a CSV file, then we delete everything |

**Why is this good for business?** Because the customer is afraid of two things: "They sell my numbers to my competitor" and "I can never leave them". Your paper answers both.

> **বাংলা অনুবাদ**
>
> আপনার ডিভাইস ও সার্ভার দিয়ে একটি মাছের পুকুর মাপা হচ্ছে। ডেটা কার?
>
> **সহজ উত্তর: ডেটার মালিক গ্রাহক।** আপনি শুধু এর যত্ন নেন, যেমন ব্যাংক টাকার যত্ন নেয়।
>
> **ডেটা গভর্ন্যান্স** মানে: প্রথম মেসেজ পাঠানোর **আগেই** এই প্রশ্নগুলোর লিখিত উত্তর থাকা:
> - মালিক কে? কেন নেওয়া হচ্ছে? কে দেখতে পারবে?
> - অন্য কাজে ব্যবহার করা যাবে? (শুধু নাম ছাড়া, এবং লিখিত সম্মতি থাকলে।)
> - কোথায় রাখা হবে? কত দিন?
> - শেষে কী হবে? (গ্রাহক একটি CSV ফাইল পাবেন, তারপর সব মুছে ফেলা হবে।)
>
> **ব্যবসার জন্য কেন ভালো?** গ্রাহক দুটি ভয় পান: "আমার হিসাব প্রতিযোগীর কাছে বিক্রি করে দেবে" এবং "এদের ছেড়ে কখনো যেতে পারব না"। আপনার এই কাগজ দুটি ভয়ই দূর করে।

### Lab 11.1: A data plan on one page

Take your device from Week 10. Make this table for **every** value that it sends:

| Data | About a person? | Why do we need it? | Who sees it? | Stored where? | How long? | Deleted by |
|---|---|---|---|---|---|---|
| temperature | no | alarm for the server room | owner, technician | server in the office | 1 year | automatic |
| phone number for Telegram | **yes** | to send the alarm | technician only | server settings | until the person leaves | technician |
| … | | | | | | |

Now do three things:

1. **Cross out** every line where the "why" is weak. Data that you do not have cannot be stolen.
2. For every "yes" line write how the person agrees and how the person can say no.
3. Write the date, your name and "next check in 6 months" at the bottom.

**You should see:** at least one line that you do not need. Almost every system collects too much.

> **বাংলা অনুবাদ**
>
> Week 10 এর ডিভাইসটি নিন। এটি যত মান পাঠায়, **প্রতিটির** জন্য টেবিল বানান: কী তথ্য, কোনো ব্যক্তির তথ্য কি না, কেন দরকার, কে দেখে, কোথায় থাকে, কত দিন, কে মুছবে।
>
> ১. যেখানে "কেন" এর উত্তর দুর্বল, সেই লাইন **কেটে দিন**। যে তথ্য আপনার কাছে নেই, তা চুরিও হবে না।  
> ২. ব্যক্তিগত তথ্যের পাশে লিখুন: ব্যক্তি কীভাবে সম্মতি দেবেন এবং কীভাবে না বলতে পারবেন।  
> ৩. নিচে তারিখ, নাম এবং "৬ মাস পরে আবার দেখা হবে" লিখুন।
>
> **দেখবেন:** অন্তত একটি তথ্য আসলে দরকারই নেই। প্রায় সব সিস্টেমই প্রয়োজনের বেশি তথ্য নেয়।

## 4. The law, and the country of your server

Bangladesh has the **Personal Data Protection Act 2026** (Act No. 63 of 2026). A guide from a law office (November 2026) explains it like this:

| Topic | In simple words |
|---|---|
| Who? | every organisation that uses data about people in Bangladesh. Employee data too |
| Reason | you need a lawful reason, usually a free and clear consent. The person can take it back |
| Information | say what you collect, why, how long, and who gets it |
| Sensitive data | NID, passport, fingerprint, face, genetic data: special consent or a special reason |
| Children | under 18 years: a parent or guardian must agree |
| Time | not longer than you need it |
| Security | protect it. A serious leak must be reported |
| Suppliers | a written contract with every company that handles the data. **This is you!** |

Most duties already count. The fines (up to 25 lakh taka, more for very big data users) start later. The detailed rules were not finished at the end of 2026.

This is a summary for learning, not legal advice. Read the [official text of the law](http://bdlaws.minlaw.gov.bd/act-1692.html) (in Bangla; if the site does not open, try again later), a guide at [bdadvocacy.com](https://bdadvocacy.com/guides/personal-data-protection-act-2026-compliance-bangladesh/), and ask a lawyer for a real project.

**Data sovereignty** means: the data follows the law of the country where the server stands. So ask your customer: "Where may the data be stored?"

| Place | Good | Not so good |
|---|---|---|
| In the factory | the data never leaves, it works without internet | the customer needs backup and care |
| Data center in Bangladesh | near, local law | smaller choice |
| Big cloud in another country | very reliable, many tools | foreign law, price in dollars, and big transfers of sensitive data have special rules |

A temperature in a foreign cloud is normally no problem. Fingerprints of 3,000 workers are a big problem.

> **বাংলা অনুবাদ**
>
> বাংলাদেশে এখন **ব্যক্তিগত উপাত্ত সুরক্ষা আইন ২০২৬** (২০২৬ সালের ৬৩ নং আইন) আছে। একটি আইনি প্রতিষ্ঠানের গাইড (নভেম্বর ২০২৬) সহজ ভাষায় যা বলে:
> - **কার জন্য:** বাংলাদেশের মানুষের তথ্য ব্যবহার করে এমন সব প্রতিষ্ঠান। কর্মীদের তথ্যও এর মধ্যে পড়ে।
> - **কারণ:** আইনসম্মত কারণ লাগবে, সাধারণত স্বাধীন ও স্পষ্ট সম্মতি। ব্যক্তি তা ফিরিয়ে নিতে পারেন।
> - **জানানো:** কী নিচ্ছেন, কেন, কত দিন, কে পাবে।
> - **সংবেদনশীল তথ্য:** NID, পাসপোর্ট, আঙুলের ছাপ, মুখ, জিনগত তথ্য: বিশেষ সম্মতি বা বিশেষ কারণ লাগে।
> - **শিশু:** ১৮ বছরের কম হলে বাবা-মা বা অভিভাবকের সম্মতি।
> - **সময় ও নিরাপত্তা:** প্রয়োজনের বেশি দিন নয়, সুরক্ষিত রাখতে হবে, বড় ফাঁস হলে জানাতে হবে।
> - **সরবরাহকারী:** যে কোম্পানি তথ্য সামলায় তার সাথে লিখিত চুক্তি লাগবে। **সেই কোম্পানি আপনি!**
>
> বেশিরভাগ দায়িত্ব এখনই কার্যকর। জরিমানা (২৫ লাখ টাকা পর্যন্ত, খুব বড়দের জন্য আরও বেশি) পরে শুরু হবে। ২০২৬ সালের শেষেও বিস্তারিত বিধিমালা তৈরি শেষ হয়নি। এটি শেখার জন্য সারাংশ, আইনি পরামর্শ নয়। আসল প্রজেক্টে মূল আইন পড়ুন এবং আইনজীবীর সাথে কথা বলুন।
>
> **ডেটার সার্বভৌমত্ব** মানে: সার্ভার যে দেশে, ডেটা সেই দেশের আইন মানে। তাই গ্রাহককে জিজ্ঞেস করুন: "ডেটা কোথায় রাখা যাবে?" কারখানার ভিতরে, বাংলাদেশের ডেটা সেন্টারে, নাকি বিদেশি ক্লাউডে?
>
> তাপমাত্রা বিদেশি ক্লাউডে রাখলে সাধারণত সমস্যা নেই। ৩,০০০ শ্রমিকের আঙুলের ছাপ রাখলে বড় সমস্যা।

## 5. When the AI is unfair

An AI learns from examples (Week 5). If the examples are one-sided, the AI is one-sided too. This is **bias**.

| Project | Mistake | Result |
|---|---|---|
| Defect camera | learned only white fabric | misses holes in black fabric |
| Voice alarm | learned only men's voices | does not understand women |
| Crop model | learned only fields in the north | wrong for the salty soil in the south |
| Animal collar | learned only big cows | always alarms for small ones |

**What a good engineer does:**
1. Asks: "Who or what is **missing** in my examples?"
2. Tests every group alone. "92% correct" can mean 99% for white and 60% for black fabric.
3. Writes the limits in the manual: "Works for fabrics with light colors only."
4. Lets a person decide when the result is important.

**And AI chat tools?** They are great helpers for code and text. But: check everything, test every program, and never put passwords or customer data into a public chat.

> **বাংলা অনুবাদ**
>
> AI উদাহরণ থেকে শেখে। উদাহরণ একপেশে হলে AI ও একপেশে হয়। একে **bias** বা পক্ষপাত বলে।
> - ত্রুটি ধরার ক্যামেরা শুধু সাদা কাপড় দেখে শিখলে কালো কাপড়ের ফুটো ধরতে পারে না।
> - ভয়েস অ্যালার্ম শুধু পুরুষের কণ্ঠে শিখলে নারীর কথা বোঝে না।
> - উত্তরের জমি দেখে শেখা মডেল দক্ষিণের লোনা মাটিতে ভুল করে।
>
> **ভালো ইঞ্জিনিয়ার যা করেন:**  
> ১. প্রশ্ন করেন: "আমার উদাহরণে কে বা কী **বাদ পড়েছে**?"  
> ২. প্রতিটি দলকে আলাদা পরীক্ষা করেন। "৯২% সঠিক" মানে হতে পারে সাদায় ৯৯% আর কালোয় ৬০%।  
> ৩. ম্যানুয়ালে সীমাবদ্ধতা লিখে দেন।  
> ৪. গুরুত্বপূর্ণ বিষয়ে সিদ্ধান্ত মানুষের হাতে রাখেন।
>
> **AI চ্যাট টুল** কোড ও লেখার কাজে দারুণ সহায়ক। তবে সবকিছু যাচাই করুন, প্রতিটি প্রোগ্রাম পরীক্ষা করুন, আর পাবলিক চ্যাটে কখনো পাসওয়ার্ড বা গ্রাহকের তথ্য দেবেন না।

## 6. When you must say no

Some orders are wrong, also if they pay well. Say no when somebody asks you to:

- remove or bridge a **safety device**: emergency stop, door switch, gas alarm
- do dangerous electrical work without a licensed person
- change measured values, for example for a pollution or cold-chain report
- watch people in secret
- say that something is tested when it is not

**How to say no and keep the customer:** first the reason, then a better idea.

> "I cannot bridge the door switch, because somebody can lose a hand. But I see that the door stops you 20 times per day. Let me show you a faster door sensor."

**Ten promises of a good IoT engineer:**

1. Safety comes before money and before speed.
2. I tell the truth about what my system can do.
3. I collect only the data that we need.
4. The customer owns the data.
5. I protect data like my own bank account.
6. I test before I install.
7. I say it when I made a mistake.
8. I do not work outside my knowledge. I call an expert.
9. I write everything down for the next person.
10. I build things that can be repaired.

Print this page. Put it in your workshop. Many engineers follow the [IEEE Code of Ethics](https://www.ieee.org/about/corporate/governance/p7-8.html), which says similar things.

> **বাংলা অনুবাদ**
>
> কিছু কাজ ভুল, ভালো টাকা দিলেও ভুল। না বলুন, যদি কেউ চায়:
> - ইমার্জেন্সি স্টপ, দরজার সুইচ বা গ্যাস অ্যালার্মের মতো **নিরাপত্তা যন্ত্র** খুলে ফেলতে বা বাইপাস করতে
> - লাইসেন্সধারী লোক ছাড়া বিপজ্জনক বৈদ্যুতিক কাজ করতে
> - মাপা মান বদলে দিতে, যেমন দূষণ বা কোল্ড চেইনের রিপোর্টে
> - গোপনে মানুষের ওপর নজর রাখতে
> - পরীক্ষা না করেই "পরীক্ষিত" বলতে
>
> **না বলেও গ্রাহক ধরে রাখার উপায়:** আগে কারণ, তারপর আরও ভালো একটি প্রস্তাব দিন।
>
> **ভালো IoT ইঞ্জিনিয়ারের দশ প্রতিশ্রুতি:**  
> ১. টাকা ও গতির আগে নিরাপত্তা।  
> ২. আমার সিস্টেম কী পারে তা সত্যি বলব।  
> ৩. শুধু দরকারি তথ্য নেব।  
> ৪. ডেটার মালিক গ্রাহক।  
> ৫. নিজের ব্যাংক অ্যাকাউন্টের মতো ডেটা রক্ষা করব।  
> ৬. বসানোর আগে পরীক্ষা করব।  
> ৭. ভুল করলে স্বীকার করব।  
> ৮. যা জানি না তা করব না, বিশেষজ্ঞ ডাকব।  
> ৯. পরের মানুষের জন্য সব লিখে রাখব।  
> ১০. এমন জিনিস বানাব যা মেরামত করা যায়।

## Quiz

1. What is the newspaper test?
2. Who owns the data of a farm?
3. An alarm system stores the phone numbers of 5 technicians. Is this personal data?
4. A customer wants fingerprint data of all workers in a foreign cloud. What do you do?
5. Your AI is 95% correct. Which question do you still ask?

<details>
<summary>Answers (উত্তর)</summary>

1. "Would I be proud if a newspaper wrote about my system tomorrow?" (আগামীকাল পত্রিকায় ছাপা হলে কি গর্বিত হব?)
2. The farm, so the customer. (খামার, অর্থাৎ গ্রাহক।)
3. Yes. (হ্যাঁ।)
4. Stop. Ask if it is really needed, explain that this is sensitive data with special rules, suggest a card without fingerprint or local storage, and ask a lawyer. (থামুন। আসলেই দরকার কি না জিজ্ঞেস করুন, এটি সংবেদনশীল তথ্য বলে জানান, কার্ড বা স্থানীয় সার্ভারের প্রস্তাব দিন, আইনজীবীর পরামর্শ নিন।)
5. "Is it 95% for every group, or bad for one of them?" (প্রতিটি দলের জন্যই কি ৯৫%, নাকি কোনো একটির জন্য খারাপ?)
</details>

**Next:** [Class 2: Devices that do not become waste](class-2.md)
