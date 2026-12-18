#!/usr/bin/env bash
# Builds the device player and puts it on the flashing page (flash/), so anyone can update a screen from the browser.
# Usage: bash tools/release_firmware.sh          the regular update page (flash/)
#        bash tools/release_firmware.sh beta     the beta page (flash/beta/): try new screen software without touching the regular one
# Then commit and push: GitHub Pages serves it within a minute or two.
set -e
HERE="$(cd "$(dirname "$0")" && pwd)"; KL="$HERE/.."; OUT="$KL/flash"; B="${TMPDIR:-/tmp}/player-release"; PRE=""
if [ "${1:-}" = "beta" ]; then OUT="$KL/flash/beta"; PRE="beta "; mkdir -p "$OUT"; fi
CLI="$LOCALAPPDATA/arduino-cli/arduino-cli.exe"
# the version the screen shows in its menu = the one the flashing page shows (date + the commit it was built from)
VER_SHORT="${PRE}$(date +%Y-%m-%d) $(git -C "$KL" rev-parse --short HEAD)"
printf '// Written by tools/release_firmware.sh: the version shown in the menu and on the flashing page.
#pragma once
#define FW_VERSION "%s"
' "$VER_SHORT" > "$KL/device/player/version.h"
FQBN="esp32:esp32:esp32s3:PSRAM=opi,FlashSize=16M,PartitionScheme=app3M_fat9M_16MB,USBMode=hwcdc,CDCOnBoot=cdc"
"$CLI" compile -b "$FQBN" --build-path "$B" "$(cygpath -w "$KL/device/player" 2>/dev/null || echo "$KL/device/player")" | grep -E "Sketch uses|error" || true
cp "$B/player.ino.bootloader.bin" "$OUT/bootloader.bin"; cp "$B/player.ino.partitions.bin" "$OUT/partitions.bin"
cp "$B/boot_app0.bin" "$OUT/boot_app0.bin"; cp "$B/player.ino.bin" "$OUT/firmware.bin"
VER="${PRE}$(date +%Y-%m-%d) · $(git -C "$KL" rev-parse --short HEAD)"
cat > "$OUT/manifest.json" <<JSON
{
  "name": "סדנת הבונים · המסך",
  "version": "$VER",
  "new_install_prompt_erase": false,
  "builds": [{ "chipFamily": "ESP32-S3", "parts": [
    { "path": "bootloader.bin", "offset": 0 },
    { "path": "partitions.bin", "offset": 32768 },
    { "path": "boot_app0.bin", "offset": 57344 },
    { "path": "firmware.bin", "offset": 65536 }
  ]}]
}
JSON
echo "release $VER ready in ${OUT#$KL/} - commit and push"
