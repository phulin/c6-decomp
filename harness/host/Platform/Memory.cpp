#include "Platform/Memory.hpp"

#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <malloc.h>

namespace Platform {

namespace {

// These two also report what they allocated. No caller here reads it.
void* allocate(std::size_t bytes, std::size_t alignment, std::size_t* size, std::size_t* used, int* offset) {
    void* data = nullptr;
    bytes = (bytes + 15) & ~std::size_t(15);
    if (alignment < 16) alignment = 16;
    if (bytes) posix_memalign(&data, alignment, bytes);
    *size = bytes;
    *used = alignment;
    *offset = 0;
    return data;
}

void* reallocate(void* data, std::size_t bytes, std::size_t alignment, std::size_t* size, std::size_t* used, int* offset) {
    if (!data) return allocate(bytes, alignment, size, used, offset);
    void* moved = nullptr;
    bytes = (bytes + 15) & ~std::size_t(15);
    if (alignment < 16) alignment = 16;
    if (!bytes) {
        std::free(data);
        *size = 0;
        *used = alignment;
        *offset = 0;
        return nullptr;
    }
    const std::size_t held = malloc_usable_size(data);
    if (held >= bytes && reinterpret_cast<std::uintptr_t>(data) % alignment == 0) return data;
    posix_memalign(&moved, alignment, bytes);
    if (moved) {
        std::memcpy(moved, data, held);
        std::free(data);
    }
    *size = bytes;
    *used = alignment;
    *offset = 0;
    return moved;
}

} // namespace

// Linux Civ6 VA 0x3c4268e
unsigned int memhash(const void* data, std::size_t bytes) {
    auto* next = static_cast<const std::uint8_t*>(data);
    unsigned int hash = 0x811c9dc5;
    for (; bytes; --bytes) hash = (hash ^ *next++) * 0x1000193;
    return hash;
}

// Linux Civ6 VA 0x3c429c8
void* MallocTemp(std::size_t bytes, const char*, int, int, int) {
    std::size_t size = 0;
    std::size_t used = 0;
    int offset = 0;
    return allocate(bytes, 16, &size, &used, &offset);
}

// Linux Civ6 VA 0x3c42c28
void FreeTemp(void* data) { std::free(data); }

// Linux Civ6 VA 0x3c42abe
void* Realloc(void* data, std::size_t bytes, const char*, int, int, int) {
    std::size_t size = 0;
    std::size_t used = 0;
    int offset = 0;
    return reallocate(data, bytes, 16, &size, &used, &offset);
}

// Linux Civ6 VA 0x3c42aef
void* ReallocAligned(void* data, std::size_t bytes, std::size_t alignment, const char*, int, int, int) {
    std::size_t size = 0;
    std::size_t used = 0;
    int offset = 0;
    return reallocate(data, bytes, alignment, &size, &used, &offset);
}

// Linux Civ6 VA 0x3c42c2d
void* MallocNoTracking(std::size_t bytes, const char*, int) {
    std::size_t size = 0;
    std::size_t used = 0;
    int offset = 0;
    return allocate(bytes, 16, &size, &used, &offset);
}

// Linux Civ6 VA 0x3c42e09
std::size_t MemSize(void* data) { return malloc_usable_size(data); }

} // namespace Platform
