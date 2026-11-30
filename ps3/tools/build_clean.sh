#!/usr/bin/env bash
set -e
cd /mnt/f/OpenTESArena-PS3/ps3
export PS3DEV=/usr/local/ps3dev
export PSL1GHT=$PS3DEV
export PATH=$PATH:$PS3DEV/bin:$PS3DEV/ppu/bin:$PS3DEV/spu/bin:$PSL1GHT/bin
E=../juego-original
FL="-std=gnu++20 -fpermissive -D_GNU_SOURCE -DNDEBUG -D__PS3__ -mcpu=cell -O1 -w -c -include compat/ps3_compat.h"
INC="-Icompat/components -Icompat -Icompat/Jolt -I$E -I$E/OpenTESArena/src -I$E/OpenTESArena/src/Rendering -I$E/OpenTESArena/src/Audio -I$E/OpenTESArena/src/Collision -I$E/components -I$E/components/utilities -I$PS3DEV/portlibs/ppu/include/SDL2 -I$PS3DEV/portlibs/ppu/include -I$PS3DEV/ppu/include"
mkdir -p obj_clean
# Temporarily replace debug header (relative includes bypass -I)
cp $E/components/debug/Debug.h $E/components/debug/Debug.h.ps3bak
cp compat/components/debug/Debug.h $E/components/debug/Debug.h
trap 'cp $E/components/debug/Debug.h.ps3bak $E/components/debug/Debug.h 2>/dev/null || true' EXIT

find $E/OpenTESArena/src -name '*.cpp' \
  ! -path '*/Audio/AudioManager.cpp' \
  ! -path '*/Rendering/SoftwareRenderer.cpp' \
  ! -path '*/Collision/PhysicsContactListener.cpp' \
  ! -path '*/Main.cpp' \
  ! -path '*/components/utilities/HexPrinter.cpp' \
  | sort > obj_clean/list.txt
find $E/components -name '*.cpp' ! -path '*/debug/*' >> obj_clean/list.txt
echo compat/AudioManager_ps3.cpp >> obj_clean/list.txt
echo compat/PhysicsContactListener_ps3.cpp >> obj_clean/list.txt
echo compat/HexPrinter_ps3.cpp >> obj_clean/list.txt
echo compat/SoftwareRenderer.cpp >> obj_clean/list.txt
echo compat/Debug.cpp >> obj_clean/list.txt
echo compat/ps3_stubs.cpp >> obj_clean/list.txt
echo source/main.cpp >> obj_clean/list.txt
echo source/screen.cpp >> obj_clean/list.txt
echo "SOURCES=$(wc -l < obj_clean/list.txt)"
N=0; FAIL=0
while IFS= read -r f; do
  n=$(echo "$f" | sed 's|[/.]|_|g').o
  if [ ! -f "obj_clean/$n" ]; then
    if ! ppu-g++ $FL $INC "$f" -o "obj_clean/$n" 2>"obj_clean/$n.log"; then
      echo "FAIL $f"
      tail -5 "obj_clean/$n.log" | sed 's/^/  /'
      FAIL=$((FAIL+1))
    fi
  fi
  N=$((N+1))
done < obj_clean/list.txt
echo "COMPILED=$N FAIL=$FAIL OBJS=$(ls obj_clean/*.o 2>/dev/null|wc -l)"
if [ "$FAIL" -eq 0 ]; then
  LIBS="-lSDL2main -lSDL2 -lrsx -lgcm_sys -lio -laudio -lsysutil -lsysmodule -lrt -llv2 -lm"
  ppu-g++ -mcpu=cell -Wl,--wrap=gcmSetWaitFlip obj_clean/*.o -L$PS3DEV/portlibs/ppu/lib -L$PS3DEV/ppu/lib -L$PS3DEV/psl1ght/ppu/lib $LIBS -o obj_clean/full.elf > obj_clean/link.log 2>&1 || true
  grep -o "undefined reference to \`[^']*'" obj_clean/link.log | sed "s/.*\`//; s/'$//" | c++filt | sort -u > obj_clean/undef.txt
  echo "UNDEF=$(wc -l < obj_clean/undef.txt)"
  head -40 obj_clean/undef.txt
fi
