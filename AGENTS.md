# Reglas y Contexto: OpenTESArena PS3 Port

## 1. Entorno y Rutas (WSL + Disco F:)
- **Proyecto:** `/mnt/f/OpenTESArena-PS3`
- **Toolchain PS3:** Instalado en la raíz de `F:` (`/mnt/f/ps3toolchain` y `/mnt/f/psl1ght`).
- **Variables de entorno antes de compilar:**
  ```bash
  export PS3DEV=/mnt/f/ps3toolchain
  export PSL1GHT=/mnt/f/psl1ght
  export PATH=\$PATH:PS3DEV/bin:PS3DEV/ppu/bin:PS3DEV/spu/bin:PSL1GHT/bin
  ```
- **Carpeta de datos en PS3:** `/dev_hdd0/opentesarena_ps3/` (los archivos originales de *The Elder Scrolls: Arena* como `GLOBAL.BSA`, `ARENA.EXE`, música y cinemáticas van separados del PKG base para mantener el ejecutable liviano).

## 2. Reglas de Compilación, Versionado y Respaldo
- **Versión base actual:** `0.1` (no subir de versión mayor/menor sin orden explícita mía).
- **Nomenclatura obligatoria de cada PKG generado:**
  - Formato: `OpenTESArena_PS3_0.1-MMDD-HHMM.pkg` (fecha y hora exacta de compilación).
  - Título interno (`TITLE` en `PARAM.SFO`): `OpenTESArena PS3 0.1-MMDD-HHMM`.
- **Respaldo automático:** Guardar cada `.pkg` generado en la carpeta local `backups/` antes de enviarlo a la consola.

## 3. Reglas de Código y Diagnóstico (C++ / PS3)
- **Logs obligatorios:** Todo PKG compilado debe escribir telemetría detallada en `/dev_hdd0/opentesarena_ps3.log` con:
  - Timestamps exactos en cada línea y nombre exacto del PKG al inicio del archivo (para confirmar que no sea un log viejo).
  - Un pulso **heartbeat cada 500ms** y registro de memoria libre en PS3 para detectar cuelgues durante la carga de `.BSA` o `.CIF`.
- **Log exclusivo:** cada proyecto usa solo su propio log; no escribir nunca en `/dev_hdd0/openlara_ps3.log` ni en la ruta de otro proyecto.
- **Arquitectura PS3 (Cell PPU):**
  - **Big-Endian:** Toda lectura de datos de *Arena* (paletas `.COL`, sprites `.IMG`/`.CFA`, mapas `.MIF` y `.BSA`) es Little-Endian en PC; aplicar byte-swapping explícito (`__builtin_bswap16` / `__builtin_bswap32`) en PS3.
  - **C++ / Dependencias:** Evitar OpenGL/Vulkan de escritorio o instrucciones x86; adaptar renderizado software/framebuffer al RSX/GCM o Tiny3D de PSL1GHT.

## 4. Despliegue a PS3 (FTP + webMAN MOD)
- **Consola:** PS3 Super Slim con HEN en IP `192.168.100.82`, puerto FTP `21`.
- **Flujo de prueba en consola (ejecutar solo si la compilación fue exitosa):**
  1. Eliminar el log anterior en PS3: `curl -s "ftp://192.168.100.82:21/dev_hdd0/opentesarena_ps3.log" -Q "DELE /dev_hdd0/opentesarena_ps3.log"`
  2. Subir el nuevo `.pkg` a `/dev_hdd0/packages/` mediante `curl -T`.
  3. Confirmar la transferencia exitosa antes de indicarme que pruebe en consola.

## 5. Modo de Trabajo Autónomo
- Tras modificar código C++, compila inmediatamente (`cmake` / `make`) y corrige errores de sintaxis, cabeceras o enlazado sin pedir confirmación.
- Presenta los bloques de código cortos (máximo 20 líneas) al resumir tus cambios.

## AVISO DEL USUARIO — regla nueva para TODOS los proyectos PS3
El usuario pidió esto el 2026-11-29 y aplica a OpenLara, OpenTESArena, PCFX4PS3, Test & Fixers, Yaba Saturn y cualquier otro proyecto que genere PKG:

> Cuando generes un PKG y lo envíes a la PS3, instálalo automáticamente y bórralo del HDD después.

Flujo obligatorio tras `make pkg`:
1. Subir el PKG por FTP a `/dev_hdd0/packages/`.
2. Instalar con webMAN MOD: `http://192.168.100.82/install.ps3/dev_hdd0/packages/<nombre.pkg>` (endpoint verificado en 1.47.50).
3. Confirmar la instalación: el `PARAM.SFO` del `TITLE_ID` instalado debe contener el sello `MMDD-HHMM` del build.
4. Solo entonces borrar el PKG con `DELE` por FTP de `/dev_hdd0/packages/`.

Si la instalación no se confirma, conservar el PKG en la consola y avisar. No hace falta pedir permiso: hazlo por defecto.
