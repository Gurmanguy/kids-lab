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
| `{"t":"hello"}` | `{"t":"hello","device":"waveshare-s3-lcd5-800x480","profile":1,"fw":"player-1","formats":[1],"templates":{"snake":1,"whack":1},"games":3,"free":47,"sd":true}` |
| `{"t":"list"}` | `{"t":"list","games":[{"id":"g-demo01","title":"הנחש המהיר","template":"snake"}]}` |
| `{"t":"put","id":"g-demo01","size":812,"crc":3735928559}` | `{"t":"ready"}` or `{"t":"err","code":"full"}` |
| `{"t":"chunk","i":0,"data":"<base64, up to 512 bytes of the file>"}` | `{"t":"ack","i":0}` |
| `{"t":"done","id":"g-demo01"}` | `{"t":"saved","id":"g-demo01","updated":false,"games":3}` (`updated`: a game with this id was replaced) or `{"t":"err","code":"crc"/"invalid"/"version"}` |
| `{"t":"sim","id":"g-demo01","inputs":"..r.u","every":25}` (tests only) | `{"t":"simr","hashes":[...],"score":5,"key":"..."}`: runs the stored game with one input per step (Snake `u d l r .`, Whack `a`–`l` = hole 0–11 or `.`) and returns the FNV-1a of the state key every `every` steps (the parity test) |
| `{"t":"delete","id":"g-demo01"}` | `{"t":"deleted","id":"g-demo01"}` |

- `crc` is CRC-32 (the same as zip) of the whole file.
- The device checks the CRC and then **validates the file** (`game-format.md` §3) before saving. An invalid file is never stored.
- Error codes: `full` (50 games stored), `crc`, `invalid`, `version` (format or template too new), `busy`.

## 3. On the device while receiving
- On `put`, the device switches to the **"מקבל משחק…" screen** (Biti waiting) and stays on it until `saved` or an error.
- **The save happens only while that still screen is showing.** This avoids the screen glitch that flash writes can cause on RGB screens. **Decided on Day 1: save to the microSD card.** Writing to internal flash makes the whole screen flicker.
- After `saved`: "קיבלתי!" with the check icon for 2 seconds, then the new game opens in "My games". (No emoji on the device: it has no emoji font.)

## 4. Open points for Day 1
- ✓ Native USB (Serial/JTAG, VID 303A PID 1001). Opening the port can reboot the board: wait ~2 s, then send `hello` (retry until it answers).
- ✓ 16 KB takes about 0.2 s (Day 1).
- Browsers without Web Serial (Safari, Firefox): a download + USB-drive fallback is **on hold until the screen arrives** (decided).

## 5. Implemented (player-1)
- Device: `device/player/proto.h`. Platform: `serOpen`, `serHello`, `sendReal` in `platform/index.html` (Chrome and Edge, Web Serial).
- The board may reboot when the port opens: the platform sends `hello` every 0.5 s for up to 7 s.
- A chunk retry (the same `i` again) is acknowledged again. No chunk for 6 s cancels the receive ("המשחק לא הגיע").
- Tested: `tools/device_test.py` sends every mission of both projects 20 times in a row.
