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
- RPCS3 llega al loop estable del juego.
- Se reproduce la cinemática FLC y se muestra el **MainMenu**.
- Se corrigió la pantalla negra en PS3: en SDL2/PS3 se renderiza directo al framebuffer (evitando `SDL_TEXTUREACCESS_TARGET`).
- El log PS3 escribe telemetría en `/dev_hdd0/opentesarena_ps3.log` con timestamps, heartbeat 500ms y memoria.

## 🗺️ Avance

| Etapa | Descripción | Estado |
|:---:|---|:---:|
| 0 | Toolchain PSL1GHT en WSL, Hello World y pruebas gráficas en RPCS3 | ✅ Hecho |
| 1 | Carga de clases base del motor (VFS, BSA, IMG, COL) y pantalla de título | ✅ Hecho |
| 2 | Motor completo compilando/enlazando y loop estable en RPCS3 | ✅ Hecho |
| 3 | Cinemática FLC + MainMenu visibles en RPCS3 | ✅ Hecho |
| 4 | Input de mando, audio y navegación real de menús | 🚧 En progreso |
| 5 | Física/jugabilidad adaptada a PS3 (sin Jolt completo) | ⏳ Pendiente |
| 6 | Empaquetado `.pkg` y pruebas en PS3 real | ⏳ Pendiente |

## 🧠 Hallazgos técnicos

- **Big-endian PPU:** los datos de Arena son mayormente little-endian; se usan helpers `Bytes::getLE*` y byte-swaps donde aplica.
- **SDL2/PS3 render target:** `SDL_TEXTUREACCESS_TARGET` puede salir negro; en PS3 se renderiza directo al framebuffer.
- **Logging PS3:** evitar `static` en headers para estado de log; usar singleton compartido entre unidades de traducción.
- **C++/toolchain:** compilación con `ppu-g++` y flags de compatibilidad; `std::thread`/partes de libstdc++ no son confiables en este entorno, por eso hay shims en `ps3/compat/`.
- **RPCS3:** arrancar con `.fake.self`; el `.elf` crudo no es la ruta correcta.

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
