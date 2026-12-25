#include "Platform/Allocator.hpp"
#include "Platform/MemoryBuffer.hpp"
#include "Platform/Memory.hpp"

namespace Platform {

void* memcpy(void* destination, const void* source, size_t bytes);
void memclear_local(void* destination, size_t bytes);

// Linux Civ6 VA 0x3c3d500
MemoryBuffer::MemoryBuffer() : m_pBytes(nullptr), m_nOffset(0), m_nCapacity(0), m_pAlloc(nullptr) {}

// Linux Civ6 VA 0x3c3d50c
MemoryBuffer::MemoryBuffer(void* bytes, size_t capacity)
    : m_pBytes(static_cast<byte*>(bytes)), m_nOffset(0), m_nCapacity(capacity), m_pAlloc(nullptr) {}

// Linux Civ6 VA 0x3c3d51e
MemoryBuffer::MemoryBuffer(void* bytes, size_t capacity, size_t offset)
    : m_pBytes(static_cast<byte*>(bytes)), m_nOffset(offset), m_nCapacity(capacity), m_pAlloc(nullptr) {}

// Linux Civ6 VA 0x3c3d532
MemoryBuffer::MemoryBuffer(Allocator* allocator, size_t capacity)
    : m_nOffset(0), m_nCapacity(capacity), m_pAlloc(allocator) {
    m_pBytes = capacity ? static_cast<byte*>(allocator->Allocate(capacity, 16)) : nullptr;
}

// Linux Civ6 VA 0x3c3d562
MemoryBuffer::MemoryBuffer(MemoryBuffer&& other)
    : m_pBytes(nullptr), m_nOffset(0), m_nCapacity(0), m_pAlloc(nullptr) {
    other.Move(this);
}

// Linux Civ6 VA 0x3c3d57a
void MemoryBuffer::Move(MemoryBuffer* other) {
    if (other->m_pAlloc) other->m_pAlloc->Free(other->m_pBytes);
    other->m_pBytes = m_pBytes;
    other->m_pAlloc = m_pAlloc;
    other->m_nCapacity = m_nCapacity;
    other->m_nOffset = m_nOffset;
    m_pBytes = nullptr;
    m_nOffset = 0;
    m_nCapacity = 0;
    m_pAlloc = nullptr;
}

// Linux Civ6 VA 0x3c3d5c6
MemoryBuffer& MemoryBuffer::operator=(MemoryBuffer&& other) {
    if (&other != this) other.Move(this);
    return *this;
}

// Linux Civ6 VA 0x3c3d5e0
MemoryBuffer::~MemoryBuffer() {
    if (m_pAlloc) m_pAlloc->Free(m_pBytes);
}

// Linux Civ6 VA 0x3c3d600
void MemoryBuffer::Init(void* bytes, size_t capacity) {
    if (m_pAlloc) m_pAlloc->Free(m_pBytes);
    m_pBytes = static_cast<byte*>(bytes);
    m_nCapacity = capacity;
    m_nOffset = 0;
    m_pAlloc = nullptr;
}

// Linux Civ6 VA 0x3c3d638
void MemoryBuffer::Init(Allocator* allocator, size_t capacity) {
    if (m_pAlloc) m_pAlloc->Free(m_pBytes);
    m_pBytes = capacity ? static_cast<byte*>(allocator->Allocate(capacity, 16)) : nullptr;
    m_nCapacity = capacity;
    m_nOffset = 0;
    m_pAlloc = allocator;
}

// Linux Civ6 VA 0x3c3d68a
void MemoryBuffer::InitWithOffset(void* bytes, size_t capacity, size_t offset) {
    if (m_pAlloc) m_pAlloc->Free(m_pBytes);
    m_pBytes = static_cast<byte*>(bytes);
    m_nCapacity = capacity;
    m_nOffset = offset;
    m_pAlloc = nullptr;
}

// Linux Civ6 VA 0x3c3d6d0
void MemoryBuffer::InitWithOffset(Allocator* allocator, size_t capacity, size_t offset) {
    if (m_pAlloc) m_pAlloc->Free(m_pBytes);
    m_pBytes = capacity ? static_cast<byte*>(allocator->Allocate(capacity, 16)) : nullptr;
    m_nCapacity = capacity;
    m_nOffset = offset;
    m_pAlloc = allocator;
}

// Linux Civ6 VA 0x3c3d72a
void MemoryBuffer::InitAndTakeOwnership(Allocator* allocator, void* bytes, size_t capacity, size_t offset) {
    if (m_pAlloc) m_pAlloc->Free(m_pBytes);
    m_pBytes = static_cast<byte*>(bytes);
    m_nCapacity = capacity;
    m_nOffset = offset;
    m_pAlloc = allocator;
}

// Linux Civ6 VA 0x3c3d76e
void MemoryBuffer::Release() {
    if (m_pAlloc) m_pAlloc->Free(m_pBytes);
    m_pAlloc = nullptr;
    m_pBytes = nullptr;
    m_nOffset = 0;
    m_nCapacity = 0;
}

// Linux Civ6 VA 0x3c3d796
void MemoryBuffer::Append(const void* bytes, size_t count) {
    if (m_nOffset + count <= m_nCapacity) {
        memcpy(m_pBytes + m_nOffset, bytes, count);
        m_nOffset += count;
    }
}

// Linux Civ6 VA 0x3c3d7c6
void MemoryBuffer::AppendZeros(size_t count) {
    if (m_nOffset + count <= m_nCapacity) {
        memclear_local(m_pBytes + m_nOffset, count);
        m_nOffset += count;
    }
}

// Linux Civ6 VA 0x3c3d7f6
bool MemoryBuffer::Reallocate(size_t capacity) {
    if (capacity == 0) return true;
    if (!m_pAlloc) return false;
    m_nOffset = 0;
    if (m_nCapacity < capacity) {
        m_nCapacity = capacity;
        m_pAlloc->Free(m_pBytes);
        m_pBytes = static_cast<byte*>(m_pAlloc->Allocate(m_nCapacity, 16));
    }
    return m_pBytes != nullptr;
}

// Linux Civ6 VA 0x3c3d84e
bool MemoryBuffer::GrowToFit(size_t capacity) {
    if (m_nCapacity >= capacity) return true;
    if (!m_pAlloc) return false;
    byte* bytes = static_cast<byte*>(m_pAlloc->Allocate(capacity, 16));
    if (!bytes) return false;
    if (m_pBytes) {
        memcpy(bytes, m_pBytes, m_nOffset);
        m_pAlloc->Free(m_pBytes);
    }
    m_nCapacity = capacity;
    m_pBytes = bytes;
    return true;
}

// Linux Civ6 VA 0x3c3d8be
bool MemoryBuffer::GrowToFit(size_t capacity, size_t alignment) {
    if (alignment == 0) return GrowToFit(capacity);
    if (m_nCapacity >= capacity && reinterpret_cast<size_t>(m_pBytes) % alignment == 0) return true;
    if (!m_pAlloc) return false;
    byte* bytes = static_cast<byte*>(m_pAlloc->Allocate(capacity, alignment));
    if (!bytes) return false;
    memcpy(bytes, m_pBytes, m_nOffset);
    m_pAlloc->Free(m_pBytes);
    m_nCapacity = capacity;
    m_pBytes = bytes;
    return true;
}

} // namespace Platform
