#include "Platform/Allocator.hpp"

#include <algorithm>
#include <cstdlib>
#include <new>

// Linux host substitutes for the two external aligned heap calls.
void* Platform::MallocAligned(std::size_t bytes, std::size_t alignment, const char*, int, int, int) {
    void* data;
    if (posix_memalign(&data, std::max(alignment, sizeof(void*)), bytes) != 0)
        throw std::bad_alloc();
    return data;
}

void Platform::FreeAligned(void* data) noexcept { std::free(data); }
