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

static FILE *g_ps3LogFile = nullptr;
static struct timeval g_ps3LogStart;
static uint64_t g_ps3LastHeartbeatMs = 0;

struct Ps3MemInfo {
    uint32_t total;
    uint32_t available;
};

inline int ps3_get_user_memory(Ps3MemInfo *info) {
    // Syscall 352: sysMemoryGetUserMemorySize (no expuesto en todos los headers PSL1GHT).
    lv2syscall1(352, (uint64_t)info);
    return_to_user_prog(int);
}

inline void ps3_log_mem(char *buf, size_t size) {
    Ps3MemInfo info = {0, 0};
    const int ret = ps3_get_user_memory(&info);
    if (ret == 0) {
        std::snprintf(buf, size, "mem total=%uKB free=%uKB", info.total / 1024u, info.available / 1024u);
    } else {
        std::snprintf(buf, size, "mem err=%d", ret);
    }
}

inline uint64_t ps3_log_now_ms() {
    struct timeval now;
    gettimeofday(&now, nullptr);
    const long sec = now.tv_sec - g_ps3LogStart.tv_sec;
    const long usec = now.tv_usec - g_ps3LogStart.tv_usec;
    return static_cast<uint64_t>(sec) * 1000ULL + static_cast<uint64_t>(usec / 1000);
}

inline void ps3_log_init() {
    unlink("/dev_hdd0/opentesarena_ps3.log");
    g_ps3LogFile = fopen("/dev_hdd0/opentesarena_ps3.log", "w");
    gettimeofday(&g_ps3LogStart, nullptr);
    g_ps3LastHeartbeatMs = 0;
    if (g_ps3LogFile) {
        char mem[64];
        ps3_log_mem(mem, sizeof(mem));
        fprintf(g_ps3LogFile, "[00000000 ms] === OpenTESArena PS3 ===\n");
        fprintf(g_ps3LogFile, "[00000000 ms] PKG: %s\n", OPENTESARENA_PKG_NAME);
        fprintf(g_ps3LogFile, "[00000000 ms] LOG: /dev_hdd0/opentesarena_ps3.log\n");
        fprintf(g_ps3LogFile, "[00000000 ms] START: %s\n", mem);
        fflush(g_ps3LogFile);
    }
}

inline void ps3_log_vprintf(const char *level, const char *fmt, va_list args) {
    if (!g_ps3LogFile) return;
    const uint64_t ms = ps3_log_now_ms();
    fprintf(g_ps3LogFile, "[%08llu ms][%s] ", static_cast<unsigned long long>(ms), level);
    vfprintf(g_ps3LogFile, fmt, args);
    fprintf(g_ps3LogFile, "\n");
    fflush(g_ps3LogFile);
}

inline void ps3_log_printf(const char *fmt, ...) {
    if (!g_ps3LogFile) return;
    va_list args;
    va_start(args, fmt);
    ps3_log_vprintf("INFO", fmt, args);
    va_end(args);
}

inline void ps3_log_error(const char *fmt, ...) {
    if (!g_ps3LogFile) return;
    va_list args;
    va_start(args, fmt);
    ps3_log_vprintf("ERROR", fmt, args);
    va_end(args);
}

inline void ps3_log_heartbeat(const char *phase) {
    if (!g_ps3LogFile) return;
    const uint64_t now = ps3_log_now_ms();
    if (now - g_ps3LastHeartbeatMs < 500ULL) return;
    g_ps3LastHeartbeatMs = now;
    char mem[64];
    ps3_log_mem(mem, sizeof(mem));
    fprintf(g_ps3LogFile, "[%08llu ms][HEARTBEAT] %s | %s\n",
            static_cast<unsigned long long>(now), phase, mem);
    fflush(g_ps3LogFile);
}

inline void ps3_log_close() {
    if (g_ps3LogFile) {
        ps3_log_printf("=== FIN DEL LOG ===");
        fclose(g_ps3LogFile);
        g_ps3LogFile = nullptr;
    }
}
