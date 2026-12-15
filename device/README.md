# Device firmware

- **`player/`: the real device player** (go-live plan A1, A3, A5–A7). Runs the platform's game files (Snake, Whack-a-Mole) with the kid's rules, "המשחקים שלי" menu, receives games over USB and saves them to the SD card.
  - Engines: `snake_eng.h`, `whack_eng.h` (line-by-line ports of the platform's; proven by `tools/device_test.py`).
  - Hebrew: fixed texts are images in `heb.h` (`tools/make_heb.py`); game names and messages come as images inside the game file.
  - Sample games: `samples.h` (`tools/make_samples.py` from the platform's `#parity` dump), written to the card when missing.
  - Needs a microSD card (FAT32). Libraries: `ESP32_Display_Panel` 2.0.0, `ArduinoJson` 7.
- `snake/`, `whack/`: the first test builds (games built in).

- `daytest/`: Day-1 test firmware for the Waveshare ESP32-S3-Touch-LCD-5 (modes TOUCH, FLAPPY, SAVE, BENCH) and `usbtest.ps1` (USB round trip).
- Build: Arduino CLI, core `esp32:esp32` 4.0.0, library `ESP32_Display_Panel` 2.0.0.
  FQBN `esp32:esp32:esp32s3:PSRAM=opi,FlashSize=16M,PartitionScheme=app3M_fat9M_16MB,USBMode=hwcdc,CDCOnBoot=cdc`.
- First flash only: hold BOOT, press RESET, release BOOT; after flashing press RESET. Later flashes need no buttons.
