# Before you start: safety, software and equipment

[Course home](../README.md)

## Safety

1. Work only with **24 V DC or less**. A licensed electrician does all 220 V work.
2. Turn off the power before you change a wire.
3. Never connect 5 V, 12 V or 24 V to an ESP32 pin. A pin can take only 3.3 V.
4. A battery can start a fire. Always use a fuse. Never join plus and minus.
5. In a factory, never touch a machine alone. Ask the responsible engineer first.

> **বাংলা অনুবাদ**
>
> ১. শুধু **২৪ ভোল্ট DC বা তার কম** ভোল্টেজে কাজ করুন। ২২০ ভোল্টের সব কাজ করবেন লাইসেন্সধারী ইলেকট্রিশিয়ান।  
> ২. তার বদলানোর আগে পাওয়ার বন্ধ করুন।  
> ৩. ESP32 এর পিনে কখনো ৫, ১২ বা ২৪ ভোল্ট দেবেন না। পিন শুধু ৩.৩ ভোল্ট নিতে পারে।  
> ৪. ব্যাটারি থেকে আগুন লাগতে পারে। সবসময় ফিউজ ব্যবহার করুন। প্লাস ও মাইনাস কখনো একসাথে লাগাবেন না।  
> ৫. কারখানায় একা কোনো মেশিনে হাত দেবেন না। আগে দায়িত্বপ্রাপ্ত ইঞ্জিনিয়ারের অনুমতি নিন।

## Software

1. Install **Arduino IDE 2** from [arduino.cc](https://www.arduino.cc/en/software).
2. Open **File > Preferences**. In "Additional boards manager URLs" write:
   `https://espressif.github.io/arduino-esp32/package_esp32_index.json`
3. Open **Tools > Board > Boards Manager**. Search `esp32`. Install **esp32 by Espressif Systems** (3.3.13 or newer).
4. No port in the list? Install the driver for the USB chip on your board (often CH343 or CP210x).

Later you also need Python, Git, Docker Desktop (Week 3) and an MQTT app on your phone. All have a free version for learning.

> **বাংলা অনুবাদ**
>
> ১. Arduino IDE 2 ইনস্টল করুন। ২. **File > Preferences** এ গিয়ে উপরের লিংকটি বসান। ৩. **Boards Manager** এ `esp32` লিখে খুঁজে **esp32 by Espressif Systems** ইনস্টল করুন। ৪. পোর্ট না দেখালে বোর্ডের USB চিপের ড্রাইভার (সাধারণত CH343 বা CP210x) ইনস্টল করুন।
>
> পরে Python, Git, Docker Desktop (Week 3) এবং ফোনে একটি MQTT অ্যাপ লাগবে।

## Equipment

Prices are from shop pages in Bangladesh in December 2026. Check again before you buy.

| Part | When | About (BDT) |
|---|---|---|
| ESP32-S3 board (N16R8, two USB ports) | Week 0 | 950 to 1,490 |
| Breadboard, jumper wires, LEDs, resistors, buttons, USB data cable, multimeter | Week 0 | ask your shop |
| DHT22 temperature and humidity sensor | Week 1 | 250 to 330 |
| RS-485 module for 3.3 V | Week 2 | 450 to 700 |
| Second ESP32-S3 board (only for Labs 2.3 and 2.4) | Week 2 | 950 to 1,490 |
| LoRa SX1278 (Ra-02), two pieces | Week 2 | 730 to 1,290 each |
| Relay module 5 V | Week 3 | 55 to 120 |
| MPU6050 vibration sensor | Week 5 | 200 to 375 |
| Capacitive soil sensor | Week 6 | 270 to 430 |
| Float switch and flow meter YF-S201 | Weeks 6 and 12 | 110 to 150 and 350 to 500 |
| RC522 RFID reader | Week 8 | 180 to 215 |
| NEO-6M GPS | Week 8 | 400 to 590 |
| PZEM-004T energy meter | Week 9 | about 1,750 |

Buy only the parts for the next two weeks. Do not buy everything on the first day.

> **বাংলা অনুবাদ**
>
> দামগুলো ডিসেম্বর ২০২৬ এর অনলাইন দোকানের পাতা থেকে নেওয়া। কেনার আগে আবার দেখে নিন। একদিনে সব কিনবেন না। শুধু সামনের দুই সপ্তাহের জিনিস কিনুন।
