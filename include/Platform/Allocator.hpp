#pragma once

#include <cstddef>

namespace Platform {

void* Malloc(std::size_t bytes, const char* file, int line, int pool, int tag);
void Free(void* data) noexcept;
void* MallocAligned(std::size_t bytes, std::size_t alignment, const char* file,
                    int line, int pool, int tag);
void FreeAligned(void* data) noexcept;

class Allocator {
public:
    // Linux XP2 RVA 0x2a46ce0
    Allocator() = default;
    // Linux XP2 RVA 0x2d07540
    Allocator(const Allocator&) = default;

    virtual void* Allocate(std::size_t bytes, std::size_t alignment) = 0;
    virtual void Free(void* data) = 0;

    // Linux XP2 RVA 0x2d07660
    void* LocalAlloc(std::size_t bytes, std::size_t alignment) {
        return Allocate(bytes, alignment);
    }

    // Linux XP2 RVA 0x2d07650
    void LocalFree(void* data) { Free(data); }
};

template<int, int> class HeapAllocator;

template<>
class HeapAllocator<0, 0> : public Allocator {
public:
    // Linux XP2 RVA 0x2d07280
    HeapAllocator() = default;
    // Linux XP2 RVA 0x2d07580
    HeapAllocator(const HeapAllocator&) = default;

    // XP2 delegates to external Platform::MallocAligned and FreeAligned.
    // Linux XP2 RVA 0x2d07510
    void* Allocate(std::size_t bytes, std::size_t alignment) override {
        return MallocAligned(bytes, alignment,
            "../../../CivTech/Libs/Platform/Common/Platform_Allocators.h", 67, 0, 0);
    }

    // Linux XP2 RVA 0x2d07530
    void Free(void* data) override { FreeAligned(data); }
};

// XP2 DWARF 0x0b3490d5. The text reader owns this allocator by value.
template<>
class HeapAllocator<19, 0> : public Allocator {
public:
    HeapAllocator();
    void* Allocate(std::size_t bytes, std::size_t alignment) override;
    void Free(void* data) override;
};

} // namespace Platform
