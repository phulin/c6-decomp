#pragma once
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
namespace Platform {
inline void* Allocator::LocalAlloc(std::size_t bytes, std::size_t alignment) {
    return Allocate(bytes, alignment);
}
}
namespace Platform {
inline void Allocator::LocalFree(void* data) { Free(data); }
}
