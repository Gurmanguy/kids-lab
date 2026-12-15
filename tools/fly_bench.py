"""Asks the screen to fly the first bird game by itself for 10 s and prints its frame times. Usage: python tools/fly_bench.py [COM3]"""
import json, sys, time, serial
s = serial.Serial(sys.argv[1] if len(sys.argv) > 1 else "COM3", 115200, timeout=0.2)
def wait(kind, t):
    end, b = time.time() + t, b""
    while time.time() < end:
        b += s.read(4096)
        while b"\n" in b:
            l, b = b.split(b"\n", 1); l = l.strip()
            if l.startswith(b"{"):
                m = json.loads(l)
                if m.get("t") in kind: return m
    return None
for _ in range(20):
    s.write(b'{"t":"hello"}\n')
    if wait(("hello",), 0.6): break
s.write(b'{"t":"bench"}\n'); print(wait(("benching", "err"), 3)); print(wait(("bench",), 15))
