#!/usr/bin/env bash
# Compiles device/player and flashes it to the screen over USB (for testing; releases go through release_firmware.sh). Usage: bash tools/flash_dev.sh [COM3]
set -e; KL="$(cd "$(dirname "$0")/.." && pwd)"; B="$(cygpath -w "$TMP")/klbuild"
"$LOCALAPPDATA/arduino-cli/arduino-cli.exe" compile -b "esp32:esp32:esp32s3:PSRAM=opi,FlashSize=16M,PartitionScheme=app3M_fat9M_16MB,USBMode=hwcdc,CDCOnBoot=cdc" --build-path "$B" "$(cygpath -w "$KL/device/player")" | grep -E "error|Sketch uses" || true
ET=$(ls "$LOCALAPPDATA"/../Local/Arduino15/packages/esp32/tools/esptool_py/*/esptool.exe 2>/dev/null | head -1); [ -z "$ET" ] && ET=$(ls /c/Users/$USERNAME/AppData/Local/Arduino15/packages/esp32/tools/esptool_py/*/esptool.exe | head -1)
"$ET" --chip esp32s3 --port "${1:-COM3}" --baud 921600 write_flash 0x0 "$B/player.ino.bootloader.bin" 0x8000 "$B/player.ino.partitions.bin" 0xe000 "$KL/flash/boot_app0.bin" 0x10000 "$B/player.ino.bin" | tail -1
