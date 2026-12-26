#pragma once

#include <cstddef>

namespace Platform {

int GetMemBlockType();
unsigned int memhash(const void* data, std::size_t bytes);
void* memset(void* dest, int value, std::size_t bytes);
void* Malloc(std::size_t bytes, const char* file, int line, int pool, int tag);
void Free(void* data);
void* MallocAligned(std::size_t bytes, std::size_t alignment, const char* file,
                    int line, int pool, int tag);
void FreeAligned(void* data) noexcept;
void* MallocTemp(std::size_t bytes, const char* file, int line, int pool, int tag);
void FreeTemp(void* data);

} // namespace Platform

void* operator new[](std::size_t bytes, int block, const char* file, int line, int pool, int tag);
void operator delete[](void* data, int block, const char* file, int line, int pool, int tag) noexcept;

void* operator new(std::size_t bytes, int block, const char* file, int line, int pool, int tag);
void operator delete(void* data, int block, const char* file, int line, int pool, int tag) noexcept;
