#pragma once
#include <cstdint>
#include <cstddef>
#include <intrin.h>
#define __attribute__(x)
#define __builtin_expect(a,b) (a)
#define __builtin_unreachable() __assume(0)
#define __builtin_trap() __debugbreak()
#define __builtin_strlen strlen
#define __builtin_memcpy memcpy
