#include "Platform/Allocator.hpp"
#include "Platform/Memory.hpp"

#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <new>

// Linux Civ6 VA 0x3c42985
int Platform::GetMemBlockType() { return 1; }

// Linux Civ6 VA 0x3c4264f
void* Platform::memset(void* dest, int value, std::size_t bytes) {
    return std::memset(dest, value, bytes);
}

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

void* Platform::MallocAligned(std::size_t bytes, std::size_t alignment, const char*, int, int, int) {
    void* data;
    data = _aligned_malloc(bytes, std::max(alignment, sizeof(void*)));
    if (!data)
        throw std::bad_alloc();
    return data;
}

void Platform::FreeAligned(void* data) noexcept { std::free(data); }

namespace Platform {
// The generated class uses implicit default and copy constructors.
// Linux XP2 RVA 0x2a46ce0 (default)
// Linux XP2 RVA 0x2d07540 (copy)

// Linux XP2 RVA 0x2d07660
void* Allocator::LocalAlloc(std::size_t bytes, std::size_t alignment) {
    return Allocate(bytes, alignment);
}

// Linux XP2 RVA 0x2d07650
void Allocator::LocalFree(void* data) { Free(data); }

} // namespace Platform
