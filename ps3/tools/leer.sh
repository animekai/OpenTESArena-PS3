#!/bin/sh
cd /mnt/f/OpenTESArena-PS3/ps3
E=../juego-original/OpenTESArena/src
sec() { echo "##### $1"; }
lim() { grep -v '^[[:space:]]*//' "$1" | grep -v '^[[:space:]]*$' | head -$2; }
{
sec Physics.h; lim $E/Collision/Physics.h 70
sec PhysicsLayer.h; lim $E/Collision/PhysicsLayer.h 40
sec CollisionChunk.h; lim $E/Collision/CollisionChunk.h 50
sec CollisionChunkManager.h; lim $E/Collision/CollisionChunkManager.h 50
sec AudioManager.h; lim $E/Audio/AudioManager.h 70
sec "JPH en cabeceras"; grep -n 'JPH' $E/Player/Player.h $E/Entities/EntityChunkManager.h $E/Entities/EntityInstance.h $E/Game/Game.h $E/Game/GameState.h $E/World/SceneManager.h $E/Combat/CombatLogic.h | sed "s|$E/||" | head -40
sec "Player.cpp"; grep -n 'JPH\|hysics' $E/Player/Player.cpp | head -30
sec "Game, Main y GameState"; grep -n 'JPH\|hysics' $E/Game/Game.cpp $E/Main.cpp $E/Game/GameState.cpp | sed "s|$E/||" | head -30
sec "EntityChunkManager.cpp"; grep -n 'JPH\|hysics' $E/Entities/EntityChunkManager.cpp | head -35
} > informe_leer.txt
wc -l informe_leer.txt
