#include <algorithm>
#include <cstdio>
#include <cstdint>
#include <string>
#include <vector>
#include <SDL.h>
#include "components/vfs/manager.hpp"
#include "Assets/IMGFile.h"
#include "Assets/COLFile.h"
#include "screen.h"
#include "ps3_log.h"

#ifndef OPENTESARENA_PKG_NAME
#define OPENTESARENA_PKG_NAME "OpenTESArena_PS3_dev"
#endif

int main(int argc, char *argv[])
{
    setvbuf(stdout, nullptr, _IONBF, 0);
    ps3_log_init();
    ps3_log_printf("Iniciando %s", OPENTESARENA_PKG_NAME);
    printf("OpenTESArena PS3: TITLE.IMG test\n");

    SDL_Init(SDL_INIT_TIMER);
    ps3_log_printf("SDL_Init(SDL_INIT_TIMER) OK");
    ps3_log_heartbeat("boot");

    if (!screenInit()) {
        printf("screenInit fallo\n");
        ps3_log_error("screenInit fallo");
        ps3_log_close();
        return 1;
    }
    ps3_log_printf("screenInit OK %dx%d", screenWidth(), screenHeight());
    ps3_log_heartbeat("screen");

    VFS::Manager::get().initialize(std::string("/dev_hdd0/ARENA"));
    ps3_log_printf("VFS inicializado en /dev_hdd0/ARENA");
    ps3_log_heartbeat("vfs");

    IMGFile img;
    COLFile col;
    const bool okImg = img.init("TITLE.IMG");
    const bool okCol = col.init("PAL.COL");
    ps3_log_printf("TITLE.IMG=%d PAL.COL=%d", okImg ? 1 : 0, okCol ? 1 : 0);
    if (!okImg || !okCol) {
        printf("Carga IMG/COL fallo\n");
        ps3_log_error("Carga TITLE.IMG/PAL.COL fallo");
        ps3_log_close();
        return 1;
    }

    const int w = img.getWidth();
    const int h = img.getHeight();
    const uint8_t *src = img.getPixels();
    const auto &pal = col.getPalette();
    std::vector<uint32_t> pixels(static_cast<size_t>(w) * h);
    for (int i = 0; i < w * h; i++) {
        const auto &c = pal[src[i]];
        pixels[i] = (0xFFu << 24) | (static_cast<uint32_t>(c.r) << 16) |
                    (static_cast<uint32_t>(c.g) << 8) | static_cast<uint32_t>(c.b);
    }
    ps3_log_printf("Imagen %dx%d lista", w, h);
    printf("Imagen %dx%d lista\n", w, h);
    ps3_log_heartbeat("image");

    for (int frame = 0; ; frame++) {
        ps3_log_heartbeat("render-loop");
        const int sw = screenWidth();
        const int sh = screenHeight();
        uint32_t *dst = screenBackBuffer();
        for (int y = 0; y < sh; y++) {
            const uint32_t *srow = pixels.data() + (y * h / sh) * w;
            uint32_t *drow = dst + y * sw;
            for (int x = 0; x < sw; x++) drow[x] = srow[x * w / sw];
        }
        screenPresent();
        if (frame % 300 == 0) {
            ps3_log_printf("Frame %d TITLE.IMG visible", frame);
            printf("frame %d\n", frame);
        }
    }

    ps3_log_close();
    return 0;
}
