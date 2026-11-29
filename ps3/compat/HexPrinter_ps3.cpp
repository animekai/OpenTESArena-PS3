#include <cstdio>
#include <algorithm>
#include "HexPrinter.h"

void HexPrinter::print(const uint8_t *data, int count, const char *filename)
{
    FILE *out = filename ? std::fopen(filename, "wb") : stdout;
    if (!out) return;
    for (int i = 0; i < count; i += 16) {
        std::fprintf(out, "%08X | ", i);
        int n = std::min(16, count - i);
        for (int j = 0; j < 16; ++j) {
            if (j < n) std::fprintf(out, "%02X ", data[i+j]);
            else std::fprintf(out, "   ");
        }
        std::fprintf(out, "| ");
        for (int j = 0; j < n; ++j) {
            unsigned char c = data[i+j];
            std::fprintf(out, "%c", (c >= 32 && c < 127) ? c : '.');
        }
        std::fprintf(out, "\n");
    }
    if (filename) std::fclose(out);
}

void HexPrinter::print(const uint8_t *data, int count)
{
    HexPrinter::print(data, count, nullptr);
}
