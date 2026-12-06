# USB protocol v0.1 (draft)

How the platform (Chrome or Edge, Web Serial) talks to the device over the USB-C cable.
Kept simple on purpose: one line of JSON per message, one request at a time.

## 1. Connection
- The device appears as a USB serial port (CDC). The kid clicks "שלח למסך" and Chrome asks once to pick the device.
- Each message is one line of UTF-8 JSON ending with `\n`, at most 1,024 bytes.
- The platform sends a request and waits for the reply (timeout 2 s, then up to 3 retries). Only one request is in flight.

## 2. Messages
| Request (platform → device) | Reply (device → platform) |
|---|---|
| `{"t":"hello"}` | `{"t":"hello","device":"waveshare-s3-lcd5-800x480","profile":1,"formats":[1],"templates":{"snake":1},"games":3,"free":47}` |
| `{"t":"list"}` | `{"t":"list","games":[{"id":"g-demo01","title":"הנחש המהיר","template":"snake"}]}` |
| `{"t":"put","id":"g-demo01","size":812,"crc":3735928559}` | `{"t":"ready"}` or `{"t":"err","code":"full"}` |
| `{"t":"chunk","i":0,"data":"<base64, up to 512 bytes of the file>"}` | `{"t":"ack","i":0}` |
| `{"t":"done","id":"g-demo01"}` | `{"t":"saved","id":"g-demo01"}` or `{"t":"err","code":"crc"/"invalid"/"version"}` |
| `{"t":"delete","id":"g-demo01"}` | `{"t":"deleted","id":"g-demo01"}` |

- `crc` is CRC-32 (the same as zip) of the whole file.
- The device checks the CRC and then **validates the file** (`game-format.md` §3) before saving. An invalid file is never stored.
- Error codes: `full` (50 games stored), `crc`, `invalid`, `version` (format or template too new), `busy`.

## 3. On the device while receiving
- On `put`, the device switches to the **"מקבל משחק…" screen** (Biti waiting) and stays on it until `saved` or an error.
- **The save happens only while that still screen is showing.** This avoids the screen glitch that flash writes can cause on RGB screens. Whether to save to flash or to the SD card is decided by the Day-1 test.
- After `saved`: "קיבלתי!" with the check icon for 2 seconds, then the new game opens in "My games". (No emoji on the device: it has no emoji font.)

## 4. Open points for Day 1
- Is the board's USB port native USB (CDC) or a USB-to-serial chip? This changes only the port setup, not the messages.
- The time a 16 KB file takes in practice (target: under 2 seconds).
- Browsers without Web Serial (Safari, Firefox): a download + USB-drive fallback is **on hold until the screen arrives** (decided).
