# Device firmware

- `daytest/`: Day-1 test firmware for the Waveshare ESP32-S3-Touch-LCD-5 (modes TOUCH, FLAPPY, SAVE, BENCH) and `usbtest.ps1` (USB round trip).
- Build: Arduino CLI, core `esp32:esp32` 4.0.0, library `ESP32_Display_Panel` 2.0.0.
  FQBN `esp32:esp32:esp32s3:PSRAM=opi,FlashSize=16M,PartitionScheme=app3M_fat9M_16MB,USBMode=hwcdc,CDCOnBoot=cdc`.
- First flash only: hold BOOT, press RESET, release BOOT; after flashing press RESET. Later flashes need no buttons.
