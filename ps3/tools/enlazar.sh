#!/bin/sh
cd /mnt/f/OpenTESArena-PS3/ps3
PS3DEV=/usr/local/ps3dev
export PATH=$PATH:$PS3DEV/ppu/bin
E=../juego-original
export FL="-std=gnu++20 -D_GNU_SOURCE -DNDEBUG -mcpu=cell -O1 -w -c"
export INC="-I$E -I$E/OpenTESArena/src -I$E/OpenTESArena/src/Rendering -Icompat -include ps3_compat.h -I$PS3DEV/portlibs/ppu/include/SDL2 -I$PS3DEV/portlibs/ppu/include -I$PS3DEV/ppu/include"
mkdir -p obj
{ grep '^OK' mapa/resultado.txt | cut -d' ' -f2; ls $E/components/vfs/*.cpp $E/components/archives/*.cpp $E/components/utilities/*.cpp; echo compat/Debug.cpp; echo compat/SoftwareRenderer.cpp; echo compat/ps3_stubs.cpp; } | grep -v 'components/debug' > obj/lista.txt
echo "archivos a compilar: $(wc -l < obj/lista.txt)"
xargs -P 4 -I{} sh -c 'f="{}"; n=$(echo "$f" | sed "s|[/.]|_|g"); [ -f "obj/$n.o" ] || ppu-g++ $FL $INC "$f" -o "obj/$n.o" > "obj/$n.log" 2>&1 || echo "NO COMPILA $f"' < obj/lista.txt > obj/nocompila.txt
echo "objetos: $(ls obj/*.o | wc -l)   no compilan: $(wc -l < obj/nocompila.txt)"
grep -h "error:" obj/*.log 2>/dev/null | sed 's/.*error: //' | sort | uniq -c | sort -rn | head -8
LIBS=$(grep '^LIBS' Makefile | head -1 | sed 's/^LIBS *:= *//')
ppu-g++ -mcpu=cell obj/*.o -L$PS3DEV/portlibs/ppu/lib -L$PS3DEV/ppu/lib -L$PS3DEV/psl1ght/ppu/lib $LIBS -o obj/test.elf > obj/link.log 2>&1
grep -o "undefined reference to \`[^']*'" obj/link.log | sed "s/.*\`//; s/'$//" | c++filt | sort -u | grep -v '^main$' | grep -v '^SDL_main' > informe_enlace.txt
echo "##### RESUMEN DEL ENLACE: $(wc -l < informe_enlace.txt) simbolos sin definir"
sed -E 's/^([A-Za-z_0-9]+).*/\1/' informe_enlace.txt | sort | uniq -c | sort -rn | head -25
echo "##### DETALLE (primeros 110)"
head -110 informe_enlace.txt
