#pragma once
#include "Platform/Allocator.hpp"
namespace Platform {
inline void* Allocator::LocalAlloc(std::size_t bytes, std::size_t alignment) {
    return Allocate(bytes, alignment);
}
}
namespace Platform {
inline void Allocator::LocalFree(void* data) { Free(data); }
}
