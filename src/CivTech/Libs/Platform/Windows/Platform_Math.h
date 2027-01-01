#pragma once

#include <math.h>
#include <stdlib.h>

namespace Platform {

template<class T>
// Linux XP2 RVA 0x1fe7390
// Linux XP2 RVA 0x2426e50
const T& Min(const T& lhs, const T& rhs) {
    return lhs < rhs ? lhs : rhs;
}

template<class T>
// Linux XP2 RVA 0x1fe73c0
// Linux XP2 RVA 0x2426e40
// Linux XP2 RVA 0x28e91e0
const T& Max(const T& lhs, const T& rhs) {
    return lhs > rhs ? lhs : rhs;
}

__attribute__((always_inline)) inline int abs(int x) { return ::abs(x); }
__attribute__((always_inline)) inline float abs(float x) { return ::fabsf(x); }
__attribute__((always_inline)) inline float ceil(float x) { return ::ceilf(x); }
__attribute__((always_inline)) inline float exp(float x) { return ::expf(x); }
__attribute__((always_inline)) inline float fabs(float x) { return ::fabsf(x); }
__attribute__((always_inline)) inline float floor(float x) { return ::floorf(x); }
__attribute__((always_inline)) inline float log(float x) { return ::logf(x); }
__attribute__((always_inline)) inline float pow(float x, float y) { return ::powf(x, y); }

} // namespace Platform
