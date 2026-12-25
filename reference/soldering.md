# Solder your first pins

[Reference](README.md) · [Course home](../README.md)

Many modules come with loose pins. A pin that only sits in the hole has no good contact, and the program says `not found`. You must join the pin and the module with melted metal. This is called **soldering**. After 20 pins you can do it.

**No soldering iron yet?** Buy modules "with soldered pins". Or ask a phone repair shop: they do ten pins in some minutes.

> **বাংলা অনুবাদ**
>
> অনেক মডিউলের পিন আলাদা দেওয়া থাকে। পিন শুধু ছিদ্রে ঢুকিয়ে রাখলে ভালো সংযোগ হয় না, তখন প্রোগ্রাম দেখায় `not found`। গলানো ধাতু দিয়ে পিন আর মডিউল জুড়ে দিতে হয়। একে বলে **ঝালাই (soldering)**। ২০টি পিন করলেই হাত ঠিক হয়ে যাবে।
>
> **সোল্ডারিং আয়রন নেই?** "with soldered pins" লেখা মডিউল কিনুন। অথবা ফোন মেরামতের দোকানে নিয়ে যান, কয়েক মিনিটেই দশটি পিন হয়ে যাবে।

## 1. What you need

| Thing | Good to know |
|---|---|
| Soldering iron with a stand | 25 W or more, better with a temperature knob |
| Solder wire, 0.6 to 0.8 mm, with **flux** inside | "60/40" is the easiest, but it has lead in it |
| Wet sponge or metal wool | to clean the tip |
| Old breadboard | it holds the pins straight |
| Multimeter | for the test at the end |
| Cheap prototype board and some pins | to practice. Do not practice on a good module |

**Never use acid flux.** It is made for water pipes. It slowly eats the copper of your board.

> **বাংলা অনুবাদ**
>
> **যা লাগবে:** স্ট্যান্ডসহ সোল্ডারিং আয়রন (২৫ ওয়াট বা বেশি, তাপ বাড়ানো-কমানো গেলে ভালো), ভিতরে **ফ্লাক্স** দেওয়া ০.৬ থেকে ০.৮ মিমি সোল্ডার তার, ভেজা স্পঞ্জ, পুরনো ব্রেডবোর্ড, মাল্টিমিটার, আর অনুশীলনের জন্য সস্তা প্রোটোটাইপ বোর্ড। "60/40" সোল্ডার সবচেয়ে সহজ, তবে এতে সীসা (lead) থাকে।
>
> **অ্যাসিড ফ্লাক্স কখনো ব্যবহার করবেন না।** এটি পানির পাইপের জন্য, বোর্ডের তামা ধীরে ধীরে খেয়ে ফেলে।

## 2. Safety first

- The tip is hotter than 300 °C. Touch only the handle. Put the iron back into the stand every time.
- Open the window. Do not breathe the smoke.
- Solder can have lead in it. Do not eat or drink at the table, and wash your hands afterwards. Keep children away.
- Wear glasses. Hot solder can jump.
- Never solder on a circuit that has power, and never on a battery.
- Finished? Pull out the plug.

> **বাংলা অনুবাদ**
>
> - আয়রনের মাথা ৩০০ ডিগ্রির বেশি গরম। শুধু হাতল ধরুন, প্রতিবার স্ট্যান্ডে রাখুন।
> - জানালা খুলুন, ধোঁয়া নিঃশ্বাসে নেবেন না।
> - সোল্ডারে সীসা থাকতে পারে। টেবিলে কিছু খাবেন না, কাজ শেষে হাত ধোবেন, শিশুদের দূরে রাখুন।
> - চশমা পরুন, গরম সোল্ডার ছিটকে আসতে পারে।
> - পাওয়ার চালু থাকা সার্কিটে বা ব্যাটারিতে কখনো ঝালাই করবেন না।
> - কাজ শেষ? প্লাগ খুলে ফেলুন।

## 3. One pin in five steps

![How to hold the iron and the solder](images/solder-how.svg)

1. Push the long side of the pins into the old breadboard. Put the module on top. Now everything is straight.
2. Set the iron to about 350 °C (solder without lead: up to 400 °C). Wipe the tip on the wet sponge. Melt a little solder on it, until the tip shines.
3. Touch the pin **and** the metal ring at the same time. Count: one, two.
4. Push the solder from the **other** side against the pin and the ring, not against the iron. It melts and flows around the pin.
5. Take the solder away first, then the iron. Do not move anything for three seconds.

Solder the first and the last pin. Is the module straight? Then do the others. Do not stay longer than about 4 seconds at one pin. Too much heat can break the module and melts the breadboard.

> **বাংলা অনুবাদ**
>
> ১. পিনের লম্বা দিক পুরনো ব্রেডবোর্ডে ঢোকান, উপরে মডিউল বসান। এখন সব সোজা থাকবে।  
> ২. আয়রন প্রায় ৩৫০ ডিগ্রিতে দিন (সীসা ছাড়া সোল্ডারে ৪০০ পর্যন্ত)। ভেজা স্পঞ্জে মাথা মুছে অল্প সোল্ডার লাগান, যেন মাথা চকচক করে।  
> ৩. পিন **এবং** ধাতব রিং একসাথে ছুঁয়ে রাখুন। গুনুন: এক, দুই।  
> ৪. **অন্য** পাশ থেকে পিন ও রিংয়ে সোল্ডার ধরুন, আয়রনে নয়। সোল্ডার গলে পিনের চারপাশে ছড়িয়ে যাবে।  
> ৫. আগে সোল্ডার সরান, তারপর আয়রন। তিন সেকেন্ড কিছু নাড়াবেন না।
>
> প্রথমে দুই মাথার দুটি পিন করুন। মডিউল সোজা আছে? তাহলে বাকিগুলো করুন। এক পিনে ৪ সেকেন্ডের বেশি থাকবেন না, বেশি তাপে মডিউল নষ্ট হতে পারে।

## 4. Good or bad?

![Good and bad solder joints](images/solder-check.svg)

| You see | Name | Do this |
|---|---|---|
| a small smooth hill, the hole is closed | good | nothing |
| a part of the hole is open | too little solder | heat it again and add a little |
| a ball that only sits on the pin | cold joint | heat the pin **and** the ring for two seconds, add a little solder |
| two pins are joined | bridge: a short circuit | heat the bridge and pull the tip out between the two pins |

> **বাংলা অনুবাদ**
>
> - **ভালো:** ছোট মসৃণ টিলার মতো, ছিদ্র বন্ধ।
> - **সোল্ডার কম:** ছিদ্রের কিছু অংশ খোলা। আবার গরম করে একটু সোল্ডার দিন।
> - **কোল্ড জয়েন্ট:** পিনের উপর শুধু একটি বল বসে আছে। পিন **ও** রিং দুই সেকেন্ড গরম করে একটু সোল্ডার দিন।
> - **ব্রিজ:** দুটি পিন জোড়া লেগে গেছে, এটি শর্ট সার্কিট। গরম করে দুই পিনের মাঝখান দিয়ে আয়রনের মাথা টেনে আনুন।

## 5. Test before you switch on

Use the beep of the multimeter. The module has **no power** now.

1. From a pin to its own metal ring: it must beep.
2. From one pin to the next pin: it must **not** beep. (Some modules have two GND pins. These two may beep.)
3. From VCC to GND: it must **not** beep. It beeps? Then do not connect the module. Search for the bridge.

**Practice:** solder 20 pins on a cheap prototype board. The first five look bad. That is normal.

> **বাংলা অনুবাদ**
>
> মাল্টিমিটারের শব্দ (beep) ব্যবহার করুন। এখন মডিউলে **কোনো পাওয়ার নেই**।  
> ১. পিন থেকে তার নিজের রিং: শব্দ হতে হবে।  
> ২. এক পিন থেকে পাশের পিন: শব্দ **হবে না**। (কিছু মডিউলে দুটি GND পিন থাকে, এ দুটিতে শব্দ হতে পারে।)  
> ৩. VCC থেকে GND: শব্দ **হবে না**। শব্দ হলে মডিউল লাগাবেন না, ব্রিজটি খুঁজুন।
>
> **অনুশীলন:** সস্তা প্রোটোটাইপ বোর্ডে ২০টি পিন ঝালাই করুন। প্রথম পাঁচটি খারাপ দেখাবে, এটি স্বাভাবিক।

**More pictures:** [Adafruit guide to soldering](https://learn.adafruit.com/adafruit-guide-excellent-soldering). **Next:** back to your lab. It still does not work? [Find the mistake](troubleshooting.md).
