#!/usr/bin/env python3
"""Run RPCS3 and automatically send pad-mapped key presses to the game window."""
import argparse
import shutil
import subprocess
import time
from pathlib import Path

from rpcs3_smoke import (RPCS3, RPCS3_DIR, DEV_HDD0, LOG_CANDIDATES, TTY,
                         win_path, kill_rpcs3, collect)

# SendKeys strings. RPCS3 pad config: H=Cross, J=Circle, N=Start, B=Select,
# Y=Triangle, G=Square, arrows=D-Pad, WASD=left stick.
KEYS = ["h", "j", "n", "b", "y", "g",
        "{LEFT}", "{UP}", "{RIGHT}", "{DOWN}",
        "w", "a", "s", "d"]

PS_TEMPLATE = r'''
param([string]$LogPath, [string]$KeyListPath, [int]$IntervalMs, [int]$HoldMs)
Add-Type -AssemblyName System.Windows.Forms
Add-Type -TypeDefinition @"
using System;
using System.Runtime.InteropServices;
public static class WinFocus {
  [DllImport("user32.dll")] public static extern bool SetForegroundWindow(IntPtr hWnd);
  [DllImport("user32.dll")] public static extern bool ShowWindow(IntPtr hWnd, int nCmdShow);
}
"@
$keys = Get-Content -Raw $KeyListPath | ConvertFrom-Json
$ws = New-Object -ComObject WScript.Shell
$log = New-Object System.Collections.Generic.List[string]
$deadline = (Get-Date).AddMilliseconds($IntervalMs)
while ((Get-Date) -lt $deadline) {
  $p = Get-Process rpcs3 -ErrorAction SilentlyContinue |
       Where-Object { $_.MainWindowHandle -ne 0 } | Select-Object -First 1
  if ($null -ne $p) {
    [void][WinFocus]::ShowWindow($p.MainWindowHandle, 9)
    [void][WinFocus]::SetForegroundWindow($p.MainWindowHandle)
    [void]$ws.AppActivate($p.Id)
    Start-Sleep -Milliseconds 120
  }
  foreach ($k in $keys) {
    try {
      [System.Windows.Forms.SendKeys]::SendWait($k)
      $log.Add((Get-Date -Format 'HH:mm:ss.fff') + " KEY " + $k)
    } catch {
      $log.Add((Get-Date -Format 'HH:mm:ss.fff') + " ERROR " + $k + " " + $_.Exception.Message)
    }
    Start-Sleep -Milliseconds $HoldMs
    if ((Get-Date) -ge $deadline) { break }
  }
}
[System.IO.File]::WriteAllLines($LogPath, $log)
'''


def game_ready() -> bool:
    for p in LOG_CANDIDATES:
        if not p.exists():
            continue
        try:
            text = p.read_text(errors="ignore")
        except OSError:
            continue
        if "entrando while" in text:
            return True
    return False


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("self_path")
    ap.add_argument("--seconds", type=int, default=60)
    ap.add_argument("--ready-timeout", type=int, default=300)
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
                            stdout=open("/tmp/rpcs3_button_probe.out", "wb"),
                            stderr=subprocess.STDOUT)
    print(f"[RPCS3] pid={proc.pid} self={src.name}", flush=True)

    started = time.time()
    ready = False
    while time.time() - started < args.ready_timeout:
        if game_ready():
            ready = True
            break
        time.sleep(2)
    print(f"[RPCS3] ready={ready} after={int(time.time() - started)}s", flush=True)

    if ready:
        # PowerShell needs a Windows-visible path; /tmp/... is not visible from Windows.
        ps_path = RPCS3_DIR / "rpcs3_send_keys.ps1"
        keys_path = RPCS3_DIR / "rpcs3_keys.json"
        ps_path.write_text(PS_TEMPLATE)
        keys_path.write_text(__import__("json").dumps(KEYS))
        # One full pass of the key list per --seconds/15, at ~1s per key.
        interval_ms = args.seconds * 1000
        subprocess.run([
            "/mnt/c/Windows/System32/WindowsPowerShell/v1.0/powershell.exe",
            "-NoProfile", "-ExecutionPolicy", "Bypass", "-File", win_path(ps_path),
            "-LogPath", "C:\\Users\\Julio\\Downloads\\PS3\\rpcs3\\keys_sent.log",
            "-KeyListPath", win_path(keys_path),
            "-IntervalMs", str(interval_ms), "-HoldMs", "100",
        ], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        print(f"[INPUT] sent key list for {args.seconds}s", flush=True)

    kill_rpcs3()
    time.sleep(2)
    collect()


if __name__ == "__main__":
    main()
