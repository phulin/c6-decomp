#include "CivTech/Libs/Platform/Common/Platform_MemoryBuffer.h"

namespace Platform {

// Linux XP2 RVA 0x2d328d0
byte * MemoryBuffer::GetBytes() {
    return m_pBytes;
}

// Linux XP2 RVA 0x2d328c0
size_t MemoryBuffer::GetOffset() const {
    return m_nOffset;
}

// Linux XP2 RVA 0x2792a60
void MemoryBuffer::SetOffset(size_t nOffs) {
    m_nOffset = nOffs;
}

} // namespace Platform

#ifdef _MSC_VER
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

namespace Platform {

void* memcpy(void*, const void*, std::size_t);

// Windows XP2 0x991940..0x9919f6. A null allocator marks borrowed storage.
MemoryBuffer::MemoryBuffer()
    : m_pBytes(nullptr), m_nOffset(0), m_nCapacity(0), m_pAlloc(nullptr) {}

MemoryBuffer::MemoryBuffer(void* bytes, size_t size)
    : m_pBytes(static_cast<byte*>(bytes)), m_nOffset(0),
      m_nCapacity(bytes ? size : 0), m_pAlloc(nullptr) {}

MemoryBuffer::MemoryBuffer(Allocator* alloc, size_t size)
    : m_nOffset(0), m_nCapacity(size), m_pAlloc(alloc) {
    m_pBytes = size ? static_cast<byte*>(alloc->Allocate(size, 16)) : nullptr;
    if (!m_pBytes) m_nCapacity = 0;
}

MemoryBuffer::~MemoryBuffer() {
    if (m_pAlloc) m_pAlloc->Free(m_pBytes);
}

void MemoryBuffer::Init(Allocator* alloc, size_t size) {
    if (m_pAlloc) m_pAlloc->Free(m_pBytes);
    if (size) {
        m_pBytes = static_cast<byte*>(alloc->Allocate(size, 16));
        m_nCapacity = m_pBytes ? size : 0;
    } else {
        m_pBytes = nullptr;
        m_nCapacity = 0;
    }
    m_pAlloc = alloc;
    m_nOffset = 0;
}

// XP2 leaves the original allocation intact when a grow fails.
bool MemoryBuffer::GrowToFit(size_t size) {
    if (size <= m_nCapacity) return true;
    if (!m_pAlloc || m_nOffset > m_nCapacity) return false;
    auto* bytes = static_cast<byte*>(m_pAlloc->Allocate(size, 16));
    if (!bytes) return false;
    if (m_pBytes) {
        Platform::memcpy(bytes, m_pBytes, m_nOffset);
        m_pAlloc->Free(m_pBytes);
    }
    m_pBytes = bytes;
    m_nCapacity = size;
    return true;
}

bool MemoryBuffer::GrowToFit(size_t size, size_t alignment) {
    if (!alignment) return GrowToFit(size);
    if (size <= m_nCapacity && reinterpret_cast<uintptr_t>(m_pBytes) % alignment == 0)
        return true;
    if (!m_pAlloc || m_nOffset > m_nCapacity || size < m_nOffset) return false;
    auto* bytes = static_cast<byte*>(m_pAlloc->Allocate(size, alignment));
    if (!bytes) return false;
    if (m_nOffset) Platform::memcpy(bytes, m_pBytes, m_nOffset);
    m_pAlloc->Free(m_pBytes);
    m_pBytes = bytes;
    m_nCapacity = size;
    return true;
}

void MemoryBuffer::Append(const void* source, size_t size) {
    if (size && m_nOffset <= m_nCapacity && size <= m_nCapacity - m_nOffset) {
        Platform::memcpy(m_pBytes + m_nOffset, source, size);
        m_nOffset += size;
    }
}

void MemoryBuffer::AppendZeros(size_t size) {
    if (size && m_nOffset <= m_nCapacity && size <= m_nCapacity - m_nOffset) {
        std::memset(m_pBytes + m_nOffset, 0, size);
        m_nOffset += size;
    }
}

} // namespace Platform
#endif
