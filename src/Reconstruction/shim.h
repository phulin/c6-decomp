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
#ifdef C6_CHECK_LAYOUT
#define C6_ASSERT(...) static_assert((__VA_ARGS__), #__VA_ARGS__)
#else
#define C6_ASSERT(...) static_assert(true, "")
#endif
#ifdef __cplusplus
#include <type_traits>
#include <utility>
struct C6Id { template<class T> __forceinline T&& operator()(T&& t) const { return static_cast<T&&>(t); } };
template<class F, class G> __forceinline decltype(auto) C6If(std::true_type, F&& f, G&&) { return f(C6Id{}); }
template<class F, class G> __forceinline decltype(auto) C6If(std::false_type, F&&, G&& g) { return g(C6Id{}); }
template<bool B> using C6Bool = std::integral_constant<bool, B>;
#endif
#ifdef __cplusplus
namespace c6v { template<class T> constexpr bool is_trivially_copyable_v = std::is_trivially_copyable<T>::value; }
#endif
#include <malloc.h>
#define __builtin_alloca _alloca

// Cache copies of game-wide state pass true on Windows and false on Linux; the callee does not read it.
#define C6_CACHE_FULL true
