# Week 11, Class 2: Devices that do not become waste

[Back to Week 11](README.md) · Before: [Class 1](class-1.md)

**Today you will learn:**
- the whole life of a device
- how to calculate if your system helps the environment
- how to build something that lives 10 years
- what to do with old batteries and boards
- which questions big buyers will ask

## 1. The life of a device

```mermaid
flowchart TD
    A[Material<br>copper, plastic] --> B[Factory<br>chips and boards]
    B --> C[Transport]
    C --> D[Use<br>electricity, repair]
    D --> E{End of life}
    E -->|repair| D
    E -->|use again| D
    E -->|recycle| A
    E -->|throw away| F[Waste<br>poison in soil and water]
```

We see only the part "use". But a small device can cause a big part of its damage **before** you open the box: mines, chip factories and transport. A study from 2021 found that making a complex IoT device can cause more than 150 times more CO₂ than making a very simple one ([Pirson and Bol](https://arxiv.org/abs/2105.02082)).

**So there are three good rules:**
1. Use the simplest device that does the job.
2. Let it live as long as possible.
3. Close the circle: repair, use again, recycle.

This idea is called the **circular economy**.

> **বাংলা অনুবাদ**
>
> একটি ডিভাইসের জীবন: কাঁচামাল → কারখানা → পরিবহন → ব্যবহার → শেষ। আমরা শুধু "ব্যবহার" অংশটি দেখি। কিন্তু ছোট ডিভাইসের ক্ষতির বড় একটি অংশ ঘটে বাক্স খোলার **আগেই**: খনি, চিপের কারখানা ও পরিবহনে। ২০২১ সালের একটি গবেষণা বলছে, জটিল IoT ডিভাইস বানাতে সরল ডিভাইসের তুলনায় ১৫০ গুণেরও বেশি CO₂ তৈরি হতে পারে।
>
> **তিনটি ভালো নিয়ম:**  
> ১. যে কাজের জন্য যত সরল ডিভাইসে চলে, ততটুকুই ব্যবহার করুন।  
> ২. যত বেশি দিন সম্ভব টিকিয়ে রাখুন।  
> ৩. চক্র পূর্ণ করুন: মেরামত, আবার ব্যবহার, রিসাইকেল।
>
> এই ধারণার নাম **চক্রাকার অর্থনীতি (circular economy)**।

## 2. Does it save more than it uses?

A "smart" system also needs electricity. Is it really green? Do not believe. **Calculate.**

**From units to CO₂:**

| Energy | CO₂ (about) |
|---|---|
| 1 unit (kWh) of electricity in Bangladesh | 0.7 kg |
| 1 liter of diesel | 2.7 kg |
| 1 m³ of natural gas | 1.9 kg |

The electricity number is from [Our World in Data and Ember](https://ourworldindata.org/grapher/carbon-intensity-electricity?tab=line&country=~BGD) for 2025 (696 g). Other sources count in another way and get less, for example 580 g for 2019. **Always write the source and the year** next to your number.

### Lab 11.2: The balance of your system

**Example:** the compressor project from [Week 9](../week-09-energy-management/class-1.md).

| | Power | Units per year |
|---|---|---|
| 10 devices with 0.5 W | 5 W | 5 × 24 × 365 ÷ 1000 = 44 |
| 1 small server PC with 30 W | 30 W | 30 × 24 × 365 ÷ 1000 = 263 |
| **The system uses** | | **307** |
| **The system saves** (leaks repaired) | | 33 units × 300 nights = **9,900** |

Result: it saves **32 times** more than it uses. That is 9,593 units, or about **6.7 tonnes of CO₂ per year**. This system is really green.

**Look again:** the server uses 6 times more than all 10 devices. So one server for many customers is better than one server for each.

**Now your turn:**
1. Measure or estimate the power of your Week 10 device. (USB power meter: volt × ampere.)
2. Calculate the units per year for the devices **and** the server.
3. Estimate the saving: electricity, diesel, water, fertilizer, spoiled goods. Take a low number.
4. Divide: saved ÷ used. Is it more than 10? Good. Less than 2? Then find another reason for your project, or make it simpler.

> **বাংলা অনুবাদ**
>
> "স্মার্ট" সিস্টেমও বিদ্যুৎ খায়। এটি কি সত্যিই পরিবেশবান্ধব? বিশ্বাস করবেন না, **হিসাব করুন**।
>
> বাংলাদেশে ১ ইউনিট বিদ্যুতে প্রায় ০.৭ কেজি CO₂, ১ লিটার ডিজেলে প্রায় ২.৭ কেজি, ১ ঘনমিটার প্রাকৃতিক গ্যাসে প্রায় ১.৯ কেজি। অন্য উৎস অন্যভাবে হিসাব করে। তাই সংখ্যার পাশে **সবসময় উৎস ও বছর লিখুন**।
>
> **উদাহরণ:** ১০টি ডিভাইস বছরে ৪৪ ইউনিট, ছোট সার্ভার ২৬৩ ইউনিট, মোট ৩০৭ ইউনিট খায়। কম্প্রেসরের লিক সারিয়ে বাঁচে ৯,৯০০ ইউনিট। অর্থাৎ যা খায় তার **৩২ গুণ** বাঁচায়, বছরে প্রায় **৬.৭ টন CO₂** কম।
>
> **খেয়াল করুন:** সার্ভার একাই ১০টি ডিভাইসের ৬ গুণ বিদ্যুৎ খায়। তাই প্রতি গ্রাহকের আলাদা সার্ভারের চেয়ে অনেক গ্রাহকের জন্য একটি সার্ভার ভালো।
>
> **এবার আপনার পালা:** ১) ডিভাইসের ক্ষমতা মাপুন। ২) ডিভাইস **ও** সার্ভারের বার্ষিক ইউনিট হিসাব করুন। ৩) সাশ্রয় অনুমান করুন, কম করে ধরুন। ৪) ভাগ করুন: সাশ্রয় ÷ খরচ। ১০ এর বেশি হলে ভালো। ২ এর কম হলে প্রজেক্টের অন্য কারণ খুঁজুন অথবা আরও সরল করুন।

## 3. Build for 10 years

**Hardware:**

| Bad | Good |
|---|---|
| glued box | screws |
| special battery inside | standard battery that the customer can change |
| part from only one shop | common part, a second type is tested |
| no label on the board | version and date on the board |
| sensor soldered to the board | sensor with a plug: it dies first! |

**Software: the hidden danger.** In 2016 a smart home box in the USA (Revolv) stopped working for all customers in one day. The box was fine. The company only turned off its server.

**So promise your customers:**
1. The control works **without** my server (you learned this in Week 6).
2. You have all passwords in an envelope.
3. The server address can be changed in the setup page.
4. You get security updates for 5 years. (Write a number that you can really keep!)
5. If my company closes, you get the program files.

These five sentences sell better than any color brochure.

> **বাংলা অনুবাদ**
>
> **হার্ডওয়্যার:** আঠার বদলে স্ক্রু। বিশেষ ব্যাটারির বদলে সাধারণ ব্যাটারি যা গ্রাহক নিজে বদলাতে পারেন। এক দোকানের যন্ত্রাংশের বদলে সহজলভ্য যন্ত্রাংশ। বোর্ডে ভার্সন ও তারিখ। সেন্সর প্লাগ দিয়ে লাগান, কারণ সেন্সরই সবার আগে নষ্ট হয়!
>
> **সফটওয়্যার, লুকানো বিপদ:** ২০১৬ সালে আমেরিকার একটি স্মার্ট হোম বাক্স (Revolv) এক দিনে সব গ্রাহকের জন্য অচল হয়ে যায়। বাক্স ঠিক ছিল, কোম্পানি শুধু সার্ভার বন্ধ করে দিয়েছিল।
>
> **তাই গ্রাহককে কথা দিন:**  
> ১. আমার সার্ভার **ছাড়াও** নিয়ন্ত্রণ চলবে।  
> ২. সব পাসওয়ার্ড খামে আপনার কাছে থাকবে।  
> ৩. সেটআপ পেজে সার্ভারের ঠিকানা বদলানো যাবে।  
> ৪. ৫ বছর নিরাপত্তা আপডেট পাবেন। (যা সত্যিই রাখতে পারবেন, সেই সংখ্যাই লিখুন!)  
> ৫. আমার কোম্পানি বন্ধ হলে প্রোগ্রামের ফাইল আপনি পাবেন।
>
> যেকোনো রঙিন বিজ্ঞাপনের চেয়ে এই পাঁচটি বাক্য বেশি বিক্রি করে।

## 4. Old batteries and e-waste

**Batteries first, because they can hurt people today:**

| Battery | Danger | What to do |
|---|---|---|
| Lead-acid (UPS, solar, rickshaw) | lead damages the brain of children, acid burns skin | never open it, never melt it. Give it back when you buy a new one |
| Lithium (phone, 18650) | burns when it is bent, wet or short-circuited | tape over the contacts, keep it in a metal box, bring it to a collector |
| Swollen lithium battery | can burn at any moment | do not charge, do not press. Put it outside in sand |

**Electronics:** Bangladesh has e-waste rules since 2021. Makers, assemblers and importers must collect old products: 10% in the first year and 50% after five years. But a study by [Transparency International Bangladesh](https://ti-bangladesh.org/en/articles/story/7488) (end of 2025) says that only about 3% is recycled in a safe, official way. Most of it is burned or broken by hand, often by children.

**What your small company can do now:**
1. Write in every offer: "We take our old devices back, free of charge."
2. Keep a box for old boards and a metal box for batteries.
3. Repair and use again: a board from an old project is perfect for your workshop.
4. Give the rest to a **registered** recycler. Ask the [Department of Environment](https://doe.gov.bd) for the list.
5. Never burn cables for the copper. The smoke is poison.

> **বাংলা অনুবাদ**
>
> **আগে ব্যাটারি, কারণ এগুলো আজই মানুষের ক্ষতি করতে পারে:**
> - **লেড-অ্যাসিড** (UPS, সোলার, রিকশা): সিসা শিশুদের মস্তিষ্কের ক্ষতি করে, অ্যাসিডে ত্বক পোড়ে। কখনো খুলবেন না, গলাবেন না। নতুন কেনার সময় পুরনোটি ফেরত দিন।
> - **লিথিয়াম** (ফোন, 18650): বেঁকে গেলে, ভিজলে বা শর্ট হলে আগুন ধরে। মাথায় টেপ লাগিয়ে ধাতব বাক্সে রাখুন, সংগ্রহকেন্দ্রে দিন।
> - **ফুলে যাওয়া লিথিয়াম ব্যাটারি:** যেকোনো মুহূর্তে আগুন ধরতে পারে। চার্জ দেবেন না, চাপ দেবেন না। বাইরে বালিতে রাখুন।
>
> **ইলেকট্রনিক্স:** ২০২১ সাল থেকে বাংলাদেশে ই-বর্জ্য বিধিমালা আছে। প্রস্তুতকারক, সংযোজনকারী ও আমদানিকারককে পুরনো পণ্য সংগ্রহ করতে হবে: প্রথম বছরে ১০%, পাঁচ বছর পরে ৫০%। কিন্তু ট্রান্সপারেন্সি ইন্টারন্যাশনাল বাংলাদেশের গবেষণা (২০২৫ সালের শেষ) বলছে, মাত্র প্রায় ৩% নিরাপদ ও আনুষ্ঠানিক উপায়ে রিসাইকেল হয়।
>
> **আপনার ছোট কোম্পানি এখনই যা করতে পারে:**  
> ১. প্রতিটি অফারে লিখুন: "আমাদের পুরনো ডিভাইস আমরা বিনামূল্যে ফেরত নিই।"  
> ২. পুরনো বোর্ডের জন্য একটি বাক্স, ব্যাটারির জন্য ধাতব বাক্স রাখুন।  
> ৩. মেরামত করে আবার ব্যবহার করুন।  
> ৪. বাকিটা **নিবন্ধিত** রিসাইক্লারকে দিন। পরিবেশ অধিদপ্তরের কাছে তালিকা চান।  
> ৫. তামার জন্য কখনো তার পোড়াবেন না। ধোঁয়া বিষাক্ত।

## 5. Carbon numbers for a customer

Large clothing brands ask their factories: "How much CO₂ per shirt?" Most factories have only one paper bill per month. Here you can help, because you **measure**.

| Scope | Meaning | Your sensors |
|---|---|---|
| **Scope 1** | fuel that the factory burns: boiler, generator, trucks | gas meter, diesel level |
| **Scope 2** | electricity that it buys | energy meters (Week 9) |
| **Scope 3** | all other things: fabric, transport, waste | mostly papers from suppliers |

**Example:** a factory uses 60,000 units and 5,000 m³ of gas per month and makes 100,000 pieces.

- Electricity: 60,000 × 0.7 = 42,000 kg
- Gas: 5,000 × 1.9 = 9,500 kg
- Together: 51,500 kg ÷ 100,000 pieces = **0.52 kg CO₂ per piece** (scope 1 and 2)

The world standard for this calculation is the [GHG Protocol](https://ghgprotocol.org).

**Never write "100% green" or "eco-friendly" without numbers.** This is greenwashing. Better: "This line used 12% less electricity per piece in June than in May. Measured with meter EM-03."

> **বাংলা অনুবাদ**
>
> বড় পোশাক ব্র্যান্ড কারখানাকে জিজ্ঞেস করে: "প্রতি শার্টে কত CO₂?" বেশিরভাগ কারখানার কাছে মাসে শুধু একটি কাগজের বিল থাকে। এখানেই আপনি সাহায্য করতে পারেন, কারণ আপনি **মাপেন**।
> - **Scope 1:** কারখানা নিজে যে জ্বালানি পোড়ায়: বয়লার, জেনারেটর, ট্রাক।
> - **Scope 2:** কেনা বিদ্যুৎ।
> - **Scope 3:** বাকি সব: কাপড়, পরিবহন, বর্জ্য।
>
> **উদাহরণ:** মাসে ৬০,০০০ ইউনিট বিদ্যুৎ (৪২,০০০ কেজি) ও ৫,০০০ ঘনমিটার গ্যাস (৯,৫০০ কেজি), উৎপাদন ১,০০,০০০ পিস। তাহলে প্রতি পিসে **০.৫২ কেজি CO₂** (Scope 1 ও 2)।
>
> **সংখ্যা ছাড়া কখনো "১০০% সবুজ" বা "পরিবেশবান্ধব" লিখবেন না।** এটি greenwashing। ভালো লেখা: "এই লাইনে মে মাসের তুলনায় জুনে প্রতি পিসে ১২% কম বিদ্যুৎ লেগেছে। মিটার EM-03 দিয়ে মাপা।"

## 6. Rules that come from the buyers

You work in Bangladesh, but your customer sells to Europe. So European rules also reach you:

| Rule | What it wants | When |
|---|---|---|
| **Digital Product Passport** for textiles | data about material and history for every product | not before about 2029 (see [Week 8](../week-08-logistics-and-garments/class-2.md)) |
| **Cyber Resilience Act (CRA)** | connected products that are sold in Europe must be secure and get updates | reporting since 11 September 2026, all duties from 11 December 2027 ([European Commission](https://digital-strategy.ec.europa.eu/en/policies/cra-reporting)) |
| **GDPR** | protection of personal data of people in Europe | now |

**Your chance:** a factory with good data can answer every question in one day. A factory with paper needs three months. You sell this difference.

> **বাংলা অনুবাদ**
>
> আপনি বাংলাদেশে কাজ করেন, কিন্তু আপনার গ্রাহক ইউরোপে বিক্রি করেন। তাই ইউরোপের নিয়ম আপনার কাছেও পৌঁছায়:
> - **ডিজিটাল প্রোডাক্ট পাসপোর্ট:** প্রতিটি পোশাকের উপাদান ও ইতিহাসের তথ্য, প্রায় ২০২৯ সালের আগে নয়।
> - **Cyber Resilience Act:** ইউরোপে বিক্রি হওয়া সংযুক্ত পণ্য নিরাপদ হতে হবে ও আপডেট পেতে হবে। ১১ সেপ্টেম্বর ২০২৬ থেকে সমস্যা জানানোর দায়িত্ব শুরু হয়েছে, ১১ ডিসেম্বর ২০২৭ থেকে সব নিয়ম।
> - **GDPR:** ইউরোপের মানুষের ব্যক্তিগত তথ্যের সুরক্ষা।
>
> **আপনার সুযোগ:** যে কারখানার ডেটা গোছানো, সে সব প্রশ্নের উত্তর এক দিনে দিতে পারে। কাগজের কারখানার তিন মাস লাগে। আপনি এই পার্থক্যটাই বিক্রি করেন।

## Quiz

1. When does a small device cause a big part of its damage?
2. A system uses 200 units per year and saves 150 units per year. Is it green?
3. Why should a sensor have a plug?
4. What do you do with a swollen lithium battery?
5. A factory uses 1,000 units of electricity. How much CO₂ is that, with 0.7 kg per unit? Which scope is it?

<details>
<summary>Answers (উত্তর)</summary>

1. Before we use it: material, factory, transport. (ব্যবহারের আগেই।)
2. No. It uses more than it saves. (না। যা বাঁচায় তার চেয়ে বেশি খায়।)
3. The sensor dies first. With a plug, only the sensor is changed. (সেন্সর আগে নষ্ট হয়। প্লাগ থাকলে শুধু সেন্সর বদলালেই চলে।)
4. Do not charge or press it. Put it outside in sand, then bring it to a collector. (চার্জ বা চাপ দেবেন না। বাইরে বালিতে রাখুন, পরে সংগ্রহকেন্দ্রে দিন।)
5. 700 kg, scope 2. (৭০০ কেজি, Scope 2।)
</details>

**Next:** [Weeks 12 to 15: Your final project](../week-12-15-capstone/README.md)
