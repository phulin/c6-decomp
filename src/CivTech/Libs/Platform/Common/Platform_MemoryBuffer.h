#pragma once

#include <cstddef>

namespace Platform { class Allocator; }

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace Platform {

class MemoryBuffer {
public:
    byte * m_pBytes;
    size_t m_nOffset;
    size_t m_nCapacity;
    ::Platform::Allocator * m_pAlloc;
    MemoryBuffer();
    MemoryBuffer(void *, size_t);
    MemoryBuffer(void *, size_t, size_t);
    MemoryBuffer(::Platform::Allocator *, size_t);
    MemoryBuffer(::Platform::MemoryBuffer &&);
    ::Platform::MemoryBuffer & operator=(::Platform::MemoryBuffer &&);
    ~MemoryBuffer();
    void Init(void *, size_t);
    void Init(::Platform::Allocator *, size_t);
    void InitWithOffset(void *, size_t, size_t);
    void InitWithOffset(void *, size_t);
    void InitWithOffset(::Platform::Allocator *, size_t, size_t);
    void InitWithOffset(::Platform::Allocator *, size_t);
    void InitAndTakeOwnership(::Platform::Allocator *, void *, size_t, size_t);
    void Release();
    // The offset must be within the allocation and offset + size must fit in size_t.
    void Append(const void *, size_t);
    void AppendZeros(size_t);
    bool Reallocate(size_t);
    // Reallocation preserves the first m_nOffset bytes. The requested
    // allocation must accommodate them even when only changing alignment.
    bool GrowToFit(size_t);
    bool GrowToFit(size_t, size_t);
    void Move(::Platform::MemoryBuffer *);
    const byte * GetBytes() const { return m_pBytes; }
    // XP2 declaration 0x2d328c0
    size_t GetOffset() const;
    size_t GetCapacity() const;
    ::Platform::Allocator * GetAllocator() const;
    // XP2 declaration 0x2d328d0
    byte * GetBytes();
    // XP2 declaration 0x2792a60
    void SetOffset(size_t nOffs);
private:
    MemoryBuffer(const ::Platform::MemoryBuffer &);
    const ::Platform::MemoryBuffer & operator=(const ::Platform::MemoryBuffer &);
};

} // namespace Platform

namespace Platform {

// Linux XP2 RVA 0x2d328d0
inline byte * MemoryBuffer::GetBytes() {
    return m_pBytes;
}

// Linux XP2 RVA 0x2d328c0
inline size_t MemoryBuffer::GetOffset() const {
    return m_nOffset;
}

// Linux XP2 RVA 0x2792a60
inline void MemoryBuffer::SetOffset(size_t nOffs) {
    m_nOffset = nOffs;
}

} // namespace Platform
