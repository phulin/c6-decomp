#include "Platform/Allocator.hpp"

#include <algorithm>
#include <cstdlib>
#include <new>

// Linux host substitutes for the external heap calls.
void* Platform::Malloc(std::size_t bytes, const char*, int, int, int) {
    if (void* data = std::malloc(bytes ? bytes : 1)) return data;
    throw std::bad_alloc();
}

void Platform::Free(void* data) noexcept { std::free(data); }

void* Platform::MallocAligned(std::size_t bytes, std::size_t alignment, const char*, int, int, int) {
    void* data;
    if (posix_memalign(&data, std::max(alignment, sizeof(void*)), bytes) != 0)
        throw std::bad_alloc();
    return data;
}

void Platform::FreeAligned(void* data) noexcept { std::free(data); }
