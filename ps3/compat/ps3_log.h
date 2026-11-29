#pragma once
#include <cstdio>
#include <cstdarg>
#include <cstdint>
#include <unistd.h>
#include <sys/time.h>
#include <sys/memory.h>
#include <ppu-lv2.h>

#ifndef OPENTESARENA_PKG_NAME
#define OPENTESARENA_PKG_NAME "OpenTESArena_PS3_dev"
#endif

struct Ps3LogState {
    FILE *file = nullptr;
    const char *path = "(none)";
    uint64_t startUs = 0;
    uint64_t lastHeartbeatMs = 0;
};
inline Ps3LogState &ps3_log_state() {
    static Ps3LogState s;
    return s;
}
#define g_ps3LogFile         (ps3_log_state().file)
#define g_ps3LogPath         (ps3_log_state().path)
#define g_ps3LogStartUs      (ps3_log_state().startUs)
#define g_ps3LastHeartbeatMs (ps3_log_state().lastHeartbeatMs)

struct Ps3MemInfo { uint32_t total; uint32_t available; };

inline int ps3_get_user_memory(Ps3MemInfo *info) {
    lv2syscall1(352, (uint64_t)info);
    return_to_user_prog(int);
}

inline void ps3_log_mem(char *buf, size_t size) {
    Ps3MemInfo info = {0, 0};
    const int ret = ps3_get_user_memory(&info);
    if (ret == 0)
        std::snprintf(buf, size, "mem total=%uKB free=%uKB", info.total / 1024u, info.available / 1024u);
    else
        std::snprintf(buf, size, "mem err=%d", ret);
}

inline uint64_t ps3_log_now_ms() {
    struct timeval now;
    gettimeofday(&now, nullptr);
    const uint64_t nowUs = static_cast<uint64_t>(now.tv_sec) * 1000000ULL + static_cast<uint64_t>(now.tv_usec);
    if (g_ps3LogStartUs == 0) { g_ps3LogStartUs = nowUs; return 0; }
    if (nowUs < g_ps3LogStartUs) return 0;
    return (nowUs - g_ps3LogStartUs) / 1000ULL;
}

inline void ps3_log_init() {
    static const char *paths[] = {
        "/dev_hdd0/opentesarena_ps3.log",
        "/dev_hdd0/tmp/opentesarena_ps3.log",
        "/dev_hdd0/game/ARENA0001/USRDIR/opentesarena_ps3.log",
        "/dev_usb000/opentesarena_ps3.log",
    };
    struct timeval tv;
    gettimeofday(&tv, nullptr);
    g_ps3LogStartUs = static_cast<uint64_t>(tv.tv_sec) * 1000000ULL + static_cast<uint64_t>(tv.tv_usec);
    g_ps3LastHeartbeatMs = 0;
    g_ps3LogFile = nullptr;
    g_ps3LogPath = "(none)";
    for (const char *p : paths) {
        unlink(p);
        FILE *f = std::fopen(p, "w");
        if (f) {
            setvbuf(f, nullptr, _IONBF, 0);
            g_ps3LogFile = f;
            g_ps3LogPath = p;
            break;
        }
    }
    char mem[64];
    ps3_log_mem(mem, sizeof(mem));
    std::printf("[LOG] path=%s\n", g_ps3LogPath);
    if (g_ps3LogFile) {
        std::fprintf(g_ps3LogFile, "[00000000 ms] === OpenTESArena PS3 ===\n");
        std::fprintf(g_ps3LogFile, "[00000000 ms] PKG: %s\n", OPENTESARENA_PKG_NAME);
        std::fprintf(g_ps3LogFile, "[00000000 ms] LOG: %s\n", g_ps3LogPath);
        std::fprintf(g_ps3LogFile, "[00000000 ms] START: %s\n", mem);
        std::fflush(g_ps3LogFile);
    }
}

inline void ps3_log_vprintf(const char *level, const char *fmt, va_list args) {
    const uint64_t ms = ps3_log_now_ms();
    va_list args_copy;
    va_copy(args_copy, args);
    std::printf("[%08llu ms][%s] ", static_cast<unsigned long long>(ms), level);
    std::vprintf(fmt, args_copy);
    std::printf("\n");
    std::fflush(stdout);
    va_end(args_copy);
    if (!g_ps3LogFile && g_ps3LogPath && g_ps3LogPath[0] != '(') {
        g_ps3LogFile = std::fopen(g_ps3LogPath, "a");
        if (g_ps3LogFile) setvbuf(g_ps3LogFile, nullptr, _IONBF, 0);
    }
    if (!g_ps3LogFile) return;
    std::fprintf(g_ps3LogFile, "[%08llu ms][%s] ", static_cast<unsigned long long>(ms), level);
    std::vfprintf(g_ps3LogFile, fmt, args);
    std::fprintf(g_ps3LogFile, "\n");
    std::fflush(g_ps3LogFile);
}

inline void ps3_log_printf(const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    ps3_log_vprintf("INFO", fmt, args);
    va_end(args);
}

inline void ps3_log_error(const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    ps3_log_vprintf("ERROR", fmt, args);
    va_end(args);
}

inline void ps3_log_heartbeat(const char *phase) {
    const uint64_t now = ps3_log_now_ms();
    if (now - g_ps3LastHeartbeatMs < 500ULL) return;
    g_ps3LastHeartbeatMs = now;
    char mem[64];
    ps3_log_mem(mem, sizeof(mem));
    std::printf("[%08llu ms][HEARTBEAT] %s | %s\n",
                static_cast<unsigned long long>(now), phase, mem);
    if (!g_ps3LogFile && g_ps3LogPath && g_ps3LogPath[0] != '(') {
        g_ps3LogFile = std::fopen(g_ps3LogPath, "a");
        if (g_ps3LogFile) setvbuf(g_ps3LogFile, nullptr, _IONBF, 0);
    }
    if (!g_ps3LogFile) return;
    std::fprintf(g_ps3LogFile, "[%08llu ms][HEARTBEAT] %s | %s\n",
            static_cast<unsigned long long>(now), phase, mem);
    std::fflush(g_ps3LogFile);
}

inline void ps3_log_close() {
    if (g_ps3LogFile) {
        ps3_log_printf("=== FIN DEL LOG ===");
        std::fclose(g_ps3LogFile);
        g_ps3LogFile = nullptr;
    }
}
