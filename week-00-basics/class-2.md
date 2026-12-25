# Week 0, Class 2: Programming basics

[Back to Week 0](README.md) · Next: [Week 1](../week-01-iot-foundations/README.md)

**Today you will learn:** variables, `if`, `for`, functions, number systems, how to read an error, and how to read a program.

## 1. What is a program?

A program is a list of orders. The board follows the orders from top to bottom, one by one. We write the program in **C++**.

> **বাংলা অনুবাদ**
>
> প্রোগ্রাম হলো নির্দেশের একটি তালিকা। বোর্ড উপর থেকে নিচে একটি একটি করে নির্দেশ পালন করে। আমরা **C++** ভাষায় প্রোগ্রাম লিখি।

## 2. setup and loop

Every Arduino program has two parts. `setup()` runs one time at the start. `loop()` runs again and again until the power is off.

> **বাংলা অনুবাদ**
>
> প্রতিটি Arduino প্রোগ্রামে দুটি অংশ থাকে। `setup()` শুরুতে একবার চলে। `loop()` পাওয়ার বন্ধ না হওয়া পর্যন্ত বারবার চলতে থাকে।

## 3. Variables

A variable is a box with a name. It keeps a value.

| Type | Keeps | Example |
|---|---|---|
| `int` | whole number | `int count = 3;` |
| `float` | number with a point | `float temperature = 36.5;` |
| `bool` | true or false | `bool fanOn = false;` |
| `String` | text | `String place = "Gazipur";` |

Put `;` at the end of every order.

> **বাংলা অনুবাদ**
>
> চলক (variable) হলো নামসহ একটি বাক্স, যেখানে একটি মান রাখা হয়। `int` রাখে পূর্ণ সংখ্যা, `float` রাখে দশমিক সংখ্যা, `bool` রাখে সত্য বা মিথ্যা, আর `String` রাখে লেখা। প্রতিটি নির্দেশের শেষে `;` দিতে হয়।

## 4. if: make a decision

```cpp
if (temperature > 35.0) {
  fanOn = true;      // too hot
} else {
  fanOn = false;     // OK
}
```

`=` puts a value in the box. `==` asks "is it equal?". Beginners often mix them.

> **বাংলা অনুবাদ**
>
> `if` দিয়ে প্রোগ্রাম সিদ্ধান্ত নেয়। এখানে তাপমাত্রা ৩৫ এর বেশি হলে ফ্যান চালু হবে, না হলে বন্ধ থাকবে। `=` বাক্সে মান রাখে, আর `==` জিজ্ঞেস করে "সমান কি না?"। নতুনরা প্রায়ই এ দুটি গুলিয়ে ফেলেন।

## 5. for: repeat the work

```cpp
for (int i = 1; i <= 3; i++) {
  Serial.println(i);
}
```

It starts from 1, continues while `i` is 3 or less, and adds 1 every time. It prints 1, 2, 3.

**An array is a row of boxes with one name.** `float t[3] = {30, 31, 32};` makes 3 boxes. The first box is `t[0]`, the last box is `t[2]`. Counting starts with **0**! With `for` you visit all boxes, one after another.

> **বাংলা অনুবাদ**
>
> `for` একই কাজ বারবার করায়। এটি ১ থেকে শুরু হয়, `i` এর মান ৩ বা তার কম থাকা পর্যন্ত চলে, এবং প্রতিবার ১ যোগ করে। ফলে ১, ২, ৩ দেখা যায়।
>
> **অ্যারে (array) হলো এক নামে এক সারি বাক্স।** `float t[3] = {30, 31, 32};` লিখলে ৩টি বাক্স তৈরি হয়। প্রথম বাক্স `t[0]`, শেষ বাক্স `t[2]`। গোনা শুরু হয় **০** থেকে! `for` দিয়ে একে একে সব বাক্সে যাওয়া যায়।

## 6. Functions

A function is a small job with a name. You write it one time and use it many times. Values go in. One value can come back with `return`.

```cpp
float watts(float volts, float amps) {
  return volts * amps;
}

void setup() {
  Serial.begin(115200);
  Serial.println(watts(12.0, 2.0));   // 24.00
}

void loop() {}
```

The word before the name tells what comes back. `float`: a number with a point. `void`: nothing.

> **বাংলা অনুবাদ**
>
> ফাংশন হলো নাম দেওয়া একটি ছোট কাজ। একবার লিখে বহুবার ব্যবহার করা যায়। এর ভিতরে মান পাঠানো যায়, আর `return` দিয়ে একটি মান ফেরত আসে। উদাহরণে `watts` ভোল্ট ও অ্যাম্পিয়ার নিয়ে ওয়াট ফেরত দেয়: ১২ × ২ = ২৪।
>
> নামের আগের শব্দটি বলে কী ফেরত আসবে। `float` মানে দশমিক সংখ্যা, `void` মানে কিছুই না।

## 7. Decimal, binary and hex

A computer uses only 0 and 1. One 0 or 1 is a **bit**. Eight bits are one **byte** (0 to 255).

The number 26 is `11010` in binary and `1A` in hex. In code, hex starts with `0x`: `0x1A`. Sensor addresses often use hex, for example `0x44`.

> **বাংলা অনুবাদ**
>
> কম্পিউটার শুধু ০ আর ১ বোঝে। একটি ০ বা ১ হলো এক **বিট**। আট বিটে এক **বাইট** (০ থেকে ২৫৫)। ২৬ সংখ্যাটি বাইনারিতে `11010` এবং হেক্সে `1A`। কোডে হেক্স সংখ্যা `0x` দিয়ে শুরু হয়। সেন্সরের ঠিকানা প্রায়ই হেক্সে লেখা থাকে, যেমন `0x44`।

## 8. How to read an error

1. Read the **first** error. The others often come from it.
2. Look at the line number. The mistake is there or one line above.
3. Common mistakes: no `;`, no `}`, wrong capital letter (`digitalwrite` is wrong, `digitalWrite` is right).

> **বাংলা অনুবাদ**
>
> ১. **প্রথম** ভুলটি আগে পড়ুন। বাকিগুলো অনেক সময় এর কারণেই আসে।  
> ২. লাইন নম্বর দেখুন। ভুলটি সেখানে বা ঠিক আগের লাইনে থাকে।  
> ৩. সাধারণ ভুল: `;` নেই, `}` নেই, অথবা বড় হাতের অক্ষর ভুল (`digitalWrite` সঠিক)।

## 9. How to read a program

Read in this order: the notes at the top, the lines with `const`, `setup()`, then `loop()`. First find out **what** the program does, then **how**.

You see a new sign like `&&`, `!`, `++` or `? :`? The page [How to read a program](../reference/read-code.md) explains all of them, and one real program line by line. Read parts 1 and 2 today.

> **বাংলা অনুবাদ**
>
> এই ক্রমে পড়ুন: উপরের নোট, `const` লেখা লাইন, `setup()`, তারপর `loop()`। আগে বুঝুন প্রোগ্রাম **কী** করে, তারপর **কীভাবে** করে।
>
> `&&`, `!`, `++` বা `? :` এর মতো নতুন চিহ্ন দেখলে [প্রোগ্রাম পড়ার পাতাটি](../reference/read-code.md) খুলুন। সেখানে সব চিহ্নের অর্থ আছে, আর একটি আসল প্রোগ্রাম লাইন ধরে ধরে বোঝানো আছে। আজ ১ ও ২ নম্বর অংশ পড়ুন।

## Lab 0.2: C++ practice

1. Open [w00_lab2_cpp_practice.ino](code/w00_lab2_cpp_practice/w00_lab2_cpp_practice.ino) and upload it.
2. Open **Tools > Serial Monitor**. Set the speed to **115200**. Press RST on the board.

You should see lines like these:

```text
Too hot. Fan ON.
Checking machine 1
Average temperature: 32.00
Hex:     1A
```

3. Change `temperature` to 30.0 and upload again. What changes?

> **বাংলা অনুবাদ**
>
> কোডটি আপলোড করুন। Serial Monitor খুলে স্পিড **115200** দিন এবং বোর্ডের RST বাটন চাপুন। উপরের মতো লেখা দেখতে পাবেন। এরপর `temperature` এর মান 30.0 করে আবার আপলোড করুন এবং কী বদলাল দেখুন।

## Quiz

1. Which part runs again and again, `setup()` or `loop()`?
2. What is the difference between `=` and `==`?
3. How many bits are in one byte?

<details>
<summary>Answers (উত্তর)</summary>

1. `loop()`. 2. `=` puts a value, `==` compares two values (`=` মান রাখে, `==` তুলনা করে)। 3. Eight (আটটি)।
</details>

**Next:** [Week 1: IoT foundations](../week-01-iot-foundations/README.md)
