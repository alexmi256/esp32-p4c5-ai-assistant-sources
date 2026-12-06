# Pinouts - Stereo

Source: https://learn.adafruit.com/adafruit-max98357-i2s-class-d-mono-amp/pinouts-stereo
Fetched: 2026-12-06
Note: text extracted from the live page on 2026-12-06; images, videos and interactive elements are not included. See the source URL for the full page.

---

Pinouts - Stereo | Adafruit MAX98357 I2S Class-D Amps - Stereo and Mono | Adafruit Learning System
[https://learn.adafruit.com/]Adafruit MAX98357 I2S Class-D Amps - Stereo and Mono Pinouts - Stereo
83
Beginner
Product guide
😍 7 💡 1 😲 1
Pinouts - Stereo
The MAX98357A is an I2S amplifier - it does not use analog inputs, it only has digital audio input support! Don't confuse I2S with I2C, I2S is a sound protocol whereas I2C is for small amounts of data.
Text emphasized with a blue info: This guide is for both the mono and stereo version of the MAX98357 amps. Both boards have identical functionality, the only difference is one has mono output and the other has stereo output.
Power Pins
Vin - This is the power for the amplifier and logic of the amplifier. You can provide 2.5V to 5.5V. Note that at 5V you can end up putting up to 2.8W into your speaker, so make sure your power supply can easily handle up to 650mA. We recommend a power supply spec'd for at least 800mA to give yourself some 'room'. If you have a 3.3V logic device, you can still power the amp from 5V, and that's recommended to get the most power output!
GND - common ground for power and logic
I2S Pins
Three pins are used to receive audio data. These can be 3.3-5V logic
BCLK (Bit Clock) - This is the pin that tells the amplifier when to read data on the data pin.
LRC (Left/Right Clock) - this is the pin that tells the amplifier when the data is for the left channel and when its for the right channel
DIN (Data In) - This is the pin that has the actual data coming in, both left and right data are sent on this pin, the LRC pin indicates when left or right is being transmitted
Note that this amplifier does not require an MCLK pin, if you have an MCLK output, you can leave it disconnected!
Speaker Outputs
RIGHT +/- and LEFT +/- - At the top edge of the board are two sets of terminal block speaker outputs. Each terminal block ( LEFT and RIGHT ) are each connected to their own MAX98357A. The LEFT output outputs the left channel and the RIGHT output outputs the right channel.
These amplifiers are designed to drive moving coil loudspeakers only. Speaker impedance must be 4Ω or more. The output signal is a 330KHz PWM square wave with a duty cycle proportional to the audio signal. The inductance of the speaker coil serves as a low-pass filter to average out the high-frequency components. Do not try to use this as a pre-amplifier.
The outputs of each channel are "Bridge-Tied" with no connection to ground. This means that for each channel, the + and - alternate polarity to create a single channel amplifier with twice the available power.
Connect your speakers using the 3.5mm screw-terminal blocks.
5V into 4Ω @ 10% THD - 3W max
5V into 4Ω @ 1% THD - 2.5W max
3.3V into 4Ω @ 10% THD - 1.3W max
3.3V into 4Ω @ 1% THD - 1.0W max
5V into 8Ω @ 10% THD - 1.8W max
5V into 8Ω @ 1% THD - 1.4W max
3.3V into 8Ω @ 10% THD - 0.8W max
3.3V into 8Ω @ 1% THD - 0.6W max
Close for 3V Jumper
On the back of the board is a jumper labeled Close for 3V . This jumper is connected to the SD_MODE pin on the right speaker's MAX98357A . If you are powering the board with 3V, you'll want to solder this jumper closed to continue having that MAX98357A output the right channel audio. Otherwise the voltage drops too low and both left and right channels will output through that MAX98357A.
Gain Pin and Gain Jumpers
The default gain is 9dB, but you can easily change it by tweaking the connection to the GAIN pin or soldering the jumpers on the front of the board. Note you may need to perform a power reset to adjust the gain.
GAIN - gain setting pin. You can have a gain of 3dB, 6dB, 9dB, 12dB or 15dB . 15dB if a 100K resistor is connected between GAIN and GND
12dB if GAIN is connected directly to GND
9dB if GAIN is not connected to anything (this is the default)
6dB if GAIN is connected directly to Vin
3dB if a 100K resistor is connected between GAIN and Vin
Gain jumpers - on the front of the board are three jumper pads labeled 3 , 9 and 15 . If solder 3 and 9 closed, it sets the gain to 3dB. If you solder 15 and 9 closed, it sets the gain to 15dB.
Page last edited August 28, 2026
Pinouts - Mono Assembly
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
