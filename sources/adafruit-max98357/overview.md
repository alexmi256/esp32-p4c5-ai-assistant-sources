# Overview

Source: https://learn.adafruit.com/adafruit-max98357-i2s-class-d-mono-amp/overview
Fetched: 2026-12-06
Note: text extracted from the live page on 2026-12-06; images, videos and interactive elements are not included. See the source URL for the full page.

---

Overview | Adafruit MAX98357 I2S Class-D Amps - Stereo and Mono | Adafruit Learning System
[https://learn.adafruit.com/]Adafruit MAX98357 I2S Class-D Amps - Stereo and Mono Overview
83
Beginner
Product guide
😍 7 💡 1 😲 1
Overview
Text emphasized with a blue info: This guide is for both the mono and stereo version of the MAX98357 amps. Both boards have identical functionality, the only difference is one has mono output and the other has stereo output.
If your microcontroller or microcomputer has digital audio capability, this amp is for you! It takes standard I2S digital audio input and, not only decodes it into analog, but also amplifies it directly into a speaker. Perfect for adding compact amplified sound, it takes 2 breakouts (I2S DAC + Amp) and combines them into one.
I2S (not to be confused with I2C) is a digital sound protocol that is used on circuit boards to pass audio data around. Many high end chips and processors manage all of the audio in digital I2S format. Then, to input or output data, three or four pins are used (data in, data out, bit clock and left-right channel select). Usually, for audio devices, there's a DAC chip that will take I2S in and convert it to analog that can drive a headphone.
This small amplifier is surprisingly powerful - able to deliver 3.2 Watts of power into a 4 ohm impedance speaker (5V power @ 10% THD). Inside the miniature chip is a class D controller, able to run from 2.7V-5.5VDC. Since the amp is a class D, it's incredibly efficient - making it perfect for portable and battery-powered projects. It has built in thermal and over-current protection but we could barely tell it got hot.
The audio input is I2S standard, you can use 3.3V or 5V logic data. The outputs are "Bridge Tied" - that means they connect directly to the outputs, no connection to ground. The output is a ~300KHz square wave PWM that is then 'averaged out' by the speaker coil - the high frequencies are not heard. All the above means that you can't connect the output into another amplifier, it should drive the speakers directly.
There's a Gain pin that can be manipulated to change the gain. By default, the amp will give you 9dB of gain. By connecting a pullup or pull down resistor, or wiring directly, the Gain pin can be set up to give 3dB, 6dB, 9dB, 12dB or 15dB.
the ShutDown/Mode pin can be used to put the chip in shutdown or set up which I2S audio channel is piped to the speaker. By default, the amp will output (L+R)/2 stereo mix into mono out. By adding a resistor, you can change it to be just left or just right output
Works great with Raspberry Pi, Arduino Zero, and any other microcontroller or microcomputer with I2S audio outputs
Specs:
Output Power: 3.2W at 4Ω, 10% THD, 1.8W at 8Ω, 10% THD, with 5V supply
PSRR: 77 dB typ @ 1KHz
I2S sample rates from 8kHz to 96kHz
No MCLK required
Click + Pop reduction
Five pin-selectable gains: 3dB, 6dB, 9dB, 12dB, 15dB
Excellent click-and-pop suppression
Thermal shutdown protection
Comes as an assembled and tested breakout board, with a small piece of optional header and 3.5mm terminal block. Some soldering is required to attach the header and terminal block if those are desired.
Page last edited August 28, 2026
Pinouts - Mono
Related Guides
Your browser does not support the video tag. This links to the guide Robotic AI Bear using ChatGPT.
Robotic AI Bear using ChatGPT By M. LeBlanc-Williams
intermediate
71
Soundboard Speaker for Bikes & Scooters By Ruiz Brothers
intermediate
24
Your browser does not support the video tag. This links to the guide RGB Matrix Dreidel Game.
RGB Matrix Dreidel Game By Liz Clark
beginner
9
See N Say Brain Transplant By John Park
intermediate
14
Your browser does not support the video tag. This links to the guide Bluetooth Restroom Key Proximity Tracker.
Bluetooth Restroom Key Proximity Tracker By rdagger
intermediate
18
Adafruit Feather RP2040 RFM95 By Kattni Rembor
Product Guide
27
Adafruit Metro RP2350 By Tim C
Product Guide
6
Your browser does not support the video tag. This links to the guide Raspberry Pi Zero NPR One Radio.
Raspberry Pi Zero NPR One Radio By Todd Treece
intermediate
53
Your browser does not support the video tag. This links to the guide ESP-NOW Walkie Talkies.
ESP-NOW Walkie Talkies By Liz Clark
intermediate
26
FLAC and Ogg Playback with CircuitPython By Anne Barela
beginner
3
New
Walkmp3rson: Personal MP3 'Tape' Player By John Park
advanced
127
Ambient Sound Machine By John Park
intermediate
63
Adafruit Metro RP2040 By Kattni Rembor
Product Guide
14
Your browser does not support the video tag. This links to the guide Bluefruit Ouija Board.
Bluefruit Ouija Board By John Park
intermediate
30
Computer Perfection Synthesizer By John Park
intermediate
10
Create Wishlist
×
Title
Description
Close
[https://learn.adafruit.com]Search
Search
Categories
[https://learn.adafruit.com] [https://www.instagram.com/adafruit/] [https://twitter.com/adafruit/] [https://fosstodon.org/@adafruit] [https://www.facebook.com/adafruitindustries] [https://www.youtube.com/adafruit] [https://github.com/adafruit] [https://www.tiktok.com/@adafruit] [https://adafruit.tumblr.com/] [https://www.threads.net/@adafruit] [https://adafru.it/discord] [https://bsky.app/profile/adafruit.com]
