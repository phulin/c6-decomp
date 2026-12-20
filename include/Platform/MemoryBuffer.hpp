#pragma once

#include <cstddef>

namespace Platform {

class Allocator;

// Linux XP2 DWARF 0xa5410.
class MemoryBuffer {
public:
    unsigned char* m_pBytes;
    std::size_t m_nOffset;
    std::size_t m_nCapacity;
    Allocator* m_pAlloc;

    MemoryBuffer();
    MemoryBuffer(void*, std::size_t);
    MemoryBuffer(void*, std::size_t, std::size_t);
    MemoryBuffer(Allocator*, std::size_t);
    MemoryBuffer(MemoryBuffer&&);
    MemoryBuffer& operator=(MemoryBuffer&&);
    ~MemoryBuffer();
    void Init(Allocator*, std::size_t);
    bool GrowToFit(std::size_t);
    void Append(const void*, std::size_t);

private:
    MemoryBuffer(const MemoryBuffer&);
    const MemoryBuffer& operator=(const MemoryBuffer&);
};

static_assert(sizeof(MemoryBuffer) == 0x20);

} // namespace Platform
