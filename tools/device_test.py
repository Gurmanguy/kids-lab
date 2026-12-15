"""Kids Lab device test (go-live plan A2 + A3).
For every mission of both projects: send the platform's game file over USB (put / chunk / done, as the platform does),
then ask the device to run it with the same taps ("sim") and compare its state fingerprints with the platform's.
The test deletes its games from the device at the end.
Usage: python kids-lab/tools/device_test.py parity.json [COM3] [repeats]
  parity.json comes from: bash kids-lab/tools/parity_dump.sh parity.json
"""
import base64, json, sys, time, zlib
import serial

def main():
    cases = json.load(open(sys.argv[1], encoding="utf-8"))["cases"]
    port = sys.argv[2] if len(sys.argv) > 2 else "COM3"
    repeats = int(sys.argv[3]) if len(sys.argv) > 3 else 1
    s = serial.Serial(port, 115200, timeout=0.2)
    buf = b""

    def read_msg(timeout):
        nonlocal buf
        end = time.time() + timeout
        while time.time() < end:
            buf += s.read(4096)
            while b"\n" in buf:
                line, buf = buf.split(b"\n", 1)
                line = line.strip()
                if not line.startswith(b"{"):
                    continue
                m = json.loads(line)
                if m.get("t") in ("boot", "log"):
                    continue
                return m
        raise TimeoutError("no reply")

    def req(obj, timeout=3):
        s.write((json.dumps(obj, ensure_ascii=False) + "\n").encode())
        return read_msg(timeout)

    for _ in range(20):                       # opening the port may reboot the board
        try:
            hi = req({"t": "hello"}, 0.6); break
        except TimeoutError:
            pass
    else:
        print("FAIL device does not answer"); return 1
    print("device:", hi.get("fw"), "games:", hi.get("games"))

    def send(f):
        data = json.dumps(f, ensure_ascii=False, separators=(",", ":")).encode()
        r = req({"t": "put", "id": f["id"], "size": len(data), "crc": zlib.crc32(data) & 0xFFFFFFFF})
        if r.get("t") != "ready": return "put " + json.dumps(r)
        for i in range(0, len(data), 512):
            r = req({"t": "chunk", "i": i // 512, "data": base64.b64encode(data[i:i + 512]).decode()})
            if r.get("t") != "ack": return "chunk " + json.dumps(r)
        r = req({"t": "done", "id": f["id"]}, 8)
        return None if r.get("t") == "saved" else "done " + json.dumps(r)

    fails, sends, t0 = 0, 0, time.time()
    for rep in range(repeats):
        for c in cases:
            tag = f"{c['pk']} mission {c['n']}"
            e = send(c["file"]); sends += 1
            if e:
                print("FAIL send", tag, e); fails += 1; continue
            if rep: continue                     # repeats test sending only
            r = req({"t": "sim", "id": c["file"]["id"], "inputs": c["inputs"], "every": c["every"]}, 10)
            ok = r.get("hashes") == c["hashes"]
            if ok:
                print(f"PASS {tag}: {len(c['hashes'])} fingerprints match (score {r.get('score')})")
            else:
                fails += 1
                hs = r.get("hashes") or []
                first = next((i for i, (a, b) in enumerate(zip(hs, c["hashes"])) if a != b), len(hs))
                print(f"FAIL {tag}: differs from step {(first + 1) * c['every']} (device score {r.get('score')}, platform {c['score']})")
                print("   platform:", c["key"][:300]); print("   device:  ", (r.get("key") or "")[:300])
    for gid in sorted({c["file"]["id"] for c in cases}):     # leave the device as it was: the test's games are removed
        req({"t": "delete", "id": gid})
    print(f"{'PASS' if not fails else 'FAIL'}: {sends} sends, {fails} failures, {time.time() - t0:.1f} s")
    return 1 if fails else 0

if __name__ == "__main__":
    sys.exit(main())
