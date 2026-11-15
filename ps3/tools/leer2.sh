#!/bin/sh
cd /mnt/f/OpenTESArena-PS3/ps3
E=../juego-original/OpenTESArena/src
sec() { echo "##### $1"; }
{
sec "tamano de los archivos dificiles"; wc -l $E/Player/Player.cpp $E/Entities/EntityChunkManager.cpp $E/Game/Game.cpp $E/Game/GameState.cpp $E/Main.cpp $E/Audio/AudioManager.cpp $E/Collision/*.cpp | sed "s|$E/||"
sec "includes de Jolt"; grep -rhoE '#include "Jolt/[^"]+"' $E | sort | uniq -c | sort -rn
sec "identificadores JPH usados"; grep -rhoE 'JPH::[A-Za-z0-9_]+(::[A-Za-z0-9_]+)?' $E --include=*.cpp --include=*.h | sort | uniq -c | sort -rn | head -150
sec "metodos llamados sobre objetos de fisica"; grep -rhoE '(bodyInterface|physicsSystem|physicsCharacterVirtual|physicsCharacter|characterBody|capsule|compoundShape)(\.|->)[A-Za-z0-9_]+\(' $E --include=*.cpp | sort | uniq -c | sort -rn | head -60
sec "Main.cpp completo"; cat $E/Main.cpp
sec "Window.h"; grep -v '^[[:space:]]*//' $E/Rendering/Window.h | grep -v '^[[:space:]]*$' | head -70
sec "SDL usado por archivo"; for f in Rendering/Window.cpp Rendering/Renderer.cpp Rendering/Sdl2DSoft3DRenderBackend.cpp Rendering/SdlUiRenderer.cpp Input/InputManager.cpp Game/Game.cpp Utilities/Platform.cpp; do echo "== $f"; grep -oE 'SDL_[A-Za-z0-9_]+' $E/$f | sort | uniq -c | sort -rn | head -20; done
sec "presentacion en el backend 3D"; grep -n -B3 -A5 'SDL_RenderPresent\|SDL_RenderCopy' $E/Rendering/Sdl2DSoft3DRenderBackend.cpp | head -60
sec "Game.cpp: lineas de fisica y bucle"; grep -n 'hysics\|JPH\|Jolt' $E/Game/Game.cpp | head -90
sec "Game.cpp: funciones"; grep -nE '^[A-Za-z].*Game::[A-Za-z0-9_]+\(' $E/Game/Game.cpp
sec "GameState::tickCollision"; n=$(grep -n 'void GameState::tickCollision' $E/Game/GameState.cpp | cut -d: -f1); [ -n "$n" ] && sed -n "${n},$((n+45))p" $E/Game/GameState.cpp
sec "Player.cpp: personaje fisico"; grep -n 'physicsCharacter' $E/Player/Player.cpp | head -60
sec "PlayerLogic.cpp: fisica"; grep -n 'hysics\|JPH' $E/Player/PlayerLogic.cpp
sec "Physics:: y collisionChunkManager fuera de Collision"; grep -rn 'Physics::\|collisionChunkManager\.' $E --include=*.cpp | grep -v '/Collision/' | sed "s|$E/||" | head -40
sec "InputManager: eventos SDL"; grep -n 'SDL_' $E/Input/InputManager.cpp | head -40
} > informe_leer2.txt
wc -l informe_leer2.txt
