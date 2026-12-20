#pragma once

#include <cstddef>

namespace Platform {

void* Malloc(std::size_t bytes, const char* file, int line, int pool, int tag);
void Free(void* data) noexcept;
void* MallocAligned(std::size_t bytes, std::size_t alignment, const char* file,
                    int line, int pool, int tag);
void FreeAligned(void* data) noexcept;

} // namespace Platform
