# I2S Audio FAQ

Source: https://learn.adafruit.com/adafruit-max98357-i2s-class-d-mono-amp/i2s-audio-faq
Fetched: 2026-12-06
Note: text extracted from the live page on 2026-12-06; images, videos and interactive elements are not included. See the source URL for the full page.

---

I2S Audio FAQ | Adafruit MAX98357 I2S Class-D Amps - Stereo and Mono | Adafruit Learning System
[https://learn.adafruit.com/]Adafruit MAX98357 I2S Class-D Amps - Stereo and Mono I2S Audio FAQ
83
Beginner
Product guide
😍 7 💡 1 😲 1
I2S Audio FAQ
Hey in Raspbian Pixel desktop, the speaker icon is X'd out!
Try rebooting once after playing some audio. Also make sure you have our latest alsa configuration (check the detailed install page on the Raspberry Pi Setup page for the /etc/asound.conf !
If its still not working, you can still change the volume, just use alsamixer from a Terminal command prompt.
Even with dmixer enabled, I get a staticy-pop when the Pi first boots or when it first starts playing audio
Yep, this is a known Raspbian Linux thing. Yay Linux! We don't have a fix for it. If it makes you feel better, my fancy Windows development computer does the same thing with my desktop speakers.
You can reduce popping a lot with the '/dev/zero play' option in the i2s setup script. (We added it in October 2018) but you still might get that one initial pop
The audio on my DAC sounds really bad/distorted
Make sure you've lowered the volume. The default is 100% which is waaaay too high! Use alsamixer to reduce the volume to 50% or so
Does this work with my favorite software?
It will work with anything that has alsa audio support. There's thousands of linux programs so we can't guarantee all of them will work but here's what we found does for sure!
PyGame - see our page on playing audio with PyGame for example code. Volume can be controlled within pygame
mpg123 - command line mp3 audio playback. use alsamixer to control the volume
aplay - for playing wav files on the command line
Sonic Pi - tested in the Pixel Desktop. Use the Sonic Pi settings panel to change the volume - it does not seem to care about what global audio volume you set!
Scratch 2 - tested in the Pixel Desktop. Works fine but may have a delay and make a popping sound the first time you play audio. You can set volume with alsamixer and also via the app by using the set volume to nn% block
Scratch 1 - doesn't work, something not set up with Scratch 1 to use alsa?
RetroPie/Emulation Station - audio works within games (we tested NES and MAME libretro) but does not work in the 'main screen' (selecting which game to play interface)
Page last edited March 08, 2024
CircuitPython Wiring & Test Downloads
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
