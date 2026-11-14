#!/bin/sh
cd /mnt/f/OpenTESArena-PS3/ps3
PS3DEV=/usr/local/ps3dev
E=../juego-original
export PATH=$PATH:$PS3DEV/ppu/bin
export FLAGS="-std=gnu++20 -D_GNU_SOURCE -DNDEBUG -mcpu=cell -fsyntax-only -w"
export INC="-I$E -I$E/OpenTESArena/src -I$E/OpenTESArena/src/Rendering -Icompat -include ps3_compat.h -I$PS3DEV/portlibs/ppu/include/SDL2 -I$PS3DEV/portlibs/ppu/include -I$PS3DEV/ppu/include"
mkdir -p mapa; rm -f mapa/*.log mapa/resultado.txt
find $E/OpenTESArena/src -name '*.cpp' | grep -v 'Rendering/SoftwareRenderer.cpp' | grep -v 'VulkanRenderBackend' | sort > mapa/archivos.txt
xargs -P 4 -I{} sh -c 'f="{}"; n=$(echo "$f" | sed "s|.*/src/||; s|/|_|g"); if ppu-g++ $FLAGS $INC "$f" > "mapa/$n.log" 2>&1; then echo "OK $f"; else echo "FALLA $f"; fi' < mapa/archivos.txt > mapa/resultado.txt
echo "OK: $(grep -c '^OK' mapa/resultado.txt)   FALLA: $(grep -c '^FALLA' mapa/resultado.txt)"
echo "--- errores mas frecuentes ---"
grep -h "error:" mapa/*.log | sed 's/.*error: //' | sort | uniq -c | sort -rn | head -15
echo "--- archivos que fallan ---"
grep '^FALLA' mapa/resultado.txt | sed 's|.*/src/||' | head -45
