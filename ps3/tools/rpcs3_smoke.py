#!/usr/bin/env python3
import argparse
import os
import shutil
import subprocess
import time
from pathlib import Path

RPCS3 = Path("/mnt/c/Users/Julio/Downloads/PS3/rpcs3/rpcs3.exe")
RPCS3_DIR = RPCS3.parent
DEV_HDD0 = RPCS3_DIR / "dev_hdd0"
LOG_CANDIDATES = [
    DEV_HDD0 / "opentesarena_ps3.log",
    DEV_HDD0 / "tmp" / "opentesarena_ps3.log",
    DEV_HDD0 / "game" / "ARENA0001" / "USRDIR" / "opentesarena_ps3.log",
    DEV_HDD0 / "opentesarena.log",
]
TTY = RPCS3_DIR / "log" / "TTY.log"
RPCS3_LOG = RPCS3_DIR / "log" / "RPCS3.log"
CACHE = RPCS3_DIR / "cache"


def win_path(p: Path) -> str:
    s = str(p)
    if s.startswith("/mnt/c/"):
        return "C:\\" + s[len("/mnt/c/"):].replace("/", "\\")
    return s


def kill_rpcs3():
    subprocess.run([
        "/mnt/c/Windows/System32/WindowsPowerShell/v1.0/powershell.exe",
        "-NoProfile", "-Command",
        "Get-Process rpcs3 -ErrorAction SilentlyContinue | Stop-Process -Force",
    ], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)


def collect():
    print("===TTY===")
    if TTY.exists():
        print("\n".join(TTY.read_text(errors="ignore").splitlines()[-80:]))
    else:
        print("(no tty)")
    print("===OPENTESARENA_LOG===")
    found = False
    for p in LOG_CANDIDATES:
        if p.exists():
            found = True
            print(f"--- {p} ---")
            print("\n".join(p.read_text(errors="ignore").splitlines()[-120:]))
    if not found:
        print("(no opentesarena log)")
    print("===RPCS3_LOG===")
    if RPCS3_LOG.exists():
        print("\n".join(RPCS3_LOG.read_text(errors="ignore").splitlines()[-40:]))
    else:
        print("(no rpcs3 log)")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("self_path")
    ap.add_argument("--seconds", type=int, default=300)
    ap.add_argument("--clean-cache", action="store_true",
                    help="borra las cachés PPU generadas por este harness al terminar")
    args = ap.parse_args()
    src = Path(args.self_path).resolve()
    dst = RPCS3_DIR / "OpenTESArena_PS3_test.fake.self"
    shutil.copy2(src, dst)
    for p in [TTY, *LOG_CANDIDATES]:
        try:
            p.unlink()
        except FileNotFoundError:
            pass
    (DEV_HDD0 / "tmp").mkdir(parents=True, exist_ok=True)
    kill_rpcs3()
    time.sleep(1)
    proc = subprocess.Popen([str(RPCS3), "--no-gui", win_path(dst)],
                            stdout=open("/tmp/rpcs3_smoke.out", "wb"),
                            stderr=subprocess.STDOUT)
    print(f"[RPCS3] pid={proc.pid} sleep={args.seconds}s self={src.name}")
    time.sleep(args.seconds)
    kill_rpcs3()
    time.sleep(2)
    collect()
    if args.clean_cache:
        removed = 0
        for p in CACHE.glob("ppu-*-OpenTESArena_PS3_test.fake.self"):
            shutil.rmtree(p, ignore_errors=True)
            removed += 1
        print(f"[CACHE] borradas {removed} cachés PPU de OpenTESArena")


if __name__ == "__main__":
    main()
