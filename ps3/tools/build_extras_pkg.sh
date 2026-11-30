#!/usr/bin/env bash
# Genera el PKG "extras" de OpenTESArena PS3: ejecutable npdrm + opciones +
# datos del motor + archivos imprescindibles de Arena, instalables en ARENA0001.
# La nomenclatura y el TITLE siguen la regla OpenTESArena_PS3_0.1-MMDD-HHMM.
set -euo pipefail

PROYECTO="$(cd "$(dirname "$0")/../.." && pwd)"
PS3DIR="$PROYECTO/ps3"
ELF="${1:-$PS3DIR/obj_full/mm.elf}"
STAMP="$(date +%m%d-%H%M)"
NAME="OpenTESArena_PS3_0.1-$STAMP"
CID="UP0001-ARENA0001_00-0000000000000000"
STAGE="${TMPDIR:-/tmp}/opentesarena_extras_$STAMP"
PKG="$PS3DIR/$NAME.pkg"
BACKUP="$PROYECTO/backups/$NAME.pkg"

command -v sfo >/dev/null
command -v pkg >/dev/null
command -v make_self_npdrm >/dev/null
[ -f "$ELF" ] || { echo "No existe ELF: $ELF" >&2; exit 2; }

rm -rf "$STAGE"
mkdir -p "$STAGE/$CID/USRDIR/ARENA" "$STAGE/$CID/USRDIR/options"
ROOT="$STAGE/$CID"
DST="$ROOT/USRDIR/ARENA"
SRC="$PROYECTO/datos/ARENA"

cp "$PS3DIR/pkgfiles/ICON0.PNG" "$PS3DIR/pkgfiles/PIC1.PNG" "$PS3DIR/pkgfiles/SND0.AT3" "$ROOT/"
make_self_npdrm "$ELF" "$ROOT/USRDIR/EBOOT.BIN" "$CID" >/dev/null
cp -a "$PROYECTO/juego-original/data" "$ROOT/USRDIR/data"
cp "$PROYECTO/juego-original/options/options-default.txt" "$ROOT/USRDIR/options/"

# GLOBAL.BSA no contiene estos tipos; el VFS los busca como archivos sueltos.
cp "$SRC/ACD.EXE" "$SRC/GLOBAL.BSA" "$SRC/TITLE.IMG" "$DST/"
shopt -s nullglob
for ext in DAT COL CEL MNU LGT RCI FLC 65 TXT MIF; do
	for f in "$SRC"/*."$ext" "$SRC"/*."${ext,,}"; do
		cp "$f" "$DST/"
	done
done
shopt -u nullglob

cat > "$STAGE/sfo.xml" <<'XML'
<?xml version="1.0" ?>
<sfo>
	<value name="APP_VER" type="string">01.00</value>
	<value name="ATTRIBUTE" type="integer">0</value>
	<value name="BOOTABLE" type="integer">1</value>
	<value name="CATEGORY" type="string">HG</value>
	<value name="LICENSE" type="string">This application was created with the official non-official SDK called psl1ght, for more information visit http://www.psl1ght.com/ . This is in no way associated with Sony Computer Entertainment Inc., please do not contact them for help, they will not be able to provide it.</value>
	<value name="PARENTAL_LEVEL" type="integer">0</value>
	<value name="PS3_SYSTEM_VER" type="string">01.8000</value>
	<value name="RESOLUTION" type="integer">63</value>
	<value name="SOUND_FORMAT" type="integer">279</value>
	<value name="TITLE" type="string">OpenTESArena PS3 0.1</value>
	<value name="TITLE_ID" type="string">ARENA0001</value>
	<value name="VERSION" type="string">01.00</value>
</sfo>
XML
sfo -f "$STAGE/sfo.xml" "$ROOT/PARAM.SFO" --title="OpenTESArena PS3 0.1-$STAMP" --appid=ARENA0001
pkg --contentid="$CID" "$ROOT" "$PKG" >/dev/null
mkdir -p "$(dirname "$BACKUP")"
cp "$PKG" "$BACKUP"

echo "PKG=$NAME.pkg"
echo "TITLE=OpenTESArena PS3 0.1-$STAMP"
echo "SIZE=$(stat -c %s "$PKG")"
echo "ARENA_FILES=$(find "$DST" -maxdepth 1 -type f | wc -l)"
echo "BACKUP=$BACKUP"
