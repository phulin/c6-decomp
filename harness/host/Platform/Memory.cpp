#include "Platform/Memory.hpp"

#include <cstdint>
#include <cstdlib>

namespace Platform {

namespace {

void* allocate(std::size_t bytes) {
    void* data = nullptr;
    bytes = (bytes + 15) & ~std::size_t(15);
    if (!bytes) return nullptr;
    posix_memalign(&data, 16, bytes);
    return data;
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
void* MallocTemp(std::size_t bytes, const char*, int, int, int) { return allocate(bytes); }

// Linux Civ6 VA 0x3c42c28
void FreeTemp(void* data) { std::free(data); }

} // namespace Platform
