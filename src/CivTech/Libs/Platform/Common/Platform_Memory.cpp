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
namespace Platform {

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
    const std::size_t size = roundedSize(bytes);
    return size ? ::operator new(size) : nullptr;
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
    void* data;
    alignment = std::max(alignment, sizeof(void*));
#ifdef _WIN32
    data = _aligned_malloc(bytes, alignment);
    if (!data) throw std::bad_alloc();
#else
    if (posix_memalign(&data, alignment, bytes) != 0) throw std::bad_alloc();
#endif
    return data;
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
