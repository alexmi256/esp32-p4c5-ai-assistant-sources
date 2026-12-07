# Pinouts — ESP32-P4C5 AI Assistant

Reference pinout for this repo: OSPTEK ESP32-P4C5 +
SC2336 camera + 10.1" MIPI-DSI LCD (JD9366TC touch) + reSpeaker Flex
XVF3800 Linear-4 + Adafruit MAX98357 stereo I2S amp + 2× 3 W / 8 Ω
speakers, running xiaozhi-esp32.

## How to read this document

- **Table columns:** `Pin` | `Signal` | `Direction / function` |
  `Voltage` | `Notes`. "Direction" is from the point of view of the
  component the table belongs to, unless the table says otherwise.
- **VERIFIED** = read in a schematic, datasheet, or repo file; the source
  is cited. **UNVERIFIED** = not found in any source consulted — do not
  rely on it, and do not guess a pin number to fill the gap. Anything
  marked UNVERIFIED needs a bench check (multimeter / scope / I2C scan)
  before it is trusted.
- **The corrected 5 V header pins:** on the P4C5, **VIN_5V is J2/J4 pins
  1–2 and GND is pins 3–4** on both headers. An earlier copy of the
  wiring guide said "pins 2–3" — that is wrong, and tying pins 2–3
  together as "the 5 V rail" shorts VIN_5V to GND through the LM66200
  with no fuse. Do not wire from any copy that says pins 2–3.
- **Never guess a pin number.** Every pin in the tables below comes from
  a primary source. Where two sources disagreed, the document says which
  value to trust first.
- **The recommended wiring** (the route the draft Xiaozhi board is built
  for): I2S1 on GPIO27–30, shared I2C on GPIO7/8, backlight on GPIO20,
  touch polled over I2C. An alternative pinout (I2S on
  GPIO29–33, I2C on GPIO27/28, backlight on GPIO23, D2 = reset) was
  reviewed and rejected as drawn — see the notes in the tables below for
  why each of those rows is wrong. Do not mix the two pinouts.

## The bundle plugs together — there is almost no pin-by-pin wiring to invent

The ESP32-P4C5, the SC2336 camera, the 10.1" LCD panel, and the LCD
adapter/converter board came as one bundle, and each of them has exactly
one connection to plug into. There is no alternative wiring for these
links — plug the cable in, do not wire them pin by pin:

| From | To | Cable / connector |
|---|---|---|
| SC2336 camera module, 24P FPC | P4C5 front **J1** (24P, 0.5 mm FPC, top-contact) | Bundled FPC — one socket, one way in |
| LCD panel, 45P FPC | Adapter **J1** (45P, 0.3 mm FPC) | Panel FPC — one socket, one way in |
| Adapter **J2** (15P, labelled "CAMERA") | P4C5 rear **J6** (15P DSI) | 15-pin 1.0 mm FFC cable |

The **one exception** is the adapter's **J3** pads: those are separate
jumper wires to the P4C5 that carry software-controlled backlight (and
the optional touch/reset/tearing signals). J3 gets its own full table
in §3.3 below — it is the only bundle link you wire by hand. Everything
else in this document that is a full pin-by-pin table is a header you
actually wire to (P4C5 J2/J4, Flex 20-pin header and XIAO pads, MAX98357
header) or a reference for a single plug-in cable (P4C5 J6).

## Sources

Primary sources for every table (all vendored as submodules in this repo
unless noted):

- `vendor/osptek-esp32p4c5/docs/ESP32-P4C5-Module_Schematic_V1.5.pdf` —
  P4C5 headers J2/J4, camera J1, DSI J6/J3, USB, J9, P1/P2, S1.
- `vendor/osptek-display-10.1inch/versions/YDP1010BT006-V1/adapter/PCB-10.1-P4-adapter-V1.1.pdf` —
  adapter J1/J2/J3/J4, SY7200 boost, LP3102, level shifters, diodes.
- `vendor/osptek-display-10.1inch/versions/YDP1010BT006-V1/datasheets/YDP101BT006-V1.pdf` —
  panel 45-pin assignments, §2; `JD9366TC_DS_V0.01_20220426.pdf` —
  JD9366TC touch / CABC_PWM_OUT / SWRESET.
- `vendor/osptek-esp32p4c5/docs/ESP32-P4-Camera_Spec.pdf` Ch. 3 and
  `SC2336_Datasheet_V0.7.pdf` — camera module.
- `docs/images/xvf3800-pinout.jpg` and `docs/images/xvf3800-gpio-sk.png`
  (Seeed USB-array wiki pinout photo + J3 schematic snippet) — the
  20-pin header and XIAO pads; the two agree on all 20 header pins,
  and the header carries the same XMOS signals as the Flex header.
  The photos show the USB-array board, not the Flex (see §4).
- [Adafruit MAX98357 learn guide](https://learn.adafruit.com/adafruit-max98357-i2s-class-d-mono-amp)
  (Overview; Pinouts – Stereo; I2S Audio FAQ) — amp header and gain.
- [XMOS XVF3800 Datasheet v3.2.1](https://www.mouser.ca/datasheet/3/1223/1/XVF3800_Device_Datasheet_3_2_1.pdf),
  [Everest ES8311 User Guide Rev 1.11](https://www.everest-semi.com/) §6,
  [ESP32-P4 Series Datasheet](https://www.mouser.ca/pdfDocs/esp32-p4_datasheet_en.pdf)
  Table 5-4, [Silergy SY7200A datasheet Rev 1.0](https://www.silergy.com/) —
  logic levels, I2C addresses, MCLK modes, EN/PWM dimming.

---

## 1. OSPTEK ESP32-P4C5 dev board

![ESP32-P4C5 board, front](docs/images/esp32-p4c5-board-front.png)

*Figure 1 — ESP32-P4C5 board, front. Source:
`vendor/osptek-esp32p4c5/images/board-front_en.png` in the P4C5
submodule. Top edge, left to right: USB-A host, middle Type-C J8
(OTG/data), right Type-C J7 (debug/flashing). J2 is the upper 2×17
header, J4 the lower 2×17 header; odd pins are the left column, even
pins the right column of each header.*

Chip: Espressif ESP32-P4 (dual HP RISC-V + 1 LP RISC-V, up to 400 MHz),
16 MB external serial NOR flash, 32 MB PSRAM in-package. Exact part
number suffix (ESP32-P4NRW32 vs ESP32-P4NRW32X) is UNVERIFIED — the
vendor docs never print it. Wi-Fi/BT comes from an ESP32-C5
co-processor on the same 88-pin stamp-hole core module, linked to the P4
by SDIO *inside* the module; the C5 SDIO pins are not broken out. The
carrier also accepts a P4C6 core module, hence the C6/C5 dual labels on
the schematic — this board is fitted with the C5 variant.

### 1.1 Shared I2C bus (GPIO7/8) — device census

One shared bus carries five devices. Read this before interpreting any
I2C scan:

| Address (7-bit) | Device | Notes |
|---|---|---|
| 0x18 | ES8311 (P4C5 on-board codec) **and** TLV320AIC3104 (XVF3800 on-board DAC) | **Same-address collision, dormant.** Both ACK 0x18. A scan showing 0x18 does **not** by itself prove the ES8311. **Standing rule: no code may address 0x18 on this bus.** If 0x18 traffic is ever needed, move XVF3800 I2C to a genuinely free bus (`I2C_NUM_0`, free pins + pull-ups) first — never to GPIO27/28, which are the I2S1 clocks. |
| 0x2C | reSpeaker XVF3800 (XMOS control) | Probe-only in the draft board. I2C is optional for audio/AEC (XMOS datasheet §2.5). |
| 0x30 | SC2336 camera (SCCB) | Sensor PID 0xCB3A. |
| 0x68 | JD9366TC touch | Trust 0x68 first (all OSPTEK code); the JD9366TC datasheet contradicts itself (0x90h in §3.3, 0x5A in §10.3), so scan 0x48/0x5A/0x68 on first bring-up. Chip-ID read should return 0x9032. |

Caveats: the ES8311 may not ACK a scan until MCLK runs; the AIC3104
will ACK at 0x18 whenever the XVF3800 board is powered. An unpowered
XVF3800 plugged into the bus clamps SDA/SCL toward ~1.06 V via its
R72/R73 pull-ups to dead VDDIO — **power the XVF3800 whenever it is
wired to the I2C bus**, or the whole shared bus reads garbage.

### 1.2 Header J2 (upper, 2×17P, 2.54 mm) — FULL pin-by-pin

Source: P4C5 schematic V1.5, "引出IO" (broken-out IO) block. Odd pins
left column, even pins right column.

| Pin | Signal | Direction / function | Voltage | Notes |
|---|---|---|---|---|
| 1 | VIN_5V | Power (5 V rail tap) | 5 V | Raw ORed USB input, before the buck. **Do not feed 5 V in here** from a bench supply or DIY wiring (bypasses USB TVS, undocumented); the only sanctioned header power entry is Osptek's own PoE adapter (not fitted). Max current on these pins is UNVERIFIED. |
| 2 | VIN_5V | Power (5 V rail tap) | 5 V | As pin 1. |
| 3 | GND | Ground | 0 V | — |
| 4 | GND | Ground | 0 V | — |
| 5 | GPIO52 | Free GPIO | 3.3 V | Free. |
| 6 | GPIO53 | Out — NS4150 amp enable (STD) | 3.3 V | **Used** (on-board mono amp enable). Do not reuse. |
| 7 | GPIO50 | Free GPIO | 3.3 V | Free. (Suggested future dedicated-I2C pin with GPIO49, if ever needed — see §1.1.) |
| 8 | GPIO51 | Free GPIO | 3.3 V | Free. |
| 9 | GPIO48 | Free GPIO | 3.3 V | Free. |
| 10 | GPIO49 | Free GPIO | 3.3 V | Free. (Suggested future dedicated-I2C pin with GPIO50, if ever needed.) |
| 11 | GPIO46 | Free GPIO | 3.3 V | Free. |
| 12 | GPIO47 | Free GPIO | 3.3 V | Free. |
| 13 | GPIO44 | In/out — SD card CMD | 3.3 V | **Used** (TF card P1-3). Do not reuse. |
| 14 | GPIO45 | In — SD card detect (SWITCH) | 3.3 V | **Used** (TF card P1-9). Do not reuse. |
| 15 | GPIO42 | In/out — SD card DATA3 / CD | 3.3 V | **Used** (TF card P1-2). Do not reuse. |
| 16 | GPIO43 | Out — SD card CLK | 3.3 V | **Used** (TF card P1-5). Do not reuse. |
| 17 | GPIO40 | In/out — SD card DATA1 | 3.3 V | **Used** (TF card P1-8). Do not reuse. |
| 18 | GPIO41 | In/out — SD card DATA2 | 3.3 V | **Used** (TF card P1-1). Do not reuse. |
| 19 | GPIO38 | In — UART debug RX (DBG_RX0) | 3.3 V | **Used / strapping.** Strapping pin — do not drive at reset. |
| 20 | GPIO39 | In/out — SD card DATA0 | 3.3 V | **Used** (TF card P1-7). Do not reuse. |
| 21 | GPIO36 | Debug / auto-download | 3.3 V | **Used / strapping.** Strapping pin — do not drive at reset. |
| 22 | GPIO37 | Out — UART debug TX (DBG_TX0) | 3.3 V | **Used / strapping.** Strapping pin — do not drive at reset. |
| 23 | GPIO34 | Strapping pin | 3.3 V | **Strapping — avoid.** No peripheral assigned; do not drive at reset. |
| 24 | GPIO35 | Strapping pin (BOOT / download mode) | 3.3 V | **Strapping — must stay HIGH at reset for normal boot.** Low at reset = download boot. Also involved in the BOOT-button / download-switch network (§1.7). Do not wire anything to it. |
| 25 | GPIO32 | Free GPIO (labelled I3C_SCL) | 3.3 V | Free as a bare GPIO. Reserved for the I2S2 fallback for the MAX98357 (§5) / MCLK test pin — do not spend it casually. Whether the P4 implements I3C here is UNVERIFIED and irrelevant to this project. |
| 26 | GPIO33 | Free GPIO (labelled I3C_SDA) | 3.3 V | Free as a bare GPIO. Reserved for the I2S2 fallback for the MAX98357 (§5) — do not spend it casually. Whether the P4 implements I3C here is UNVERIFIED and irrelevant to this project. (It was previously reserved as an MCLK trial pin; the Flex MCLK is an output from the XVF3800 and must not be driven — §4.5.) |
| 27 | GPIO30 | Out — I2S1 DOUT (playback + AEC reference) | 3.3 V | **Used.** Fans out to Flex header pin 3 (DATA0) **and** MAX98357 DIN. Same TX stream feeds both — this is what gives the XVF3800 its AEC far-end reference. |
| 28 | GPIO31 | Free GPIO | 3.3 V | Free. (An alternative table put I2S TX here — wrong for the draft firmware; the draft uses GPIO30.) |
| 29 | GPIO28 | **In — I2S1 WS / LRCK from the XVF3800 (master)** | 3.3 V | **Used.** From Flex header pin 2 and MAX98357 LRC. 48 kHz. |
| 30 | GPIO29 | In — I2S1 DIN (processed mic stream) | 3.3 V | **Used.** From Flex header pin 19 (DATA1). Left slot = mono mic. |
| 31 | GPIO26 | Out — camera reset (CSI_RST) | 1.8 V | **Used. Open-drain only** — schematic note: "camera reset pin level is 1.8 V, IO should use open-drain output" (via diode D16, 10 kΩ pull-up R20 to 1V8). To camera J1 pin 17. |
| 32 | GPIO27 | **In — I2S1 BCLK from the XVF3800 (master)** | 3.3 V | **Used.** From Flex header pin 20 and MAX98357 BCLK. 3.072 MHz @ 48 kHz, 32-bit stereo. |
| 33 | GPIO24 | USB OTG (USB1P1_N, D−) | USB | **Used** (USB OTG data). Do not reuse. |
| 34 | GPIO25 | USB OTG (USB1P1_P, D+) | USB | **Used** (USB OTG data). Do not reuse. |

### 1.3 Header J4 (lower, 2×17P, 2.54 mm) — FULL pin-by-pin

Source: P4C5 schematic V1.5, "引出IO" block. Odd pins left column,
even pins right column.

| Pin | Signal | Direction / function | Voltage | Notes |
|---|---|---|---|---|
| 1 | VIN_5V | Power (5 V rail tap) | 5 V | As J2-1: raw ORed USB input; do not feed 5 V in (except Osptek PoE adapter, not fitted). Max current UNVERIFIED. |
| 2 | VIN_5V | Power (5 V rail tap) | 5 V | As pin 1. |
| 3 | GND | Ground | 0 V | — |
| 4 | GND | Ground | 0 V | — |
| 5 | +3V3 | Power out (3.3 V rail) | 3.3 V | From the TLV62569 buck. Check for 3.3 V ↔ GND shorts before power-on. |
| 6 | GPIO54 | — | 3.3 V | **Treat as unusable.** Broken out, but tied into the C6/C5 BOOT selection network (via 0R R28 in the download-switch mux, §1.7). Exact function beyond that is UNVERIFIED (see open question: core-board docs). |
| 7 | GPIO0 | GPIO with boot caveats | 3.3 V | Free with caveats: GPIO0 is *not* the primary download-mode strap on the P4 (unlike older ESP32s), but it has boot-related behaviour — do not drive it at reset without checking the P4 boot-mode docs. |
| 8 | +3V3 | Power out (3.3 V rail) | 3.3 V | As pin 5. |
| 9 | C6_IO15 / C5_IO28 | ESP32-C5 co-processor IO28 | 3.3 V* | **Not a P4 GPIO.** C5 co-processor pin, broken out. Do not use as P4 GPIO. Exact C5 function UNVERIFIED in this document. (*3.3 V domain assumed — UNVERIFIED, do not drive.) |
| 10 | C6_IO14 / C5_IO27 | ESP32-C5 co-processor IO27 | 3.3 V* | **Not a P4 GPIO.** As pin 9. (0R R54 selects this net.) |
| 11 | C6_IO13 / C5_IO26 | ESP32-C5 co-processor IO26 | 3.3 V* | **Not a P4 GPIO.** As pin 9. |
| 12 | C6_IO9 / C5_IO25 | ESP32-C5 co-processor IO25 | 3.3 V* | **Not a P4 GPIO.** As pin 9. (0R R56 selects this net.) |
| 13 | C6_IO8 / C5_IO24 | ESP32-C5 co-processor IO24 | 3.3 V* | **Not a P4 GPIO.** As pin 9. |
| 14 | C6_IO7 / C5_IO23 | ESP32-C5 co-processor IO23 | 3.3 V* | **Not a P4 GPIO.** As pin 9. |
| 15 | C6_IO6 / C5_IO6 | ESP32-C5 co-processor IO6 | 3.3 V* | **Not a P4 GPIO.** As pin 9. |
| 16 | C6_IO5 / C5_IO5 | ESP32-C5 co-processor IO5 | 3.3 V* | **Not a P4 GPIO.** As pin 9. |
| 17 | C6_IO4 / C5_IO4 | ESP32-C5 co-processor IO4 | 3.3 V* | **Not a P4 GPIO.** As pin 9. |
| 18 | GPIO1 | Free GPIO | 3.3 V | Free. |
| 19 | GPIO2 | Free GPIO (LP GPIO; pad-JTAG MTCK at reset) | 3.3 V | Free. LP GPIO — the only kind that can wake the chip from deep sleep. Caveat: conflicts with pin-JTAG debugging (MTCK at reset). (An alternative proposal put it forward for touch INT — wrong as viable, see §3.3.) |
| 20 | GPIO3 | Free GPIO | 3.3 V | Free. |
| 21 | GPIO4 | In — LCD tearing effect (TE) | 1.8 V | **Used** (optional). Via adapter J3-4. Panel-side 1.8 V logic. Optional wire. |
| 22 | GPIO5 | Out — LCD reset (LCD_RST) | 3.3 V pin / 1.8 V net | **Used** (optional). Via adapter J3-3. **Pull-low-only (open-drain)** — diode-coupled (D2, 1N4148) on the adapter, pulled up to 1.8 V by R5 10 kΩ. Drive open-drain: pull low to reset, high-Z otherwise. Never drive high (reverse-bias, harmless but useless). Low level is marginal by design (~0.4–0.5 V vs panel VIL max 0.54 V); the adapter K1 button is the reliable reset path. |
| 23 | GPIO6 | Out — touch reset (TP_RST) | 3.3 V pin / 1.8 V net | **Used** (optional). Via adapter J3-5. **Pull-low-only (open-drain)** — diode-coupled (D3, 1N4148), pulled up to 1.8 V by R6 10 kΩ. Same drive rules as GPIO5. Needed for warm-reboot touch recovery: DSI SWRESET (0x01) is display-only and does not reset touch. |
| 24 | GPIO7 | In/out — I2C SDA (shared bus) | 3.3 V | **Used.** Shared bus: ES8311 + SC2336 SCCB (via 1.8 V shifter) + JD9366TC touch + XVF3800 (0x2C). See §1.1. |
| 25 | GPIO8 | In/out — I2C SCL (shared bus) | 3.3 V | **Used.** Shared bus, as GPIO7. **Note: GPIO8 is J4 pin 25, not pin 26** (J4 pin 26 is GPIO9, I2S0 DIN to the ES8311). |
| 26 | GPIO9 | In — I2S0 DIN (ES8311 → P4) | 3.3 V | **Used** (on-board ES8311, I2S0). Not part of the XVF3800/MAX98357 route; available as a bring-up fallback. |
| 27 | GPIO10 | Out — I2S0 LRCK (ES8311) | 3.3 V | **Used** (on-board ES8311, I2S0). |
| 28 | GPIO11 | Out — I2S0 DOUT (ES8311) | 3.3 V | **Used** (on-board ES8311, I2S0). |
| 29 | GPIO12 | Out — I2S0 BCLK (ES8311) | 3.3 V | **Used** (on-board ES8311, I2S0). |
| 30 | GPIO13 | Out — I2S0 MCLK (ES8311) | 3.3 V | **Used** (on-board ES8311, I2S0). |
| 31 | GPIO20 | Out — LCD backlight (LCD_BL) | 3.3 V | **Used. Designated backlight pin.** Via adapter J3-1. Backlight defaults ON (10 kΩ pull-up on adapter); drive low to turn off. 25 kHz LEDC PWM dims via the SY7200 EN/PWM input (see §3.3). |
| 32 | GPIO21 | In — touch interrupt (TP_INT) | 1.8 V | **Used (optional). Poll only — do NOT use as an interrupt.** Via adapter J3-2. Panel TP_INT is 1.8 V logic (~1.6–1.8 V idle, ~0 V asserted) into a P4 VIH of 2.475 V, so the idle-high state is out of spec. OSPTEK examples poll. May be left unconnected. |
| 33 | GPIO22 | Free GPIO | 3.3 V | Free. (An alternative proposal listed it as "XVF3800 reset" — the Flex reset is the D2 pad, §4.2, not GPIO22. It is also easily confused with J4 pin 22 = GPIO5, LCD_RST.) |
| 34 | GPIO23 | Free GPIO | 3.3 V | Free. Backlight *alternative* only — see §3.3: wiring LCD_BL here while the draft firmware drives GPIO20 leaves backlight control silently dead (stuck ON). Prefer GPIO20. |

### 1.4 GPIO status summary (single view)

Free P4 GPIOs per the schematic: **1, 2, 3, 22, 23, 27, 28, 29, 30, 31,
32, 33, 34, 35, 46, 47, 48, 49, 50, 51, 52** — all on J2/J4 — plus
GPIO0 with boot caveats. **GPIO54** is broken out (J4-6) but tied into
the C5/C6 BOOT network — treat as unusable. **GPIO14–19 never appear
in the schematic** — not on any header, presumably consumed inside the
core module (likely P4↔C5 SDIO — **UNVERIFIED**); treat as
internal-only, not available.

Already-used GPIOs: 4 (LCD_TE), 5 (LCD_RST), 6 (TP_RST), 7/8 (I2C),
9–13 (I2S0 → ES8311), 20 (LCD_BL), 21 (TP_INT), 24/25 (USB OTG),
26 (CSI_RST), 36 (debug), 37/38 (UART), 39–45 (SD card), 53 (NS4150
amp enable).

**Strapping pins — avoid driving at reset: GPIO34, 35, 36, 37, 38.
GPIO35 must stay high at reset for normal boot** (low at reset =
download boot). ESP32-P4 differs from older ESP32s: GPIO0 is *not*
the primary download-mode strap.

Reserved for future use in this design (free, but do not spend
casually): GPIO31/32/33 for the separate-I2S2 MAX98357 fallback
(§5); GPIO33 as the MCLK trial pin (§4.4); GPIO49/50 as the preferred
future dedicated-I2C pair (never GPIO27/28 — those are the I2S1
clocks). If the optional PoE-Ethernet adapter were ever fitted, it
uses RMII on GPIO33, 34, 35, 36, 47, 49, 50, 51, 52, 53 — a latent
conflict, not a current one.

On-board audio (exists — bring-up fallback, not the recommended route):
**ES8311** codec (U11, mono), I2S0 MCLK GPIO13 / BCLK GPIO12 / LRCK
GPIO10 / DOUT GPIO11 / DIN GPIO9, I2C GPIO7/8, address **0x18** (CE pin
20 → R37 10 kΩ → GND). Analog MEMS mic (LMA3729T421-OA1) into ES8311
MIC1P/N. **NS4150B** mono Class-D amp (U13, 3 W), enable GPIO53, output
to speaker header J9 (§1.6). No headphone jack, no second mic on the
carrier.

### 1.5 Camera connector J1 (front, 24P FPC) — single connection, no table

The bundled SC2336 camera FPC plugs into front J1 and nowhere else.
See §2 for the camera note. P4-side facts that matter here: SCCB is the
shared I2C bus GPIO7/8, level-shifted to 1.8 V by the TXS0102 (U5);
CSI_RST is GPIO26 (J2-31), open-drain, 1.8 V; MCLK is a dedicated
24 MHz crystal (X1) on the P4C5, not a GPIO. There is also a rear 15P
MIPI-CSI connector, **J5** (Raspberry-Pi-compatible, same CSI lanes +
I2C + CSI_RST + 3V3) — unused in this build; do not plug the bundled
camera into J5.

### 1.6 Display connectors J6 (rear, 15P DSI) and J3 (front, 30P DSI)

**J6 — one 15P FFC to adapter J2, 1:1.** The table below is a reference
for the single cable, not a wiring choice — plug the FFC in, do not
wire it pin by pin. Only 2 of the panel's 4 DSI lanes reach the host
(D0/D1 + CLK @ 1500 Mbps).

| Pin | Signal | Direction / function | Voltage | Notes |
|---|---|---|---|---|
| 1 | GND | Ground | 0 V | — |
| 2 | DSI_D1_N | In — DSI data lane 1 − | Differential (~200 mV) | From adapter J2-2. |
| 3 | DSI_D1_P | In — DSI data lane 1 + | Differential (~200 mV) | From adapter J2-3. |
| 4 | GND | Ground | 0 V | — |
| 5 | DSI_CLK_N | In — DSI clock − | Differential (~200 mV) | From adapter J2-5. |
| 6 | DSI_CLK_P | In — DSI clock + | Differential (~200 mV) | From adapter J2-6. |
| 7 | GND | Ground | 0 V | — |
| 8 | DSI_D0_N | In — DSI data lane 0 − | Differential (~200 mV) | From adapter J2-8. |
| 9 | DSI_D0_P | In — DSI data lane 0 + | Differential (~200 mV) | From adapter J2-9. |
| 10 | GND | Ground | 0 V | — |
| 11 | I2C_SCL (GPIO8) | In/out — touch I2C clock | 3.3 V (P4 side) | To adapter J2-11; level-shifted to 1.8 V on the adapter. Touch addr 0x68. |
| 12 | I2C_SDA (GPIO7) | In/out — touch I2C data | 3.3 V (P4 side) | To adapter J2-12; level-shifted to 1.8 V on the adapter. |
| 13 | GND | Ground | 0 V | — |
| 14 | +3V3 | Power out to adapter | 3.3 V | Powers the whole adapter board (boost, charge pump, 1.8 V LDO). |
| 15 | +3V3 | Power out to adapter | 3.3 V | As pin 14. |

**J3 (front, 30P 0.5 mm FPC, "MIPI DSI")** is the P4C5's own direct
panel connector (YDP400BT001-V4) — **unused in this build** (the panel
connects via the adapter and J6 instead). Its pins 1–3 carry VLED from
the on-board U2 SY7200 boost (GPIO20 EN), which therefore runs
open-circuit into its over-voltage protection with the adapter fitted —
a specified protection mode at ~2 mW, accepted (see §3.3). No pin table
is given for J3: it is not wired in this build; consult the P4C5
schematic V1.5 "MIPI DSI" block if it is ever needed.

### 1.7 USB ports, speaker header, power header, switches and buttons

USB ports, top edge, left to right:

| Connector | Signal / function | Voltage | Notes |
|---|---|---|---|
| USB-A (leftmost) | Host — P4 high-speed USB 2.0 OTG (GPIO24/25) via TS3USB221 mux; VBUS switched by MT9700, ~1.3 A limit | 5 V out | **Host output only. Never back-power through it.** For peripherals, not for powering the board. |
| Type-C, middle (**J8**) | Data / OTG port — P4 high-speed USB 2.0 (480 Mbps); also a 5 V power input (VIN2_5V) | 5 V in | Sanctioned 5 V input (diode-ORed by LM66200 into VIN_5V). |
| Type-C, rightmost (**J7**) | Debug / flashing port — CH343P USB-UART only; also a 5 V power input (VIN1_5V) | 5 V in | Sanctioned 5 V input. No high-speed USB data. Flashing/logging port. |

No dedicated JTAG connector; flashing/debug is via the CH343P USB-UART
on J7. No barrel jack, no battery input — 5 V in only, via the two
Type-C ports.

| Item | Pins / function | Voltage | Notes |
|---|---|---|---|
| **J9** speaker header (MX1.25-2P) | Pin 1 SPEAKER_P (NS4150 VO+), pin 2 SPEAKER_N (NS4150 VO−) | BTL audio, 5 V supply | On-board mono amp output for the bundled 2415 cavity speaker (8 Ω / 1 W). BTL — never ground a lead. Unused in the recommended (stereo MAX98357) route; leave empty. |
| **P1** TF (micro-SD) card slot | Pin 1 DATA2 = GPIO41, pin 2 CD/DATA3 = GPIO42, pin 3 CMD = GPIO44, pin 4 VDD, pin 5 CLK = GPIO43, pin 6 VSS (GND), pin 7 DATA0 = GPIO39, pin 8 DATA1 = GPIO40, pin 9 SWITCH (card detect) = GPIO45, shell GND | 3.3 V | On-board SD slot. Unused by the Xiaozhi board; listed so its GPIOs (39–45) are not mistaken for free pins. |
| **P2** power header (1×4P) | Pins 1–2 +3V3, pins 3–4 GND | 3.3 V | Power-only, no signals. |
| **S1** slide switch (MINI MSK12C02) | Flash-target select | — | **Up = flash the ESP32-P4; down = flash the ESP32-C5.** Set UP (P4) for normal P4 flashing. (Schematic block "P4/C6下载切换".) |
| **RESET button** | RST_P4 net (R10 10 kΩ pull-up, C23 1 µF) | 3.3 V | Board reset. |
| **BOOT button** | BOOT net, via the download-switch mux (U10) with GPIO35 | 3.3 V | Download-mode button. Exact button-to-net routing is in the schematic "P4/C6下载切换" block; do not assume it is GPIO0. |

---

## 2. SC2336 camera — single connection, no pinout table

![SC2336 camera module](docs/images/sc2336-camera-module-pinout-chapter-3.png)

*Figure 2 — SC2336 camera module (bundled with the P4C5 kit). Source:
`vendor/osptek-esp32p4c5/docs/ESP32-P4-Camera_Spec.pdf` Ch. 3 and
`vendor/osptek-esp32p4c5/docs/SC2336_Datasheet_V0.7.pdf` in the P4C5
submodule.*

**One FPC, one socket, no alternative wiring.** The camera module came
with the ESP32-P4C5 kit and its 24-pin 0.5 mm FPC plugs into exactly one
place: P4C5 front **J1** (§1.5). There is nothing to wire, re-pin, or
choose — seat the FPC, close the latch, done. No pin-by-pin table is
given for J1, by design: the FPC is not interchangeable between vendors
(24-pin MIPI camera FPCs differ — e.g. pin 12/23 assignments — and
another board's pinout has shorted AVDD to GND before). Always work
from the OSPTEK schematic, never from another board's camera pinout.

Brief facts, for bring-up only:

| Item | Value |
|---|---|
| Sensor | SmartSens SC2336, 2 MP CMOS, 1/3", rolling shutter, 1928×1088 active (1920×1080 output), 30 fps max at 1080p, 2-lane MIPI CSI-2, RAW8/RAW10 BGGR Bayer |
| Control | SCCB (I²C-compatible) on shared bus GPIO7/8, 100 kHz, 7-bit address **0x30**, PID **0xCB3A**; level-shifted to 1.8 V by TXS0102 (U5) |
| Clock | MCLK **24 MHz dedicated crystal (X1)** on the P4C5 — not a GPIO, nothing to wire |
| Reset | CSI_RST = **GPIO26** (J2-31), open-drain, 1.8 V; no PWDN pin |
| Power (from J1) | AVDD 2.8 V, IOVDD/DOVDD 1.8 V, DVDD per J1 labelling — see the measurement note below |
| Driver | ESP-IDF `espressif/esp_cam_sensor` includes a full SC2336 driver; xiaozhi uses `esp_video` (SC2336 is a named-supported sensor) |

**Measure before trusting one label:** J1 pin 24 is named AVDD2V8 on the
J1 symbol, but the feeding LDO's second output is labelled 3V0 on the
schematic (U1 VRD1830MLX VOUT1 = 3V0). Measure pin 24 with the board
powered. SC2336 AVDD absolute maximum is 3.4 V, so 3.0 V would still be
safe — but record the actual value. (J1 pin 23 is labelled DVDD1V5;
the SC2336 DVDD voltage is UNVERIFIED from the datasheet text
available — secondary schematics show 1.2 V. This only matters if the
camera module is ever re-wired by hand; through the bundled FPC it
just works.)

Full detail: `vendor/osptek-esp32p4c5/docs/ESP32-P4-Camera_Spec.pdf`
(Ch. 3, 24-pin FPC) and `vendor/osptek-esp32p4c5/docs/SC2336_Datasheet_V0.7.pdf`.

---

## 3. 10.1" LCD panel + adapter (driver/converter) board

![Display adapter board](docs/images/display-adapter-board-schematic.jpg)

*Figure 3 — 10.1" MIPI adapter board V1.1. Source:
`vendor/osptek-display-10.1inch/versions/YDP1010BT006-V1/adapter/PCB-10.1-P4-adapter-V1.1.pdf`
(schematic) and `adapter-board-schematic.jpg` in the display submodule.
Panel part number on the actual unit (B005 vs BT003/BT006/BT008)
should be confirmed from the panel label — touch behaviour is
identical across all four; only the outline differs.*

Panel: 10.1" TFT, IPS **in-cell** (touch sensor inside the display
cell), 800×1280, 16.7M colours, normally black, NTSC 60%, contrast
1500. Driver / touch IC: **JD9366TC** (Jadard TDDI — display driver +
capacitive touch in one chip; up to 10 fingers). Backlight: 32 LEDs,
80 mA, Vf 21.6 / 24 / 25.6 V. Power: VDD1.8 (1.65/1.8/1.95 V), AVDD
+5.0/5.5/6.0 V, AVEE −6.0/−5.5/−5.0 V. Luminance is quoted
inconsistently in the panel datasheet (§1: 500 cd/m² typ; §4.1: 350 typ
/ 300 min) — do not quote a single number. Display driver: OSPTEK's
`esp_lcd_jd9366` (DSI 2 lanes @ 1500 Mbps, DPI clock 76 MHz,
800×1280); touch driver: OSPTEK's custom `esp_lcd_touch_jd9366`
(I2C 0x68, polled, chip-ID 0x9032).

### 3.1 The single-connection links (no pin-by-pin wiring)

- **Panel 45P FPC → adapter J1** (FH26W-45S-0.3SHW(60), 0.3 mm).
  What the FPC carries, grouped (panel-datasheet §2 numbering; the
  adapter schematic symbol numbers the same connector mirrored, i.e.
  adapter pin = 46 − panel pin — use the panel numbers below):
  - Power: pins 1–2 GND; 3–4 AVDD (+5.5 V typ, from the adapter's
    LP3102 charge pump, +5.6 V); 5 NC; 6–7 AVEE (−5.5 V typ, LP3102);
    8–9 GND; 31–32 VDD1.8; 33 GND.
  - DSI video (4 lanes + clock, differential): 10–11 D3, 13–14 D0,
    16–17 CLK, 19–20 D1, 22–23 D2 (pins 12/15/18/21/24–25 GND). **Only
    D0/D1 + CLK reach the host** via adapter J2 (§3.2); D2/D3
    terminate at the adapter.
  - Control: 26–27 ID0/ID1 (NC); **28 LEDPWM — panel output
    (JD9366TC `CABC_PWM_OUT`), unconnected on the adapter, no
    host-side connection — there is no separate PWM pin**; 29 TE
    (tearing effect output); 30 RESET.
  - **Touch (in-cell TDDI, same FPC, no second cable): 34 TP-SCL,
    35 TP-SDA, 36 TP-INT, 37 TP-RST.** Touch I2C is 1.8 V at the panel,
    level-shifted to 3.3 V on the adapter (Q1/Q2 2SK3018W FETs).
  - Backlight: 38 GND; 39–42 LEDK1–4 (cathodes); 43 NC; 44–45 LEDA+
    (anodes); plus shield pins SH1/SH2.
- **Adapter J2 → P4C5 J6:** one 15-pin 1.0 mm FFC, 1:1 — see the
  reference table in §1.6. (The "CAMERA" silkscreen on J2 is just the
  reused connector footprint — it carries DSI, not a camera.)

### 3.2 Adapter power (for reference — no wiring needed)

All from the single 3.3 V input on J2 pins 14/15; no separate jack, no
USB. U1 SY7200 backlight boost (80 mA, RS1 2.49 Ω @ FB 200 mV; EN
driven by LCD_BL with 10 kΩ pull-up → backlight ON by default); U2
LP3102QVF charge pump (+5.6 V AVDD / −5.6 V AVEE); U3 XC6206P182MR
1.8 V LDO; Q1/Q2 FETs level-shift touch I2C (3.3 V ↔ 1.8 V); K1
pushbutton manual LCD reset (display-only, shorts the LCD RESET node
to GND — the reliable display reset — but it does not touch TP_RST,
is not a P4 reset, and is not firmware-controllable); D2/D3 1N4148
diode-coupled reset paths.

### 3.3 Adapter J3 pads — FULL table (the exception: wire these by hand)

J3 is a 1×5P, 2.54 mm header. **There are no 3V3 or GND pins on J3**
(the 3V3/GND tap is the separate header J4, §3.4). These five jumpers
go to the P4C5 lower header J4. Only the backlight wire is required;
the rest are optional.

| Pin | Signal | Direction / function | Voltage | Notes |
|---|---|---|---|---|
| 1 | LCD_BL | P4 out — backlight enable (SY7200 U1 EN) | 3.3 V (P4 GPIO) | **REQUIRED — the main one.** → P4C5 **J4-31, GPIO20 (designated pin)**. Backlight is ON by default (10 kΩ pull-up R1 to VCC3V3), so with this wire left off the backlight stays on; drive GPIO20 low to turn it off. **Dimming is available through this pin:** the SY7200 EN pin is an EN/PWM dimming input (20 kHz–1 MHz per the SY7200A datasheet), so 25 kHz LEDC PWM on GPIO20 dims (0% = off, 100% = full 80 mA). There is no separate PWM pin — panel LEDPWM (FPC pin 28) is a panel *output*, unconnected. Fitted-part suffix (SY7200 vs SY7200A) and dimming linearity at 25 kHz are UNVERIFIED — bench-check linearity. |
| 2 | TP_INTo (touch INT out; silkscreen "TP_NT", same net as TP_INT / TSIX) | P4 in — touch interrupt output from panel | 1.8 V | **OPTIONAL — poll only, never use as an interrupt.** → P4C5 **J4-32, GPIO21** if wired at all. Expect **~1.6–1.8 V idle, ~0 V asserted** at J3-2 (panel drives the R9/R10 midpoint directly; ~0.9 V idle would indicate a fault/load, not an expected value). 1.8 V is below the P4's 3.3 V-domain VIH (2.475 V, ESP32-P4 datasheet Table 5-4), so a GPIO interrupt here is unreliable by specification. Poll touch over I2C instead (OSPTEK examples poll; the JD9366 touch driver never reads an interrupt GPIO, so enabling one in code would be silently ignored). Level-shift 1.8 V → 3.3 V if an interrupt/wake is ever wanted. May be left unconnected. |
| 3 | LCD_RST | P4 out — panel reset | 1.8 V net (pulled up by R5 10 kΩ to 1V8) | **OPTIONAL — pull-low-only (open-drain).** → P4C5 **J4-22, GPIO5**. Diode-coupled (D2, 1N4148): drive open-drain — pull low to reset, high-Z otherwise; never drive high. Low level is marginal by design (~0.4–0.5 V vs panel VIL max 0.54 V); K1 is the reliable reset path. May be left unconnected — OSPTEK's example uses reset GPIO −1 and relies on power-on reset. |
| 4 | TE (tearing effect) | P4 in — tearing-effect output from panel | 1.8 V | **OPTIONAL.** → P4C5 **J4-21, GPIO4**. May be left unconnected. |
| 5 | TP_RSTin (touch reset in) | P4 out — touch reset | 1.8 V net (pulled up by R6 10 kΩ to 1V8) | **OPTIONAL — pull-low-only (open-drain).** → P4C5 **J4-23, GPIO6**. Diode-coupled (D3, 1N4148): same drive rules as LCD_RST. **This is the only warm-reboot touch recovery:** DSI software reset (0x01, SWRESET) is display-only — it does not reset touch (separate TP_RESX), the init table contains no standalone 0x01, and the vendored driver's SWRESET call is commented out (`esp_lcd_jd9366.c:346`). If touch ever needs resetting without a power cycle, it needs TP_RST (GPIO6) or a power cycle. May be left unconnected for initial bring-up (both resets are pulled up on the adapter; cold boot is covered by power-on reset). |

**Minimum to get display + touch working:** the 15-pin FFC cable only
(touch I2C rides on J6 pins 11/12). All five J3 jumpers are optional
extras — but fit the LCD_BL jumper (J3-1 → GPIO20) if any backlight
control or screen-off is wanted at all.

**Backlight alternative — GPIO23 (J4-34): do not use unless you also
change the firmware.** Wiring adapter J3-1 to GPIO23 works electrically
(the adapter does not care which GPIO drives it), and 25 kHz LEDC PWM
is valid there too. But the draft Xiaozhi board drives the backlight on
GPIO20, so built as drawn with the unmodified draft, backlight control
is silently dead — stuck ON at full brightness (the adapter pull-up
holds EN high; the draft's PWM on GPIO20 reaches only the P4C5's
on-board U2 boost, which is unpopulated at J3). Keeping GPIO23 needs
two code changes: `config.h` `DISPLAY_BACKLIGHT_PIN` 20 → 23, plus new
code driving GPIO20 LOW (otherwise U2 runs open-circuit). That split
buys almost nothing: U2's open-circuit run costs ~2 mW in its specified
open-LED protection mode (clamp 28/30/33 V min/typ/max), and the
GPIO20-LOW fix does not even cover the boot transient (R1 holds EN high
until firmware configures GPIO20 as output-low at every power-on/reset).
Also note: with EN = 0 the boost is off but VLED+ still sits at
≈2.7–3.3 V through the passive L1→D1 path — expect ≈3 V, not 0 V, when
testing "off". **Recommendation: revert to / keep GPIO20 (J4-31).**

### 3.4 Adapter J4 — VERIFIED, exists (power tap only)

| Pin | Signal | Direction / function | Voltage | Notes |
|---|---|---|---|---|
| 1 | VCC3V3 | Power out (3.3 V tap) | 3.3 V | 1×2P, 2.54 mm header. Power tap only — no signals. |
| 2 | GND | Ground | 0 V | As pin 1. |

**Leave adapter J4 unconnected** in this build. (Verified from the
adapter schematic V1.1 — it is a real header, not an invented one. Do
not confuse it with adapter J3, which carries the five control
signals.)

---

## 4. reSpeaker Flex XVF3800 Linear-4 (core board + linear mic array)

![reSpeaker XVF3800 pinout](docs/images/xvf3800-pinout.jpg)

*Figure 4 — pinout photo of the USB 4-mic array board, NOT the Flex.
Source: `docs/images/xvf3800-pinout.jpg` (Seeed wiki pinout photo).
It is kept because the 20-pin host header it labels carries the same
XMOS signals, in the same positions, as the Flex core board's 20-pin
header (§4.1) — the middle inset shows the XIAO solder pads; the
right inset shows the header with XMOS GPIO labels. The board in the
photo is not the board in this build: the Flex is a split system (see
below), has no LED ring and no Mute button, and its amp is a
TPA3139D2. Flex core-board header photos are linked in
[`sources/seeed-flex/flex.md`](sources/seeed-flex/flex.md); local Flex
images are a follow-up (binary files cannot be pushed with the text
only connector used for this repo). Pin 1 of the header is marked
with a dot on the PCB — verify orientation on the physical board
before connecting.*

![reSpeaker XVF3800 J3 schematic](docs/images/xvf3800-gpio-sk.png)

*Figure 5 — XVF3800 J3 schematic snippet (Seeed USB-array wiki).
Source: `docs/images/xvf3800-gpio-sk.png` (local copy in the main
repo). The two sources agree on all 20 header pins. R72/R73 are the
4.7 kΩ I2C pull-ups to VDDIO.*

Board: reSpeaker Flex XVF3800 Linear-4 (Seeed p-6738). **Not** the
USB 4-mic array (p-6488) — an earlier version of this document
described that board, and its firmware, amp, buttons, LEDs, and XIAO
D2 mapping must not be carried across. The Flex is a **split system**:
a core board holding the XMOS XVF3800, the TLV320AIC3104 codec, and a
TPA3139D2 Class-D amp, plus a **separate linear mic array board**
joined by a 24-pin FPC cable (§4.4). The array carries 4× PDM MEMS
mics at 33 mm linear spacing, ~180° front pickup with rear
suppression (the circular array variant is 44 mm spacing, 360°).
MIC_CLK is internal only — there is **no host-facing PDM interface**;
the host receives processed PCM over I2S or USB. On-board processing,
no host code needed: full-duplex mono AEC, adaptive beamforming,
de-reverb, noise suppression, AGC (60 dB range), limiter; DoA
available over I2C (`DOA_VALUE`, 0–359° + speech flag). The XVF3800
has **no wake-word engine** — wake-word runs on the P4 (Xiaozhi AFE).

Firmware (flash **before** wiring I2S):
`respeaker_flex_i2s_l16k2ch_v1.0.4.bin` — I2S, **l**inear geometry,
**16k** pipeline, **2ch** — from [respeaker/reSpeaker_Flex](https://github.com/respeaker/reSpeaker_Flex)
(`xmos_firmwares/i2s/v1.0.4/`; circular equivalents are the `c…`
files). Flash with `dfu-util` over the XMOS USB-C port (the one near
the RST button). **Do not flash any USB firmware** — it disables the
I2S path entirely — and **do not flash USB-array firmware onto the
Flex** (different board, different mic geometry). DFU trap: I2S
firmware supports only I2C DFU, so reflashing later requires Safe Mode
(hold the **Boot** button while powering on — there is no Mute button
on the Flex).

**Clock direction — read this before wiring I2S.** The Flex firmware
repo labels its `i2s/` images "I2S slave images", and Seeed's own Flex
I2S test sketch sets the host to master (`cfg.is_master = true`). The
MakerGuides Flex tutorial reports the opposite from bench testing:
the XVF3800 drives BCLK/LRCK at a fixed **48 kHz, 2 channels, 32-bit**
bus, and the official sketch's master setting "is wrong for real
audio" (a 16 kHz stream would play three times too fast). Its working
sketches use `is_master = false` and the driver reports 48 kHz with
the host as slave. **This document follows the bench evidence: the
XVF3800 is the I2S master, the P4 is the slave, bus 48 kHz** — but the
sources conflict, so the bench check in the appendix (P4 slave first,
then look for BCLK/LRCK on the bus) is mandatory, not optional. The
"16k" in the firmware filename is the **pipeline** rate, not the bus
rate; the P4 must resample 48 kHz ↔ 16 kHz for Xiaozhi.

### 4.1 20-pin host header (2×10P, 2.54 mm) — FULL 20-pin table

Pin 1 is marked with a dot on the PCB — verify orientation on the
physical board before connecting. The XVF3800 is the I2S **master**
(see the clock-direction note above), bus **48 kHz, 32-bit stereo
slots**; the P4 is the slave. (I2S0 is hard-wired to the on-board
ES8311 on GPIO9–13, so I2S1 is used here.) The header carries the
same XMOS signals in the same positions as the USB array's J3 — the
comparison is what proved it — but the clock directions are inverted
relative to the USB-array document this section replaces.

| Pin | Signal | Direction / function | Voltage | Notes |
|---|---|---|---|---|
| 1 | MCLK | **Out — from the XVF3800. Do not drive from the P4.** | 3.3 V | **Leave unconnected — see §4.5.** XMOS GPIO X1D11. Frequency UNVERIFIED (12.288 MHz inferred from 48 kHz × 256). |
| 2 | I2S_LRCK | **Out — word select from the XVF3800** | 3.3 V | → P4 **GPIO28** (J2-29). XMOS GPIO X1D01. Shared with MAX98357 LRC. |
| 3 | I2S_DATA0 | In — playback from P4 (AEC far-end reference) | 3.3 V | ← P4 **GPIO30** (J2-27). XMOS GPIO X1D00. Same net also feeds MAX98357 DIN — the TX fan-out is what makes AEC/barge-in work. |
| 4 | GND | Ground | 0 V | Common ground (use a short, solid wire; pick the nearest GND pin). |
| 5 | I2C_SDA | In/out — I2C data | 3.3 V | ↔ P4 **GPIO7** (J4-24), shared bus, XVF3800 addr **0x2C**, 100 kHz. 4.7 kΩ pull-up R72 to VDDIO on board. XMOS GPIO X0D38. |
| 6 | I2C_SCL | In/out — I2C clock | 3.3 V | ↔ P4 **GPIO8** (J4-25), shared bus. 4.7 kΩ pull-up R73 to VDDIO on board. XMOS GPIO X0D37. |
| 7 | X1D13 | General-purpose input (GPI1) | 3.3 V | Unused. Leave unconnected (floats unless firmware enables a pull). |
| 8 | GND | Ground | 0 V | — |
| 9 | +5V | Power in | 5 V | Power input. Use the board's own USB-C **or** the PH2.0 host port **or** pins 9/10 from the shared rail — **one 5 V input at a time**, not two (never feed 5 V on pins 9/10 while USB/PH2.0 already powers the board). USB-C is still needed for DFU flashing. A separate 12 V terminal also exists — see §4.3. |
| 10 | +5V | Power in | 5 V | As pin 9 (same rail). |
| 11 | VDDIO | **3.3 V OUT from the board — never an input** | 3.3 V out | Do not feed 3.3 V in here. Expect ~3.3 V when powered. |
| 12 | GND | Ground | 0 V | — |
| 13 | SPI_MISO | Unused (SPI control interface, inactive in I2S firmware) | 3.3 V | Leave unconnected. XMOS GPIO X0D39. |
| 14 | SPI_MOSI | Unused | 3.3 V | Leave unconnected. XMOS GPIO X0D11. |
| 15 | SPI_CLK | Unused | 3.3 V | Leave unconnected. XMOS GPIO X0D10. |
| 16 | SPI_CS_N | Unused | 3.3 V | Leave unconnected. XMOS GPIO X0D00. |
| 17 | GND | Ground | 0 V | — |
| 18 | I2S_DATA2 / GPI2 | **Disputed — UNVERIFIED.** XMOS GPIO X1D34. | 3.3 V | **Leave unconnected.** The USB-array docs call X1D34 DATA2, an output feeding the internal DAC; the Flex header table calls it GPI2, an input. No Flex schematic is published to settle it. Either way it is not a host connection. |
| 19 | I2S_DATA1 | Out — processed mic stream to P4 | 3.3 V | → P4 **GPIO29** (J2-30). Left slot = mono mic. XMOS GPIO X1D22. |
| 20 | I2S_BCLK | **Out — bit clock from the XVF3800** | 3.3 V | → P4 **GPIO27** (J2-32). 3.072 MHz @ 48 kHz, 32-bit stereo. XMOS GPIO X1D10. Shared with MAX98357 BCLK. |

Wiring summary (P4C5 → Flex 20-pin header): GPIO27 (J2-32) ← pin 20 BCLK;
GPIO28 (J2-29) ← pin 2 LRCK; GPIO30 (J2-27) → pin 3 DATA0; GPIO29
(J2-30) ← pin 19 DATA1; GPIO7 (J4-24) ↔ pin 5 SDA; GPIO8 (J4-25) ↔
pin 6 SCL; GND → pins 4/8/12/17; pin 1 (MCLK) and pin 18 (DATA2/GPI2)
unconnected; nothing on SPI pins 13–16 or X1D13 (pin 7). **The P4 is
the I2S slave on this bus — BCLK and LRCK are inputs, not outputs.**

### 4.2 XIAO solder pads — FULL table (same nets as the 20-pin header)

The XIAO pads are bare solder pads on the core board for a soldered
XIAO ESP32-S3. **Correction to an earlier assumption: the XIAO
pads ARE a connection point on this unit** — headers are soldered
where an XIAO would go, so the pads are fully accessible and
electrically the same nets as the 20-pin header. **The header is
preferred for P4 wiring** (standard 2.54 mm header, all signals
including +5V/SPI/VDDIO/GND in one connector, mechanically robust);
the XIAO pads are usable and equivalent for the I2S/I2C nets. **Never
wire both connectors to different P4 GPIOs** — they are the same nets,
so that would short those GPIOs together (and a fitted XIAO would
contend on the same nets). Pick one connector. A 4-pin header next to
the XIAO footprint breaks out GND, D3, D2, D0.

Pad labels are as printed in the pinout photo (middle inset). "D#"
numbers are the XIAO-footprint pad numbers used in Seeed docs; the
XIAO-side GPIO numbers below are the standard XIAO ESP32-S3 numbers.

| Pad | Signal | Header-equivalent net | Direction / function | Voltage | Notes |
|---|---|---|---|---|---|
| XIAO_D0 (D0) | Spare XIAO GPIO | None (spare) | XIAO GPIO1 | 3.3 V | Plain spare XIAO GPIO (ADC1; usable for a push-button to GND with internal pull-up). |
| XIAO_D1 (D1) | Spare XIAO GPIO | None (spare) | XIAO GPIO2 | 3.3 V | Presumably spare — **no source mentions D1 on the Flex at all; UNVERIFIED.** Do not rely on it until checked on the board. |
| XIAO_D2 (D2) | **XVF3800 hardware reset** | None (reset line) | XIAO GPIO3, **active low** | 3.3 V | **D2 IS RST on the Flex.** Drive low to reset the XVF3800 (a clear-configuration sketch pulses it low). **Never hold it low at boot** — GPIO3 is an ESP32-S3 strapping pin (JTAG source select). Which XVF3800 pin the reset line lands on is not stated in any source (presumably RST_N — UNVERIFIED). An earlier note said D2 was a spare GPIO with no reset — that was the USB-array board, not this one. |
| XIAO_D3 (D3) | Spare XIAO GPIO | None (spare) | XIAO GPIO4 | 3.3 V | Plain spare XIAO GPIO (ADC1; free for a sensor or relay). |
| I2C_SDA (D4) | I2C data | **Pin 5** | In/out — I2C, addr 0x2C | 3.3 V | Same net as pin 5. XIAO GPIO5. |
| I2C_SCL (D5) | I2C clock | **Pin 6** | In/out — I2C | 3.3 V | Same net as pin 6. XIAO GPIO6. |
| I2S_DATA1 (D6) | Processed mic stream | **Pin 19** | Out — XMOS → host | 3.3 V | Same net as pin 19. XIAO GPIO43. |
| I2S_DATA0 (D7) | Playback / AEC reference | **Pin 3** | In — host → XMOS | 3.3 V | Same net as pin 3. XIAO GPIO44. |
| I2S_LRCK (D8) | Word select | **Pin 2** | **Out — XMOS → host** | 3.3 V | Same net as pin 2. XIAO GPIO7. (Labelled `I2S_LRCK` in the photo inset.) |
| I2S_BCLK (D9) | Bit clock | **Pin 20** | **Out — XMOS → host** | 3.3 V | Same net as pin 20. XIAO GPIO8. |
| MCLK (D10) | Master clock | **Pin 1** | **Out — XMOS → host** | 3.3 V | Same net as pin 1. XIAO GPIO9. Same leave-unconnected rule (§4.5). |
| 5V | +5V power in | **Pins 9/10** | Power in | 5 V | Same rail as pins 9/10. One 5 V input at a time (see §4.1). |
| GND | Ground | **Pins 4/8/12/17** | Ground | 0 V | Same ground. |
| 3.3V | VDDIO out | **Pin 11** | **3.3 V OUT — never an input** | 3.3 V out | Same net as pin 11 VDDIO. Do not feed 3.3 V in here. |

Note: the pinout photo's right-inset labels the header with XMOS
GPIO names (X1D11 = MCLK, X1D01 = LRCK, X1D00 = DATA0, X0D38 = SDA,
X0D37 = SCL, X1D34 = DATA2, X1D22 = DATA1, X1D10 = BCLK, X0D39/X0D11/
X0D10/X0D00 = SPI, X1D13 = spare) — the same header, board rotated
180°. The photo's middle inset prints one label as "I2S_DATAQ" where
"I2S_DATA0" is meant (the "0" renders like a "Q"). **That photo is of
the USB-array board; the XMOS labels are the same on the Flex, but the
D2 note in the old caption ("NOT RST") is reversed for the Flex —
see the D2 row above.**

### 4.3 Other Flex connectors and controls

| Item | Signal / function | Voltage | Notes |
|---|---|---|---|
| 3.5 mm AUX jack | Headphone / active-speaker output from the TLV320AIC3104 codec | Line/headphone level | Not amplified. **Verified for the Flex: when both the jack and the JST speaker are connected, audio plays only through the 3.5 mm jack.** Unused in the recommended route. |
| JST speaker connector | Amplified output from the TI TPA3139D2 Class-D amp | 5 V or 12 V supply | **One speaker only, rated 10 W at 4 Ω.** The TPA3139D2 chip is stereo-capable, but only one speaker is brought out on the Flex, so in practice it drives one speaker; whether it is wired PBTL or single-channel BTL is UNVERIFIED (no Flex schematic published). A solder pad at the back takes a hard-wired speaker. **Polarity (+/−) is UNVERIFIED in the docs — check the silkscreen (red = +).** Only for a single-speaker route; the dual MAX98357 is still needed for two-speaker stereo (§5). |
| 12 V external power terminal | 12 V in, P1 priority | 12 V | Supplies 12 V to the whole system and supports the full 10 W speaker load. 12 V + USB-C simultaneously is supported and tested (12 V / 2 A + USB-C for data). At 5 V the TPA3139D2 delivers far less than 10 W — whether 5 V suffices for the 3 W / 8 Ω speakers through the Flex amp is UNVERIFIED (bench check). |
| USB-C port (XMOS side, near the RST button) | Power + data, USB Audio Class 2.0; DFU (VID 2886, PID 001a) | 5 V in | **Use this port** for power and DFU flashing. |
| PH2.0 locking port | Second host port: same UAC 2.0 audio + DFU as USB-C | 5 V in | A locking-latch host connection for internal routing / motherboard integration — not power-only. |
| USB-C port (XIAO side, if a XIAO is fitted) | XIAO ESP32-S3 USB | 5 V | Do NOT use for XVF3800 DFU. (No XIAO is fitted in the recommended build.) |
| RST button | Hardware reset for the XVF3800 | — | Restarts the chip, like a full power cycle. |
| SafeMode (Boot) button | Hold while powering on = **Safe Mode** | — | The only way back to USB DFU after I2S firmware is flashed. There is **no Mute button** on the Flex. |
| PWR LED | Green power-on indicator | — | The only onboard LED. There is **no WS2812 LED ring** on the Flex core board (the USB array's 12-LED ring does not exist here), so no DoA light display; the XIAO's own user LED is on GPIO21. |
| XTAG4 debug pads | XMOS debug | — | Reserved pad, not soldered at the factory. Not used in this build. |
| Mics | 4× PDM MEMS, 33 mm linear spacing, ~180° front pickup with rear suppression | — | On the **separate array board**, joined by the 24-pin FPC (§4.4). Keep the mic inlets facing the user; mechanically isolate speaker enclosures from the array board (structure-borne vibration is not in the far-end reference, so AEC cannot remove it). |

### 4.4 24-pin FPC mic array interface (core board ↔ array board)

0.5 mm pitch, locking latch, 20 cm cable included. Insert with the
exposed contacts facing the metal contacts inside the connector and
the stiffener side outward; open the locking tab before inserting or
removing, and disconnect power first. Only MIC_D1–D4 are used by the
4-mic arrays; MIC_D5–D8 are spare.

| Pin | Signal | Type | Notes |
|---|---|---|---|
| 1–2 | MIC_VDD | Power out | 3.3 V microphone supply (dual pin for stability) |
| 3 | GND | Ground | Power return |
| 4 | MIC_CLK | Out | Global microphone clock, 2–4 MHz |
| 5 | GND | Ground | Clock shielding |
| 6 | MIC_D1 | In | Channel 1 |
| 7 | GND | Ground | D1 isolation |
| 8 | MIC_D2 | In | Channel 2 |
| 9 | GND | Ground | D2 isolation |
| 10 | MIC_D3 | In | Channel 3 |
| 11 | GND | Ground | D3 isolation |
| 12 | MIC_D4 | In | Channel 4 |
| 13 | GND | Ground | D4 isolation |
| 14 | MIC_D5 | In | Channel 5 — spare (not used by 4-mic arrays) |
| 15 | GND | Ground | D5 isolation |
| 16 | MIC_D6 | In | Channel 6 — spare |
| 17 | GND | Ground | D6 isolation |
| 18 | MIC_D7 | In | Channel 7 — spare |
| 19 | GND | Ground | D7 isolation |
| 20 | MIC_D8 | In | Channel 8 — spare |
| 21 | GND | Ground | D8 isolation |
| 22 | GPIO_1 | I/O | Expansion line |
| 23 | GPIO_2 | I/O | Expansion line |
| 24 | GND | Ground | GPIO shielding ground |

### 4.5 MCLK (header pin 1) and the clock-direction question (UNVERIFIED in one respect)

MCLK on the Flex is an **output from the XVF3800** (header pin 1,
XMOS X1D11), per the MakerGuides header table. **Do not drive a host
MCLK onto pin 1** — that would be output-vs-output contention with
the chip's own master clock. Its frequency is **not stated in any
source**: 12.288 MHz (256 × 48 kHz) is the standard inference, and
the XMOS datasheet's 12.288 MHz (§5.1.1) vs 24.576 MHz (§7.2)
disagreement is a firmware-multiplier question, not a pin question.

What is still genuinely open is the **clock direction itself**: the
Flex firmware repo labels its `i2s/` images "I2S slave images" and
Seeed's official Flex I2S test sketch sets the host to master, while
the MakerGuides tutorial's bench work says the XVF3800 is the master
at 48 kHz and the official sketch setting is wrong for real audio.
**Bench-test ladder, in order:** (1) configure the P4 as I2S **slave**
and scope BCLK (pin 20) and LRCK (pin 2) — if the XVF3800 drives
them, the master direction is confirmed and the wiring in §4.1
stands; (2) if the bus is silent (no clocks with the P4 in slave
mode), the XVF3800 is in fact the slave — reconfigure the P4 as
master at 48 kHz and re-check; (3) probe MCLK (pin 1) with the P4
GPIO Hi-Z before ever driving anything onto it. A multimeter is safe
but inconclusive for clocks (a clock reads ~1.65 V DC average) — use
the scope. Note: `mclk_multiple = 768` alone puts no clock on a wire
— a real MCLK also needs `.mclk = <GPIO>` in the I2S config, and on
the Flex that would be wrong anyway (MCLK is an output).

### 4.6 What does NOT exist on this board

- **No Mute button and no mic-mute LED.** Muting is by software
  command only. Safe Mode is entered with the Boot button, not Mute.
- **No WS2812 LED ring.** There is no DoA light display on the Flex
  core board.
- **No second I2S bus on the XIAO pads.** D6–D9 are the same nets as
  the 20-pin header, not a second bus.
- **No onboard stereo speaker output.** The TPA3139D2 brings out one
  speaker only; two-speaker stereo needs the dual MAX98357 (§5).

---

## 5. Adafruit Dual MAX98357A (stereo I2S amp) — short table

![Adafruit MAX98357 stereo amp](docs/images/max98357-stereo-pinout.jpg)

*Figure 6 — Adafruit MAX98357 I2S Class-D stereo amplifier board (two
MAX98357A chips, one per channel, shared BCLK/LRC/DIN). Source:
[Adafruit MAX98357 learn guide, Pinouts – Stereo](https://learn.adafruit.com/adafruit-max98357-i2s-class-d-mono-amp/pinouts-stereo).
No ESP32 wiring page exists in the Adafruit guide; the GPIO numbers
below come from this project's board/firmware config, not Adafruit.*

The amp shares the **same I2S bus** as the XVF3800 (§4) — no second I2S
port, no extra clocks. One TX stream feeds both. Keep it simple: this
is a simple board.

| Pin | Signal | Direction / function | Voltage | Notes |
|---|---|---|---|---|
| VIN | Power in | Power in | 5 V (2.5–5.5 V) | **Dedicated 5 V feed from the supply (§6)** — do NOT power from the P4C5 header 5 V pins (current rating UNVERIFIED). 5 V recommended for max power. |
| GND | Ground | Ground | 0 V | Common ground (P4C5 GND + XVF3800 GND). Must be solid — Adafruit warns a weak ground causes "raspy-sounding tones with intermittent volume increases". |
| BCLK | Bit clock in | In — from the shared bus (XVF3800 master) | 3.3 V logic | ← P4 **GPIO27** (J2-32), same net as Flex header pin 20. 3.072 MHz @ 48 kHz. |
| LRC | Word select in (Adafruit "LRC" = ESP-IDF "WS") | In — from the shared bus (XVF3800 master) | 3.3 V logic | ← P4 **GPIO28** (J2-29), same net as Flex header pin 2. |
| DIN | Data in | In — from P4 | 3.3 V logic | ← P4 **GPIO30** (J2-27), same net as Flex header pin 3 (same TX stream as the XVF3800 AEC reference). |
| GAIN | Gain select | — | — | **Leave unconnected = 9 dB default.** Solder jumpers 3/9/15 select 3 dB / 15 dB (3+9 for 3 dB, 15+9 for 15 dB); 6 dB / 12 dB need a wire to VIN/GND. Gain is latched at power-up — cycle power after changing it. Start at 9 dB. |
| Close for 3V jumper (back of board) | Right-chip SD_MODE strap | — | — | **Leave open at 5 V.** Solder closed only when powering from 3/3.3 V, or the right chip drops out of the "Right only" band. |
| LEFT + / − | Speaker 1 output | Out — BTL audio | — | One 3 W / 8 Ω speaker per terminal block. |
| RIGHT + / − | Speaker 2 output | Out — BTL audio | — | As LEFT. |

No MCLK pin (the amp does not need MCLK; leave any MCLK output
disconnected). No SD/shutdown header pin on the stereo board — do not
assume GPIO shutdown is possible. Stereo channel selection: nothing to
set — the two MAX98357A chips are factory-configured via their SD_MODE
pin voltages. Outputs are bridge-tied (BTL): **never connect either
speaker wire to ground, and never feed the output into another
amplifier.** Speakers must be ≥ 4 Ω moving-coil only. Output is a
~300–330 kHz PWM square wave. Speaker match at 5 V: 8 Ω gives 1.8 W
max @ 10% THD (1.4 W @ 1% THD) per channel — comfortably under the
speakers' 3 W rating. Current: budget **1 A @ 5 V for the amp alone**
(worst case both channels clipping ≈ 800–850 mA; Adafruit's "up to
650 mA, spec at least 800 mA" is mono-oriented and ambiguous). Pops:
the chip has click/pop suppression, but expect a possible pop on first
playback; keeping the I2S stream running (outputting silence) rather
than starting/stopping it mitigates this.

**Fallback if the speakers stay silent while the mic path works:**
the shared bus runs 32-bit slots at 48 kHz because the XVF3800
requires them; the MAX98357 is a standard I2S DAC (8–96 kHz) and
32-bit slots are expected to work, but this exact combination is
UNVERIFIED. The fallback is a second I2S port (I2S2) dedicated to the
MAX98357 at 16 kHz / 16-bit stereo with its own BCLK/WS/DIN on other
free GPIOs (e.g. GPIO31/32/33 — none are strapping pins), driven by
the P4 as master. That costs 3 more GPIOs and a small amount of code;
it does not affect the XVF3800 path.

---

## 6. Speakers + power supply — minimal tables

### 6.1 Speakers (2×, bundled)

| Item | Value | Notes |
|---|---|---|
| Speaker | 3 W, 8 Ω, moving-coil | One per MAX98357 terminal block (LEFT / RIGHT). Confirm left vs right by playing a test tone; swap at the terminal blocks if reversed — do not rewire I2S. |
| Wiring | + to +, − to −, one speaker per block | **BTL — never ground a speaker lead.** Measure each speaker: ~8 Ω across its two wires, open circuit from either wire to ground. |
| P4C5 bundled speaker | 2415 cavity speaker, 8 Ω / 1 W | For the on-board NS4150 mono amp via J9 only — not used in the recommended route. |

### 6.2 Power (one 5 V / 3 A supply, three separate feeds)

| Feed | Route | Notes |
|---|---|---|
| P4C5 | Its own USB-C (J8 OTG/data or J7 debug) | Either Type-C is a 5 V input (diode-ORed by LM66200 into VIN_5V). |
| XVF3800 (Flex) | Its own USB-C (XMOS-side port, near the RST button) | Also needed for DFU flashing. Alternative 5 V inputs: PH2.0 host port, or header pins 9/10 from the shared rail — one 5 V input at a time, not two. Optional 12 V via the 2-pin terminal (P1 priority) for full 10 W speaker output; 12 V + USB-C simultaneously is supported. |
| MAX98357 | VIN wired directly to the 5 V rail (own wires) | **Never via the P4C5 header 5 V pins** (current rating UNVERIFIED). |
| Ground | Common ground everywhere, star-pointed at the supply | P4C5 GND ↔ Flex header GND ↔ MAX98357 GND. I2S does not work without it. |

Peak load **~2.0–2.2 A** (estimates — measure on the bench): P4C5 +
LCD + camera ~0.8–1.1 A, XVF3800 ~0.1–0.2 A, amp ~0.85 A worst case.
**A 5 V / 3 A supply is adequate** (~0.85 A headroom over peak); 4 A is
harmless but unnecessary. (The "~3.0 A peak" figure in an earlier draft
double-counted the amp/backlight and does not stand.) The P4C5 has no
barrel jack and no battery input. Verify the supply's actual output
(measure 5.0 V unloaded) before plugging it into any board — a 12 V
bench-supply mis-set destroys every 5 V rail input at once (LM66200
abs. max 6 V, MAX98357 Vin abs. max 5.5 V). There is no fuse on VIN_5V;
the only current-limit device on the board is the MT9700 on the USB-A
output branch (~1.3 A), and the LM66200 ideal diode is 2.5 A per
channel (absolute maximum, not a continuous design target).

---

## Appendix — bench checks that close the remaining UNVERIFIED items

1. Flex header pin-1 orientation on the physical board (dot marker /
   square pad) before connecting.
2. I2S clock direction (§4.5): configure the P4 as I2S **slave**
   first and scope BCLK (pin 20) and LRCK (pin 2) — clocks present
   confirms the XVF3800 is master at 48 kHz. If the bus is silent,
   the XVF3800 is the slave: reconfigure the P4 as master at 48 kHz.
   Probe MCLK (pin 1) with the P4 GPIO Hi-Z before ever driving
   anything onto it; frequency UNVERIFIED (12.288 MHz inferred).
3. Camera J1 pin 24 voltage (label 2.8 V vs LDO 3V0).
4. Adapter J3-2 (TP_INTo) idle voltage: expect ~1.6–1.8 V, ~0 V asserted.
5. I2C scan on GPIO7/8: expect 0x18 (AIC3104 and/or ES8311 — ambiguous),
   0x2C (XVF3800), 0x30 (camera), 0x68 (touch; also check 0x48/0x5A).
   If XVF3800 I2C is left unwired, expect 0x18/0x30/0x68 and **no
   0x2C** — do not misread that as a fault.
6. D2-pad continuity on the Flex (expect continuity to the XVF3800
   reset net / RST button — the opposite of the USB-array board, where
   it was open).
7. Header pin-11 VDDIO voltage with the board powered over USB-C: expect ~3.3 V.
8. Bench current measurement (P4C5+LCD+camera, XVF3800) to confirm the
   5 V / 3 A recommendation.
9. MAX98357 with 32-bit I2S slots (§5 fallback) and SY7200 part suffix /
   dimming linearity at 25 kHz (§3.3).
10. Panel part number on the actual unit (B005 vs BT003/BT006/BT008) and
    exact ESP32-P4 part-number suffix from the chip marking.
