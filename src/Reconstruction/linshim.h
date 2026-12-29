#pragma once
// Linux side of shim.h: compiler-specific keywords map to nothing or to the Clang spelling
#include <cstdint>
#include <cstddef>
#include <xmmintrin.h>
#define C6_ASSERT(...) static_assert((__VA_ARGS__), #__VA_ARGS__)
#define __forceinline inline
#define __declspec(...)
#define __single_inheritance
#define __assume(x) __builtin_unreachable()
#ifdef __cplusplus
#include <type_traits>
#include <utility>
struct C6Id { template<class T> inline T&& operator()(T&& t) const { return static_cast<T&&>(t); } };
template<class F, class G> inline decltype(auto) C6If(std::true_type, F&& f, G&&) { return f(C6Id{}); }
template<class F, class G> inline decltype(auto) C6If(std::false_type, F&&, G&& g) { return g(C6Id{}); }
template<bool B> using C6Bool = std::integral_constant<bool, B>;
namespace c6v { template<class T> constexpr bool is_trivially_copyable_v = std::is_trivially_copyable<T>::value; }
#endif

// Cache copies of game-wide state pass true on Windows and false on Linux; the callee does not read it.
#define C6_CACHE_FULL false
