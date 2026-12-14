#include "GameEffects/Memory/Allocator.hpp"

#include <cstdlib>
#include <new>

// Standalone substitutes for the two imports from the Linux platform library.
// The host heap does not use the game's diagnostic file, line, pool or tag.
void* Platform::Malloc(std::size_t bytes, const char*, int, int, int) {
    if (void* ptr = std::malloc(bytes)) return ptr;
    throw std::bad_alloc();
}

void Platform::Free(void* ptr) noexcept {
    std::free(ptr);
}
