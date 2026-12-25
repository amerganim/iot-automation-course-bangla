# Week 0, Class 1: Electricity and electronic parts

[Back to Week 0](README.md) · Next: [Class 2](class-2.md)

**Today you will learn:**
- what voltage, current and resistance are
- Ohm's law
- how to use a multimeter and a breadboard
- how to light an LED

## 1. Voltage, current and resistance

Think about a water tank on your roof.

- The tank is high, so the water has **pressure**. In electricity, pressure is **voltage**. Unit: volt (V).
- Water flows in the pipe. In electricity, this flow is **current**. Unit: ampere (A).
- A thin pipe stops some water. In electricity, this is **resistance**. Unit: ohm (Ω).

More voltage gives more current. More resistance gives less current.

Electricity needs a closed path. It goes out from plus (+) and comes back to minus (−). We call this path a **circuit**. If the path is broken, nothing works.

> **বাংলা অনুবাদ**
>
> আপনার বাড়ির ছাদের পানির ট্যাংকের কথা ভাবুন।
>
> - ট্যাংকটি উঁচুতে, তাই পানির **চাপ** আছে। বিদ্যুতের ক্ষেত্রে এই চাপ হলো **ভোল্টেজ**। একক: ভোল্ট (V)।
> - পাইপ দিয়ে পানি প্রবাহিত হয়। বিদ্যুতের ক্ষেত্রে এই প্রবাহ হলো **কারেন্ট**। একক: অ্যাম্পিয়ার (A)।
> - চিকন পাইপ পানির প্রবাহ কমিয়ে দেয়। বিদ্যুতের ক্ষেত্রে এটি **রোধ (রেজিস্ট্যান্স)**। একক: ওহম (Ω)।
>
> ভোল্টেজ বাড়লে কারেন্ট বাড়ে। রোধ বাড়লে কারেন্ট কমে।
>
> বিদ্যুৎ চলতে একটি সম্পূর্ণ পথ লাগে। এটি প্লাস (+) থেকে বের হয়ে মাইনাসে (−) ফিরে আসে। এই পথকে **সার্কিট** বলে। পথ কোথাও কাটা থাকলে কিছুই কাজ করবে না।

## 2. Ohm's law

This is the most useful formula in electronics:

**V = I × R** (voltage = current × resistance)

You can also write it like this: **I = V ÷ R** and **R = V ÷ I**

**Example: the LED resistor.** The ESP32 gives 3.3 V. A red LED uses about 2 V. The resistor gets the rest: 3.3 − 2 = 1.3 V. We use a 220 Ω resistor.

I = 1.3 ÷ 220 = 0.0059 A = **5.9 mA**

This is safe for the LED and for the ESP32 pin. Without the resistor, the current is too high. The LED or the pin can burn.

Small numbers: 1 A = 1000 mA. 1 kΩ = 1000 Ω.

> **বাংলা অনুবাদ**
>
> ইলেকট্রনিক্সের সবচেয়ে দরকারি সূত্র: **V = I × R** (ভোল্টেজ = কারেন্ট × রোধ)। একে **I = V ÷ R** এবং **R = V ÷ I** হিসেবেও লেখা যায়।
>
> **উদাহরণ: LED এর রেজিস্টর।** ESP32 দেয় ৩.৩ ভোল্ট। লাল LED নেয় প্রায় ২ ভোল্ট। বাকি ৩.৩ − ২ = ১.৩ ভোল্ট পড়ে রেজিস্টরের উপর। আমরা ২২০ ওহমের রেজিস্টর ব্যবহার করি। তাহলে কারেন্ট = ১.৩ ÷ ২২০ = ০.০০৫৯ অ্যাম্পিয়ার = **৫.৯ মিলিঅ্যাম্পিয়ার**।
>
> এই কারেন্ট LED এবং ESP32 পিন দুটির জন্যই নিরাপদ। রেজিস্টর না দিলে কারেন্ট অনেক বেড়ে যায়। তখন LED বা পিন পুড়ে যেতে পারে।
>
> মনে রাখুন: ১ অ্যাম্পিয়ার = ১০০০ মিলিঅ্যাম্পিয়ার। ১ কিলোওহম = ১০০০ ওহম।

## 3. Power and energy

**Power** tells you how strong a machine is. Unit: watt (W).

**P = V × I**

Example: a 12 V pump takes 2 A. Power = 12 × 2 = 24 W.

**Energy** is power × time. Your electricity bill counts energy. Unit: kilowatt-hour (kWh). In Bangladesh, people call 1 kWh "one unit".

Example: a 75 W fan runs 10 hours. Energy = 75 × 10 = 750 Wh = 0.75 unit.

> **বাংলা অনুবাদ**
>
> **ক্ষমতা (পাওয়ার)** দিয়ে বোঝা যায় একটি যন্ত্র কত শক্তিশালী। একক: ওয়াট (W)। সূত্র: **P = V × I**
>
> উদাহরণ: ১২ ভোল্টের একটি পাম্প ২ অ্যাম্পিয়ার নেয়। ক্ষমতা = ১২ × ২ = ২৪ ওয়াট।
>
> **শক্তি (এনার্জি)** হলো ক্ষমতা × সময়। আপনার বিদ্যুৎ বিলে এই শক্তির হিসাব থাকে। একক: কিলোওয়াট-আওয়ার (kWh)। বাংলাদেশে ১ kWh কে আমরা "এক ইউনিট" বলি।
>
> উদাহরণ: ৭৫ ওয়াটের ফ্যান ১০ ঘণ্টা চললে শক্তি = ৭৫০ ওয়াট-আওয়ার = ০.৭৫ ইউনিট।

## 4. AC and DC

| | DC | AC |
|---|---|---|
| Direction | Always one direction | Changes direction 50 times per second |
| Where | Battery, USB, adapter | Wall socket |
| Voltage in this course | 3.3 V, 5 V, 12 V, 24 V | about 220 to 230 V |
| Danger | Low for these voltages | **Can kill you** |

An adapter changes AC to DC. Your phone charger does this.

**Rule for this course:** you work only with 24 V DC or less. A licensed electrician does all 220 V work. Read [Safety](../start/README.md#safety) now.

> **বাংলা অনুবাদ**
>
> - **DC:** বিদ্যুৎ সবসময় এক দিকে চলে। যেমন: ব্যাটারি, USB, অ্যাডাপ্টার। এই কোর্সে ৩.৩, ৫, ১২ ও ২৪ ভোল্ট DC ব্যবহার করব।
> - **AC:** বিদ্যুতের দিক সেকেন্ডে ৫০ বার চক্রাকারে বদলায়। দেয়ালের সকেটে থাকে ২২০ থেকে ২৩০ ভোল্ট AC। **এটি মানুষের মৃত্যু ঘটাতে পারে।**
>
> অ্যাডাপ্টার AC কে DC বানায়। আপনার ফোনের চার্জার এই কাজটিই করে।
>
> **এই কোর্সের নিয়ম:** আপনি শুধু ২৪ ভোল্ট DC বা তার কম ভোল্টেজে কাজ করবেন। ২২০ ভোল্টের সব কাজ করবেন লাইসেন্সধারী ইলেকট্রিশিয়ান। এখনই [নিরাপত্তা](../start/README.md#safety) পাতাটি পড়ুন।

## 5. Electronic parts you will use

| Part | বাংলা | What it does |
|---|---|---|
| Resistor | রেজিস্টর | Limits current |
| Capacitor | ক্যাপাসিটর | Keeps a little electricity. Makes the voltage calm |
| Diode | ডায়োড | Lets current go in only one direction |
| LED | এলইডি | A diode that gives light. Long leg = plus |
| Button | বাটন / সুইচ | Opens or closes the circuit |
| Relay | রিলে | A switch that a small signal can control |
| MOSFET | মসফেট | A very fast electronic switch for DC |
| Optocoupler | অপটোকাপলার | Sends a signal with light. Keeps two circuits apart |
| Fuse | ফিউজ | Breaks when the current is too high. Protects from fire |
| Microcontroller | মাইক্রোকন্ট্রোলার | A small computer on one chip. ESP32 is one |

> **বাংলা অনুবাদ**
>
> - **রেজিস্টর** কারেন্ট কমায়। **ক্যাপাসিটর** অল্প বিদ্যুৎ জমা রাখে ও ভোল্টেজ স্থির রাখে।
> - **ডায়োড** শুধু এক দিকে কারেন্ট যেতে দেয়। **LED** হলো আলো দেওয়া ডায়োড। এর লম্বা পা প্লাস।
> - **রিলে** এমন একটি সুইচ, যা ছোট সিগন্যাল দিয়ে চালানো যায়। **মসফেট** DC এর জন্য খুব দ্রুত ইলেকট্রনিক সুইচ।
> - **অপটোকাপলার** আলো দিয়ে সিগন্যাল পাঠায়, তাই দুটি সার্কিট আলাদা থাকে।
> - **ফিউজ** বেশি কারেন্ট হলে কেটে যায় এবং আগুন থেকে বাঁচায়।
> - **মাইক্রোকন্ট্রোলার** একটি চিপের ভিতরে ছোট কম্পিউটার। ESP32 একটি মাইক্রোকন্ট্রোলার।

## 6. The multimeter

A multimeter is your best friend. It shows you what happens inside the wires.

| You want to measure | Setting | How |
|---|---|---|
| DC voltage | V⎓ (20 V) | Touch both sides. The circuit is ON |
| Is the wire broken? | Continuity (sound) | Power OFF. If it beeps, the wire is good |
| Resistance | Ω | Power OFF. Take the resistor out |
| DC current | A or mA | Cut the path. The meter goes in the middle |

**Warning:** For current, the red wire goes to the "A" or "mA" hole. After the test, move it back to the "V" hole. If you forget and measure voltage, you make a short circuit.

**Which resistor is which?** The coloured rings show the value, but measuring is easier. Set the meter to Ω and touch both legs. 220 Ω shows a number near 220 (or 0.22 k). 10 kΩ shows a number near 10 k.

**Practice:** measure a battery, a phone charger cable (5 V) and three resistors.

> **বাংলা অনুবাদ**
>
> মাল্টিমিটার আপনার সবচেয়ে ভালো বন্ধু। তারের ভিতরে কী হচ্ছে তা এটি দেখায়।
>
> - **DC ভোল্টেজ:** সার্কিট চালু রেখে দুই পাশে ধরুন।
> - **তার কাটা কি না (কন্টিনিউটি):** পাওয়ার বন্ধ করুন। শব্দ হলে তার ভালো।
> - **রোধ:** পাওয়ার বন্ধ করুন এবং রেজিস্টরটি সার্কিট থেকে খুলে মাপুন।
> - **কারেন্ট:** সার্কিটের পথ খুলে মাঝখানে মিটার বসান।
>
> **সতর্কতা:** কারেন্ট মাপার সময় লাল তার "A" বা "mA" ছিদ্রে থাকে। মাপা শেষে অবশ্যই "V" ছিদ্রে ফিরিয়ে আনুন। ভুলে গিয়ে ভোল্টেজ মাপলে শর্ট সার্কিট হবে।
>
> **কোনটি কোন রেজিস্টর?** রঙিন দাগ থেকে মান জানা যায়, তবে মাপা আরও সহজ। মিটার Ω তে দিয়ে দুই পায়ে ধরুন। ২২০ ওহম দেখাবে ২২০ এর কাছাকাছি (বা 0.22 k), আর ১০ কিলোওহম দেখাবে 10 k এর কাছাকাছি।

## 7. The breadboard

A breadboard joins parts without soldering.

- The long lines on the two sides are for power: red (+) and blue (−).
- In the middle, 5 holes in one short row are connected.
- The deep line in the center separates the left and right sides.
- On many long boards the red and blue lines are **cut in the middle**. Test this with the beep of your multimeter. Cut? Join the two halves with two short wires.

Most beginner problems are bad connections. Push every wire in well.

**Where does the ESP32 go?** The ESP32 board is wide. On one breadboard it can cover all holes on one side.

![Where does the ESP32 go?](images/breadboard.svg)

- **Best:** two breadboards. Take one red-blue strip off (cut the tape under it with a knife) and push the two breadboards together. The ESP32 sits over the gap like a bridge.
- **Only one breadboard?** Leave the ESP32 beside it on paper, upside down, with the pins up. Use wires with one female end. Upside down, left and right change places. So read the name of every pin two times.

> **বাংলা অনুবাদ**
>
> ব্রেডবোর্ডে সোল্ডারিং ছাড়াই যন্ত্রাংশ জোড়া দেওয়া যায়।
>
> - দুই পাশের লম্বা লাইন পাওয়ারের জন্য: লাল (+) এবং নীল (−)।
> - মাঝখানে ছোট এক সারির ৫টি ছিদ্র ভিতরে ভিতরে সংযুক্ত।
> - মাঝের গভীর দাগটি বাম ও ডান পাশকে আলাদা রাখে।
> - অনেক লম্বা ব্রেডবোর্ডে লাল ও নীল লাইন **মাঝখানে কাটা** থাকে। মাল্টিমিটারের শব্দ দিয়ে দেখে নিন। কাটা থাকলে দুটি ছোট তার দিয়ে দুই অংশ জুড়ে দিন।
>
> নতুনদের বেশিরভাগ সমস্যা হয় ঢিলা সংযোগের কারণে। প্রতিটি তার ভালো করে চেপে ঢোকান।
>
> **ESP32 কোথায় বসবে?** বোর্ডটি চওড়া। একটি ব্রেডবোর্ডে বসালে এক পাশের সব ছিদ্র ঢেকে যেতে পারে।
> - **সবচেয়ে ভালো:** দুটি ব্রেডবোর্ড। একটি লাল-নীল ফালি খুলে ফেলুন (নিচের টেপ ছুরি দিয়ে কাটুন) এবং দুটি ব্রেডবোর্ড পাশাপাশি লাগান। ESP32 মাঝখানে সেতুর মতো বসবে।
> - **একটিই ব্রেডবোর্ড?** ESP32 পাশে কাগজের উপর উল্টো করে রাখুন, পিন উপরের দিকে। এক মাথা ফিমেল (female) এমন তার ব্যবহার করুন। উল্টো রাখলে বাম ও ডান পাশ বদলে যায়, তাই প্রতিটি পিনের নাম দুইবার পড়ুন।

## Lab 0.1: Blink an LED

![Wiring for the LED](images/led.svg)

1. Install Arduino IDE and the ESP32 core. See [Software tools](../start/README.md#software).
2. Take out the USB cable. Make the wiring in the picture.
3. Connect the cable to the USB port with the name **COM** or **UART**.
4. Open [w00_lab1_blink.ino](code/w00_lab1_blink/w00_lab1_blink.ino).
5. Choose **Tools > Board > esp32 > ESP32S3 Dev Module**. Then choose **Tools > Port**.
6. Press the arrow button (Upload).

**You should see:** the LED is on for half a second and off for half a second.

7. **Measure your board.** Put one wire in the row of `GND` and one in the row of `3V3`. Hold the meter at the free ends: about 3.3 V. The two free ends must never touch each other. Now move the second wire to the pin `5V`. Some boards show almost 5 V, many cheap boards show much less. Both are normal. Write your number on paper. You need it for the relay in Week 3.

| Problem | What to check |
|---|---|
| No port in the list | Use a **data** cable, not a charging cable. Install the USB driver |
| "Failed to connect" | Hold the BOOT button. Press RST one time. Release BOOT. Upload again |
| Upload is OK but no light | Turn the LED around. The long leg goes to the resistor side |

More problems and answers: [find the mistake step by step](../reference/troubleshooting.md).

> **বাংলা অনুবাদ**
>
> ১. Arduino IDE ও ESP32 core ইনস্টল করুন।  
> ২. USB ক্যাবল খুলে ছবির মতো সংযোগ দিন।  
> ৩. ক্যাবলটি **COM** বা **UART** লেখা পোর্টে লাগান।  
> ৪. কোড ফাইলটি খুলুন।  
> ৫. **Tools > Board** থেকে **ESP32S3 Dev Module** এবং **Tools > Port** থেকে পোর্ট বাছাই করুন।  
> ৬. তীর চিহ্নের (Upload) বাটন চাপুন।
>
> **ফলাফল:** LED আধা সেকেন্ড জ্বলবে, আধা সেকেন্ড নিভবে।
>
> ৭. **নিজের বোর্ডটি মাপুন।** একটি তার `GND` এর সারিতে, আরেকটি `3V3` এর সারিতে লাগান। তার দুটির খালি মাথায় মিটার ধরুন: প্রায় ৩.৩ ভোল্ট। খালি মাথা দুটি যেন কখনো একসাথে না লাগে। এবার দ্বিতীয় তারটি `5V` পিনে নিন। কিছু বোর্ডে প্রায় ৫ ভোল্ট দেখাবে, অনেক সস্তা বোর্ডে অনেক কম। দুটিই স্বাভাবিক। সংখ্যাটি কাগজে লিখে রাখুন, Week 3 এ রিলের জন্য লাগবে।
>
> **সমস্যা হলে:** পোর্ট না দেখালে ডেটা ক্যাবল ব্যবহার করুন ও ড্রাইভার ইনস্টল করুন। "Failed to connect" দেখালে BOOT বাটন চেপে ধরে RST একবার চাপুন, তারপর BOOT ছেড়ে আবার আপলোড করুন। আপলোড হলেও আলো না জ্বললে LED উল্টে দিন।

## Quiz

1. What happens to the current when resistance goes up?
2. Why does an LED need a resistor?
3. A device uses 24 V and 0.5 A. What is its power?
4. Can you measure resistance when the circuit is ON?
5. Who can work on 220 V in this course?

<details>
<summary>Answers (উত্তর)</summary>

1. The current goes down. (কারেন্ট কমে যায়।)
2. The resistor limits the current. Without it, the LED or the pin can burn. (রেজিস্টর কারেন্ট সীমিত রাখে, না হলে LED বা পিন পুড়তে পারে।)
3. 24 × 0.5 = 12 W. (১২ ওয়াট।)
4. No. Turn off the power first. (না। আগে পাওয়ার বন্ধ করতে হবে।)
5. Only a licensed electrician. (শুধু লাইসেন্সধারী ইলেকট্রিশিয়ান।)
</details>

**Next:** [Class 2: Programming basics](class-2.md)
