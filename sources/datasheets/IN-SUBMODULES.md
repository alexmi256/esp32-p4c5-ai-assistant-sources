# Large PDFs already inside the submodules — pointer file

These documents are NOT duplicated under `sources/datasheets/`. They ship
inside the git submodules that the coordinator adds to this repo (see the
repo README for the submodule list). Paths below are relative to the
submodule root, as vendored in the research repo
`~/workspace/esp32-ai-assistant/vendor/` on 2026-12-06; the submodule
directory names in this repo are set by the coordinator and may differ
slightly — the file paths inside each submodule are the stable part.

## P4C5 board schematic (authoritative pinout)

- Submodule: `osptek/devboard-esp32p4c5_module`
- File: `docs/ESP32-P4C5-Module_Schematic_V1.5.pdf` (1,277,382 bytes)
- Also in the same submodule: `docs/ESP32-P4C5-Module_Schematic_V1.3.pdf`
  (earlier revision) and the EN/CN user guides
  (`docs/ESP32-P4C5-Module_UserGuide_EN_20260910.pdf`).

## SC2336 camera sensor datasheet

- Submodule: `osptek/devboard-esp32p4c5_module`
- File: `docs/SC2336_Datasheet_V0.7.pdf` (1,572,561 bytes)
- The camera module's 24-pin FPC pinout (Ch. 3) is in the same submodule:
  `docs/ESP32-P4-Camera_Spec.pdf` (897,541 bytes). A rendered image of its
  Ch. 3 pinout figure is copied to `docs/images/sc2336-camera-module-pinout-chapter-3.png`
  in this repo because images inside submodules do not render in a GitHub
  README.

## JD9366TC display driver / touch datasheet

- Submodule: `osptek/display-tft-10.1inch-800x1280`
- File: `versions/YDP1010BT006-V1/datasheets/JD9366TC_DS_V0.01_20220426.pdf`
  (4,667,629 bytes)
- Same submodule: panel datasheet
  `versions/YDP1010BT006-V1/datasheets/YDP101BT006-V1.pdf`, adapter
  schematic `versions/YDP1010BT006-V1/adapter/PCB-10.1-P4-adapter-V1.1.pdf`
  (342,724 bytes; a JPG render is copied to
  `docs/images/display-adapter-board-schematic.jpg`), and the IDF5/IDF6
  JD9366 examples under `examples/`.

## Camera adapter schematic

- Submodule: `osptek/accessory-camera-mipi-sc2336`
- File: `docs/SCH_OV2710&SC2336摄像头转接板V1.1_2026-10-13.pdf`

## XVF3800 firmware, DFU guide, host control

- Submodule: `respeaker/reSpeaker_XVF3800_USB_4MIC_ARRAY`
- Files: `xmos_firmwares/i2s/readme.md`, `xmos_firmwares/dfu_guide.md`,
  `xmos_firmwares/i2s/*.bin` (including
  `respeaker_xvf3800_i2s_slave_v1.0.9_16k.bin`, the firmware this project
  flashes), `host_control/README.md`, `python_control/xvf_host.py`.

## Datasheets added directly (not in any submodule)

The files actually present under `sources/datasheets/` are the ones with no
submodule home: XMOS XVF3800 datasheet v3.2.1 (text extraction — binary PDF
was bot-blocked, see that file's header), ESP32-P4 Series Datasheet v0.7,
TI TLV320AIC3104 (Rev. G), TI LM48511 (Rev. K, SNAS416K), Silergy SY7200A
(Rev. 1.0).
