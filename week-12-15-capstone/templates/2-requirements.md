# Template 2: Requirements and parts

[Back to the final project](../README.md)

> **বাংলা:** প্রথমে চাহিদা, তারপর পিন, তারপর যন্ত্রাংশ। প্রতিটি "Must" এমনভাবে লিখুন যেন হ্যাঁ বা না দিয়ে পরীক্ষা করা যায়।

## Requirements

| # | Must (maximum 5) | How do I test it? |
|---|---|---|
| M1 | *The pump stops in 2 seconds when the tank is empty* | *open the float switch while the pump runs* |
| M2 | | |
| M3 | | |

| # | Should | How do I test it? |
|---|---|---|
| S1 | *Alarm on the phone in 60 seconds* | *close the valve, look at the clock* |

**Not now (version 2):** *second zone, solar panel, Bangla voice message*

> **বাংলা:** "Not now" তালিকায় ভালো ধারণাগুলো জমা রাখুন, কিন্তু এই ৪ সপ্তাহে সেগুলোতে হাত দেবেন না।

## Pins

| GPIO | Direction | Part | Safe state at the start |
|---|---|---|---|
| *4* | *input, analog* | *soil sensor* | *-* |
| *41* | *output* | *relay for the pump* | *OFF* |

Do not use GPIO 0, 3, 45, 46 (start of the board), 19 and 20 (USB), and 26 to 37 (memory). No relay on GPIO 40: it is HIGH at every start.

> **বাংলা:** এই পিনগুলো ব্যবহার করবেন না: 0, 3, 45, 46 (বোর্ড চালুর জন্য), 19 ও 20 (USB), 26 থেকে 37 (মেমোরি)। GPIO 40 এ রিলে নয়: চালু হওয়ার সময় এটি নিজে নিজে HIGH হয়।

## Parts

| Part | Pieces | Spare | Shop | Price each | Sum | Arrived? |
|---|---|---|---|---|---|---|
| *ESP32-S3 board* | *1* | *1* | | | | |
| *Power supply 5 V, 2 A* | *1* | | | | | |
| *Fuse and holder* | *1* | *5* | | | | |
| *Box, cable glands, terminals* | *1* | | | | | |
| **Sum** | | | | | | |

> **বাংলা:** সস্তা জিনিস একটি বাড়তি কিনুন। বাক্স, ফিউজ, টার্মিনাল ও তারের দাম লিখতে ভুলবেন না।
