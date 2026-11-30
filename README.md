# OpenTESArena PS3

<p align="center">
  <img width="720" alt="OpenTESArena PS3 - Main Menu visible en RPCS3" src="https://github.com/user-attachments/assets/be66f3a0-d8c7-4f8f-bdb5-d648caa5f1d0" />
</p>

<p align="center">
  Port experimental de <b>OpenTESArena</b> a <b>PlayStation 3</b> con PSL1GHT + SDL2.
  <br/>
  <sub>Estado actual: motor completo arrancando y MainMenu visible en RPCS3.</sub>
</p>

---

## 🎯 Objetivo

Hacer correr **[OpenTESArena](https://github.com/afritz1/OpenTESArena)**, un motor open source para *The Elder Scrolls: Arena* (1994), de forma nativa en PS3 con firmware personalizado.

> ⚠️ **Proyecto en desarrollo activo.** Todavía no es jugable completo, pero ya hay hitos reales del motor corriendo en emulador.

## ✅ Hito actual

- El motor completo compila/enlaza (297 fuentes) y genera `.fake.self`.
- RPCS3 llega al loop del juego y muestra el **MainMenu** (espada y textos) con el binario `OpenTESArena_PS3_0.1-1129-NOWAITFLIP.fake.self`, respaldado en `backups/stable-nowaitflip/` (MD5 `ab26a77b6f230579aad42c6bcf158dec`).
- El log PS3 escribe telemetría en `/dev_hdd0/opentesarena_ps3.log` con timestamps, heartbeat 500ms, memoria y trazas `Loop:` / `phase NN`.
- La cinemática FLC y la decodificación COL/IMG están implementadas.

> ⚠️ **Limitación conocida:** ese binario alcanza `phase 63 present-ok` (~4 s) y luego se detiene: la cola de flips de SDL/RSX se llena. Por eso todavía no hay navegación sostenida. Los PKG enviados a PS3 real son diagnósticos; ninguno ha sido validado como jugable.

### Resultados de la sesión de diagnóstico (30 nov)

| Variante | Resultado en RPCS3 |
|---|---|
| `NOWAITFLIP` (binario de las 20:54) | ✅ Menú visible, heartbeats y frames hasta 63 |
| Recompilación de `Game.cpp` / renderer | ❌ Cuelga tras `Game::init OK` (`prepareStartupContext` / `handleContextChanges`) |
| Trazas en `UiManager::beginContext` / `MainMenuUI::create` (`UIMGR`, `MMTRACE`) | ✅ Ambas callbacks terminan; el cuelga real está en `SDL_RenderPresent()`, no en la lógica del menú |
| `gcmSetWaitFlip` real (`WAITREAL`) | ❌ `gcmGetFlipStatus()` nunca baja en RPCS3: SDL queda en busy-wait con CPU al 100 % |
| `gcmSetWaitFlip` real + `gcmGetFlipStatus()` falsificado (`ASYNC`) | ❌ Mismo cuelga en `phase 63 present-begin` |
| `gcmSetFlipImmediate` (`FLIIMM`, `FLIIMM2`) | ❌ Se corta en el frame 1–2 durante `SdlUiRenderer::draw` |
| No-op + limitar presentación a 30 Hz (`THROTTLE`) | ❌ Solo retrasa el cuelga: 4 s → 5,7 s, siempre en el frame 64 |
| `gcmSetFlipStatus()` sin wait (`DRAIN`) | ❌ Idéntico límite en el frame 64 |
| `gcmResetFlipStatus()` en init o en el wrapper | ❌ Rompe el arranque |
| Builds limpios (`obj_clean`) | ❌ Cuelgan en constructores estáticos antes de `main()` |
| VSync `Auto` en RPCS3 | ❌ No cambia el límite del frame 63 |

**Desensamblado de `libSDL2.a` (`SDL_PSL1GHTrender.o`):** `PSL1GHT_RenderPresent()` ejecuta `gcmSetFlip → rsxFlushBuffer → gcmSetWaitFlip → while (gcmGetFlipStatus() != 0) usleep(200) → gcmResetFlipStatus`. El no-op evita el spin de SDL, pero RPCS3 nunca retira los flips y la cola (~64 entradas) se llena; el wait real retira los flips pero bloquea el hilo PPU. Ninguna combinación probada mantiene el loop más allá del frame 64.

Conclusión: el único binario validado en emulador sigue siendo el respaldo `NOWAITFLIP`. A petición explícita se generaron PKG de diagnóstico para PS3 real:

| PKG | Resultado |
|---|---|
| `OpenTESArena_PS3_0.1-1130-0727.pkg` | ❌ EBOOT `.fake.self`: error `829-53-0` / `80029530` |
| `OpenTESArena_PS3_0.1-1130-0751.pkg` | ⚠️ EBOOT `make_self_npdrm` instalado, pero pantalla negra: faltaban los datos de Arena |
| `OpenTESArena_PS3_0.1-1130-0818.pkg` | 🟡 PKG de datos/extras preparado y respaldado; pendiente de instalación tras reiniciar la consola |

En todos los casos el PKG se borró de `/dev_hdd0/packages/` después de confirmar la instalación. El PKG de extras incluye el EBOOT npdrm, `options/options-default.txt`, `data/` y `ARENA/` con `ACD.EXE`, `GLOBAL.BSA`, `.DAT`, `.COL`, `.CEL`, `.MNU`, `.LGT`, `.RCI`, `.FLC`, `.65`, `.TXT`, `TITLE.IMG` y los `.MIF` sueltos; excluye PDFs, instaladores y `webcache.zip`. Se regenera con `ps3/tools/build_extras_pkg.sh`.

## 🗺️ Avance

| Etapa | Descripción | Estado |
|:---:|---|:---:|
| 0 | Toolchain PSL1GHT en WSL, Hello World y pruebas gráficas en RPCS3 | ✅ Hecho |
| 1 | Carga de clases base del motor (VFS, BSA, IMG, COL) y pantalla de título | ✅ Hecho |
| 2 | Motor completo compilando/enlazando y loop estable en RPCS3 | ✅ Hecho |
| 3 | Cinemática FLC + MainMenu visibles en RPCS3 | ✅ Hecho |
| 4 | Input de mando, audio y navegación real de menús | 🚧 Input confirmado; navegación bloqueada por el cuelga del frame 63 |
| 5 | Física/jugabilidad adaptada a PS3 (sin Jolt completo) | ⏳ Pendiente |
| 6 | Empaquetado `.pkg` y pruebas en PS3 real | 🚧 PKG de diagnóstico instalado; datos agregados, prueba pendiente |

## 🧠 Hallazgos técnicos

- **Big-endian PPU:** los datos de Arena son mayormente little-endian; se usan helpers `Bytes::getLE*` y byte-swaps donde aplica.
- **SDL2/PS3 render target:** `SDL_TEXTUREACCESS_TARGET` puede salir negro; en PS3 se renderiza directo al framebuffer.
- **Logging PS3:** evitar `static` en headers para estado de log; usar singleton compartido entre unidades de traducción.
- **C++/toolchain:** compilación con `ppu-g++` y flags de compatibilidad; `std::thread`/partes de libstdc++ no son confiables en este entorno, por eso hay shims en `ps3/compat/`.
- **RPCS3:** arrancar con `.fake.self`; el `.elf` crudo no es la ruta correcta.
- **RSX/GCM:** `gcmResetFlipStatus()` (en init del renderer o en un wrapper de `gcmSetWaitFlip`) impide que el juego entre al loop. Evitarlo en PS3.
- **SDL2/PS3:** `SDL_RenderPresent()` encola `gcmSetFlip()` sin esperar a que retire el flip anterior; la cola se llena cerca del frame 63. Las variantes de wrapper probadas no resolvieron el cuelga sin romper el arranque.

## 📁 Estructura

```text
ps3/
  source/          Código de arranque/port PS3
  compat/          Shims y parches para PSL1GHT/newlib/SDL/toolchain
  tools/           Scripts de build, smoke RPCS3 y deploy
  Makefile         Build principal
juego-original/    Clon de OpenTESArena (no incluido en este repo)
backups/           PKGs generados (local/ignorado según gitignore)
```

## 🛠️ Compilar

### Requisitos

- Linux o WSL
- [ps3toolchain](https://github.com/ps3dev/ps3toolchain) + [PSL1GHT](https://github.com/ps3dev/PSL1GHT)
- SDL2 para PS3 (portlibs)
- Clon de OpenTESArena en `juego-original/`

### Build rápido

```bash
git clone https://github.com/afritz1/OpenTESArena.git juego-original
export PS3DEV=/usr/local/ps3dev
export PSL1GHT=$PS3DEV
cd ps3
make
```

> Dependiendo del script/target usado, la salida puede ser `.self/.fake.self/.pkg`. Para smoke en RPCS3 se usa `ps3/tools/rpcs3_smoke.py`.

## 🎮 Datos del juego

Este repositorio **no incluye** archivos de *The Elder Scrolls: Arena*. Necesitas tu copia legal del juego (por ejemplo GOG) y colocar sus datos en la ruta esperada por el port (en RPCS3: carpeta `dev_hdd0` del emulador; en PS3: `/dev_hdd0/opentesarena_ps3/`).

## 🙌 Créditos

- [OpenTESArena](https://github.com/afritz1/OpenTESArena) por Aaron Fritz y colaboradores (MIT).
- [PSL1GHT](https://github.com/ps3dev/PSL1GHT) y [ps3toolchain](https://github.com/ps3dev/ps3toolchain).
- Desarrollo asistido por **Claude** (Anthropic) y **OpenCode/Big Pickle** para análisis, depuración y port.

---

<sub>*The Elder Scrolls* es marca de Bethesda Softworks. Proyecto de aficionados, sin relación con Bethesda.</sub>
