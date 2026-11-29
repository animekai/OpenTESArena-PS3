#include <memory>
#include <string>
#include <cstdio>
#include "Game/Game.h"
#include "ps3_log.h"
#ifndef OPENTESARENA_PKG_NAME
#define OPENTESARENA_PKG_NAME "OpenTESArena_PS3_dev"
#endif
int main(int argc, char *argv[])
{
    (void)argc; (void)argv;
    setvbuf(stdout, nullptr, _IONBF, 0);
    ps3_log_init();
    ps3_log_printf("Iniciando %s (full engine)", OPENTESARENA_PKG_NAME);
    try {
        std::unique_ptr<Game> game = std::make_unique<Game>();
        ps3_log_printf("Game creado");
        if (!game->init()) {
            ps3_log_error("Game::init fallo");
            ps3_log_close();
            return 1;
        }
        ps3_log_printf("Game::init OK, entrando loop");
        game->loop();
    } catch (const std::exception &e) {
        ps3_log_error("Exception: %s", e.what());
        ps3_log_close();
        return 1;
    } catch (...) {
        ps3_log_error("Exception desconocida");
        ps3_log_close();
        return 1;
    }
    ps3_log_close();
    return 0;
}
