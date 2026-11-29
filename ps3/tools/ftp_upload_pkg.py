#!/usr/bin/env python3
import ftplib
import os
import sys


def list_pkgs(ftp):
    try:
        names = ftp.nlst()
    except Exception:
        names = []
        try:
            ftp.retrlines("LIST", names.append)
        except Exception:
            return []
        parsed = []
        for line in names:
            parts = line.split(None, 8)
            if len(parts) >= 9:
                parsed.append(parts[-1])
            else:
                parsed.append(line)
        names = parsed
    return [os.path.basename(n) for n in names if str(n).lower().endswith(".pkg")]


def main():
    if len(sys.argv) < 7 or len(sys.argv) > 8:
        print("[FTP] Uso: ftp_upload_pkg.py <pkg> <name> <host> <port> <dest_dir> <log_path> [--all]")
        return 2
    pkg, name, host, port, dest, log = sys.argv[1:7]
    delete_all = len(sys.argv) == 8 and sys.argv[7] == "--all"
    prefix = "OpenTESArena_PS3_"
    if not os.path.isfile(pkg):
        print("[FTP] ERROR: no existe", pkg)
        return 2
    try:
        ftp = ftplib.FTP()
        ftp.connect(host, int(port), timeout=8)
        ftp.login("anonymous", "anonymous")

        log_deleted = False
        for target in (log, os.path.basename(log)):
            try:
                ftp.delete(target)
                print("[FTP] Log anterior borrado:", log)
                log_deleted = True
                break
            except Exception:
                pass
        if not log_deleted:
            try:
                ftp.cwd("/dev_hdd0")
                ftp.delete(os.path.basename(log))
                print("[FTP] Log anterior borrado:", log)
                log_deleted = True
            except Exception as e:
                print("[FTP] No se pudo borrar log (normal si no existe):", e)

        ftp.cwd(dest)
        remote_pkgs = [n for n in list_pkgs(ftp) if n != name]
        if delete_all:
            old = remote_pkgs
            if old:
                print("[FTP] --all: se borrarán TODOS los PKGs del directorio:", ", ".join(old))
        else:
            old = [n for n in remote_pkgs if n.startswith(prefix)]
            if old:
                print("[FTP] PKGs anteriores de este proyecto:", ", ".join(old))
            else:
                print("[FTP] Sin PKGs anteriores de este proyecto")

        for o in old:
            try:
                ftp.delete(o)
                print("[FTP] PKG eliminado:", o)
            except Exception as e:
                print("[FTP] Aviso al eliminar", o, e)

        with open(pkg, "rb") as f:
            ftp.storbinary("STOR " + name, f)
        print("[FTP] OK subido:", dest + "/" + name)

        remote = list_pkgs(ftp)
        if name not in remote:
            raise RuntimeError("No se confirmó el archivo subido en el directorio remoto")
        print("[FTP] Confirmado en remoto:", name)

        ftp.quit()
        return 0
    except Exception as e:
        print("[FTP] ERROR:", e)
        return 2


if __name__ == "__main__":
    raise SystemExit(main())
