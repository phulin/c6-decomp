#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <new>

// String hashing promotes signed characters, unlike memhash's raw bytes.
unsigned int Platform::strhash(const char* text, std::size_t length, bool ignoreCase) {
    unsigned int hash = 2166136261u;
    for (std::size_t i = 0; i < length; ++i) {
        signed char c = text[i];
        if (ignoreCase && c >= 'A' && c <= 'Z') c += 'a' - 'A';
        hash = (hash ^ c) * 16777619u;
    }
    return hash;
}

int Platform::GetMemBlockType() { return 1; }

// Linux Civ6 VA 0x3c4264f
void* Platform::memset(void* dest, int value, std::size_t bytes) {
    return std::memset(dest, value, bytes);
}

#ifdef _MSC_VER
#include <emmintrin.h>

namespace Platform {

// XP2 0x990940. Each switch falls through to cover exactly the requested
// range. The middle loop clears four cache lines per iteration.
void memclear_local(void* dest, std::size_t bytes) {
    auto* p = static_cast<unsigned char*>(dest);
    auto* end = p + bytes;
    switch (bytes) {
    case 16: end[-16] = 0;
    case 15: end[-15] = 0;
    case 14: end[-14] = 0;
    case 13: end[-13] = 0;
    case 12: end[-12] = 0;
    case 11: end[-11] = 0;
    case 10: end[-10] = 0;
    case 9: end[-9] = 0;
    case 8: end[-8] = 0;
    case 7: end[-7] = 0;
    case 6: end[-6] = 0;
    case 5: end[-5] = 0;
    case 4: end[-4] = 0;
    case 3: end[-3] = 0;
    case 2: end[-2] = 0;
    case 1: end[-1] = 0;
    case 0: return;
    }

    // Consume one full vector when the starting address is already aligned.
    const __m128i zero = _mm_setzero_si128();
    const int head = 16 - (reinterpret_cast<std::uintptr_t>(p) & 15);
    p += head;
    switch (head) {
    case 16: _mm_store_si128(reinterpret_cast<__m128i*>(p - 16), zero); break;
    case 15: p[-15] = 0;
    case 14: p[-14] = 0;
    case 13: p[-13] = 0;
    case 12: p[-12] = 0;
    case 11: p[-11] = 0;
    case 10: p[-10] = 0;
    case 9: p[-9] = 0;
    case 8: p[-8] = 0;
    case 7: p[-7] = 0;
    case 6: p[-6] = 0;
    case 5: p[-5] = 0;
    case 4: p[-4] = 0;
    case 3: p[-3] = 0;
    case 2: p[-2] = 0;
    case 1: p[-1] = 0;
    }
    bytes -= head;

    auto* out = reinterpret_cast<__m128i*>(p);
    int blocks = static_cast<int>(bytes >> 4);
    while (blocks >= 16) {
        const auto line = (reinterpret_cast<std::uintptr_t>(out) + 63) & ~std::uintptr_t(63);
        auto* chunk = out;
        out += 16;
        _mm_prefetch(reinterpret_cast<const char*>(line + 64), _MM_HINT_T0);
        _mm_prefetch(reinterpret_cast<const char*>(line + 128), _MM_HINT_T0);
        _mm_prefetch(reinterpret_cast<const char*>(line + 192), _MM_HINT_T0);
        _mm_store_si128(chunk + 0, zero);
        _mm_store_si128(chunk + 1, zero);
        _mm_store_si128(chunk + 2, zero);
        _mm_store_si128(chunk + 3, zero);
        _mm_store_si128(chunk + 4, zero);
        _mm_store_si128(chunk + 5, zero);
        _mm_store_si128(chunk + 6, zero);
        _mm_store_si128(chunk + 7, zero);
        _mm_store_si128(chunk + 8, zero);
        _mm_store_si128(chunk + 9, zero);
        _mm_store_si128(chunk + 10, zero);
        _mm_store_si128(chunk + 11, zero);
        _mm_store_si128(chunk + 12, zero);
        _mm_store_si128(chunk + 13, zero);
        _mm_store_si128(chunk + 14, zero);
        _mm_store_si128(chunk + 15, zero);
        blocks -= 16;
    }
    auto* stop = out + blocks;
    switch (blocks) {
    case 15: _mm_store_si128(stop - 15, zero);
    case 14: _mm_store_si128(stop - 14, zero);
    case 13: _mm_store_si128(stop - 13, zero);
    case 12: _mm_store_si128(stop - 12, zero);
    case 11: _mm_store_si128(stop - 11, zero);
    case 10: _mm_store_si128(stop - 10, zero);
    case 9: _mm_store_si128(stop - 9, zero);
    case 8: _mm_store_si128(stop - 8, zero);
    case 7: _mm_store_si128(stop - 7, zero);
    case 6: _mm_store_si128(stop - 6, zero);
    case 5: _mm_store_si128(stop - 5, zero);
    case 4: _mm_store_si128(stop - 4, zero);
    case 3: _mm_store_si128(stop - 3, zero);
    case 2: _mm_store_si128(stop - 2, zero);
    case 1: _mm_store_si128(stop - 1, zero);
    }
    const int tail = static_cast<int>(bytes & 15);
    p = reinterpret_cast<unsigned char*>(stop) + tail;
    switch (tail) {
    case 15: p[-15] = 0;
    case 14: p[-14] = 0;
    case 13: p[-13] = 0;
    case 12: p[-12] = 0;
    case 11: p[-11] = 0;
    case 10: p[-10] = 0;
    case 9: p[-9] = 0;
    case 8: p[-8] = 0;
    case 7: p[-7] = 0;
    case 6: p[-6] = 0;
    case 5: p[-5] = 0;
    case 4: p[-4] = 0;
    case 3: p[-3] = 0;
    case 2: p[-2] = 0;
    case 1: p[-1] = 0;
    }
}

int memcmp(const void* a, const void* b, std::size_t bytes) {
    return std::memcmp(a, b, bytes);
}

void* memcpy(void* dest, const void* source, std::size_t bytes) {
    return std::memcpy(dest, source, bytes);
}

void* memmove(void* dest, const void* source, std::size_t bytes) {
    return std::memmove(dest, source, bytes);
}

unsigned int memhash(const void* data, std::size_t bytes) {
    const auto* p = static_cast<const unsigned char*>(data);
    // FNV-1a over the raw bytes.
    unsigned int hash = 2166136261u;
    while (bytes--) hash = (hash ^ *p++) * 16777619u;
    return hash;
}

} // namespace Platform
#endif

namespace {
// The host rounds up before allocating on its 16-byte aligned heap. It returns
// null for zero bytes, which the first empty map asks for.
// Pair each allocation with the corresponding ordinary C++ delete here.
std::size_t roundedSize(std::size_t bytes) {
    C6_ASSERT(__STDCPP_DEFAULT_NEW_ALIGNMENT__ >= 16);
    return (bytes + 15) & ~std::size_t(15);
}
}

// Linux Civ6 VA 0x3c428f2
void* operator new(std::size_t bytes, int, const char*, int, int, int) {
#ifdef _MSC_VER
    return _aligned_malloc(roundedSize(bytes), 16);
#else
    const std::size_t size = roundedSize(bytes);
    return size ? ::operator new(size) : nullptr;
#endif
}

// Linux Civ6 VA 0x3c4292f
void* operator new[](std::size_t bytes, int, const char*, int, int, int) {
    const std::size_t size = roundedSize(bytes);
    return size ? ::operator new[](size) : nullptr;
}

// Linux Civ6 VA 0x3c4297b
void operator delete(void* data, int, const char*, int, int, int) noexcept {
    ::operator delete(data);
}

// Linux Civ6 VA 0x3c42980
void operator delete[](void* data, int, const char*, int, int, int) noexcept {
    ::operator delete[](data);
}

// Linux host substitutes for the external heap calls.
void* Platform::Malloc(std::size_t bytes, const char*, int, int, int) {
    if (void* data = std::malloc(bytes ? bytes : 1)) return data;
    throw std::bad_alloc();
}

void Platform::Free(void* data) { std::free(data); }

namespace Platform {

// Temporary strings use the ordinary temporary heap, independent of alignment.
// Linux Civ6 VA 0x3c429c8
void* MallocTemp(std::size_t bytes, const char* file, int line, int pool, int tag) {
    return Malloc(bytes, file, line, pool, tag);
}

// Linux Civ6 VA 0x3c42c28
void FreeTemp(void* data) { std::free(data); }

// Linux XP2 RVA 0x2d47d90
template<int Pool, int Tag>
void* StaticTempAllocator<Pool, Tag>::StaticAlloc(std::size_t bytes, std::size_t) {
    return MallocTemp(bytes,
        C6_SOURCE_FILE(R"(CivTech\Libs\Platform\Common\Platform_Allocators.h)", "CivTech/Libs/Platform/Common/Platform_Allocators.h"), 194, Pool, Tag);
}

// Linux XP2 RVA 0x2d47c10
template<int Pool, int Tag>
void StaticTempAllocator<Pool, Tag>::StaticFree(void* data) {
    FreeTemp(data);
}

template void* StaticTempAllocator<5, 0>::StaticAlloc(std::size_t, std::size_t);
template void StaticTempAllocator<5, 0>::StaticFree(void*);

} // namespace Platform

void* Platform::MallocAligned(std::size_t bytes, std::size_t alignment, const char*, int, int, int) {
#ifdef _WIN32
    return _aligned_malloc((bytes + 15) & ~static_cast<std::size_t>(15), alignment > 16 ? alignment : 16);
#else
    void* data;
    alignment = std::max(alignment, sizeof(void*));
    if (posix_memalign(&data, alignment, bytes) != 0) throw std::bad_alloc();
    return data;
#endif
}

void Platform::FreeAligned(void* data) noexcept {
#ifdef _WIN32
    _aligned_free(data);
#else
    std::free(data);
#endif
}

namespace Platform {
// The generated class uses implicit default and copy constructors.
// Linux XP2 RVA 0x2a46ce0 (default)
// Linux XP2 RVA 0x2d07540 (copy)

} // namespace Platform
