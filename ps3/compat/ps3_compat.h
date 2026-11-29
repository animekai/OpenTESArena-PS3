#pragma once
#ifdef _GLIBCXX_DEBUG
#undef _GLIBCXX_DEBUG
#endif
#ifdef _GLIBCXX_DEBUG_PEDANTIC
#undef _GLIBCXX_DEBUG_PEDANTIC
#endif
#ifndef __glibcxx_requires_cond
#define __glibcxx_requires_cond(...)
#define __glibcxx_requires_valid_range(...)
#define __glibcxx_requires_non_empty_range(...)
#define __glibcxx_requires_sorted(...)
#define __glibcxx_requires_sorted_pred(...)
#define __glibcxx_requires_sorted_set(...)
#define __glibcxx_requires_sorted_set_pred(...)
#define __glibcxx_requires_partitioned_lower(...)
#define __glibcxx_requires_partitioned_upper(...)
#define __glibcxx_requires_partitioned_lower_pred(...)
#define __glibcxx_requires_partitioned_upper_pred(...)
#define __glibcxx_requires_heap(...)
#define __glibcxx_requires_heap_pred(...)
#define __glibcxx_requires_string(...)
#define __glibcxx_requires_string_len(...)
#define __glibcxx_requires_can_increment(...)
#define __glibcxx_requires_can_increment_range(...)
#define __glibcxx_requires_can_decrement_range(...)
#define __glibcxx_requires_irreflexive(...)
#define __glibcxx_requires_irreflexive2(...)
#define __glibcxx_requires_irreflexive_pred(...)
#define __glibcxx_requires_irreflexive_pred2(...)
#define __glibcxx_requires_subscript(...)
#endif
namespace __gnu_debug { template<typename _Iterator, typename _Sequence, typename _Category> class _Safe_iterator; }
#include <cstddef>
#include <iterator>
#include <bits/predefined_ops.h>
#include <bits/stl_algo.h>
#include <algorithm>
#include <stdio.h>
#include <stdarg.h>
#include <math.h>
#include <stdlib.h>
#include <cstdio>
#include <cstdarg>
#include <atomic>
#include <string>
namespace std {
  using ::snprintf; using ::vsnprintf; using ::sprintf; using ::sscanf; using ::fprintf; using ::printf;
  inline int stoi(const std::string& s, size_t* pos=nullptr, int base=10){ (void)base; char* e=nullptr; long v=strtol(s.c_str(),&e,base); if(pos)*pos=e? (size_t)(e-s.c_str()):0; return (int)v; }
  inline double stod(const std::string& s, size_t* pos=nullptr){ char* e=nullptr; double v=strtod(s.c_str(),&e); if(pos)*pos=e? (size_t)(e-s.c_str()):0; return v; }
  inline float stof(const std::string& s, size_t* pos=nullptr){ return (float)stod(s,pos); }
  inline long stol(const std::string& s, size_t* pos=nullptr, int base=10){ char* e=nullptr; long v=strtol(s.c_str(),&e,base); if(pos)*pos=e? (size_t)(e-s.c_str()):0; return v; }
  using ::round;
  inline std::string to_string(double v){ char b[64]; ::snprintf(b,sizeof(b),"%.6f",v); return std::string(b); }
  inline std::string to_string(float v){ return std::to_string((double)v); }
  inline std::string to_string(long double v){ return std::to_string((double)v); }
}

extern "C" {
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
float log2f(float x);
float exp2f(float x);
float cbrtf(float x);
int posix_memalign(void **memptr, size_t alignment, size_t size);
char *strdup(const char *s);
}

#ifndef __BYTE_ORDER__
#define __ORDER_LITTLE_ENDIAN__ 1234
#define __ORDER_BIG_ENDIAN__ 4321
#define __BYTE_ORDER__ __ORDER_BIG_ENDIAN__
#endif
#ifndef __LITTLE_ENDIAN__
#define __LITTLE_ENDIAN__ __ORDER_LITTLE_ENDIAN__
#endif
#ifndef __BIG_ENDIAN__
#define __BIG_ENDIAN__ __ORDER_BIG_ENDIAN__
#endif
#if __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
#ifndef __BIG_ENDIAN
#define __BIG_ENDIAN 1
#endif
#else
#ifndef __LITTLE_ENDIAN
#define __LITTLE_ENDIAN 1
#endif
#endif

namespace std {
    using ::log2f; using ::exp2f; using ::cbrtf;
    using ::roundf; using ::fminf; using ::fmaxf; using ::fabsf;
    using ::sqrtf; using ::sinf; using ::cosf; using ::tanf;
    using ::asinf; using ::acosf; using ::atanf; using ::atan2f;
    using ::powf; using ::floorf; using ::ceilf;
    using ::fmin; using ::fmax; using ::fabs;
}
