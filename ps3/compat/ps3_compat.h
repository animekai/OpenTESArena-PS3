#pragma once
// Compatibilidad newlib/PSL1GHT: funciones C99/C++11 que faltan en std::
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <cstdio>
#include <atomic>
#include <string>

namespace std
{
    using ::snprintf;
    using ::vsnprintf;
    using ::round;

    inline int stoi(const string &s, size_t *pos = nullptr, int base = 10)
    { char *e = nullptr; long v = strtol(s.c_str(), &e, base); if (pos) *pos = e - s.c_str(); return (int)v; }
    inline long stol(const string &s, size_t *pos = nullptr, int base = 10)
    { char *e = nullptr; long v = strtol(s.c_str(), &e, base); if (pos) *pos = e - s.c_str(); return v; }
    inline unsigned long stoul(const string &s, size_t *pos = nullptr, int base = 10)
    { char *e = nullptr; unsigned long v = strtoul(s.c_str(), &e, base); if (pos) *pos = e - s.c_str(); return v; }
    inline double stod(const string &s, size_t *pos = nullptr)
    { char *e = nullptr; double v = strtod(s.c_str(), &e); if (pos) *pos = e - s.c_str(); return v; }
    inline float stof(const string &s, size_t *pos = nullptr) { return (float)stod(s, pos); }

    inline string to_string(double v) { char b[64]; snprintf(b, sizeof(b), "%f", v); return string(b); }
    inline string to_string(float v) { return to_string((double)v); }
    inline string to_string(long double v) { return to_string((double)v); }
}
