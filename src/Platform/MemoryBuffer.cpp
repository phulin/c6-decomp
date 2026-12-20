#include "Platform/MemoryBuffer.hpp"
#include "Platform/Allocator.hpp"

#include <cstring>

namespace Platform {

// Linux Civ6 VA 0x3c3d500
MemoryBuffer::MemoryBuffer()
    : m_pBytes(nullptr), m_nOffset(0), m_nCapacity(0), m_pAlloc(nullptr) {}

// Linux Civ6 VA 0x3c3d5e0
MemoryBuffer::~MemoryBuffer() {
    if (m_pAlloc) m_pAlloc->Free(m_pBytes);
}

// Linux Civ6 VA 0x3c3d638
void MemoryBuffer::Init(Allocator* allocator, std::size_t capacity) {
    if (m_pAlloc) m_pAlloc->Free(m_pBytes);
    // Leave the owner empty if the simulator allocator throws.
    m_pAlloc = nullptr;
    m_pBytes = nullptr;
    m_nOffset = m_nCapacity = 0;
    if (capacity) m_pBytes = static_cast<unsigned char*>(allocator->Allocate(capacity, 16));
    m_nCapacity = capacity;
    m_pAlloc = allocator;
}

// Linux Civ6 VA 0x3c3d84e
bool MemoryBuffer::GrowToFit(std::size_t capacity) {
    if (capacity <= m_nCapacity) return true;
    if (!m_pAlloc) return false;
    auto* data = static_cast<unsigned char*>(m_pAlloc->Allocate(capacity, 16));
    if (!data) return false;
    if (m_pBytes) {
        std::memcpy(data, m_pBytes, m_nOffset);
        m_pAlloc->Free(m_pBytes);
    }
    m_nCapacity = capacity;
    m_pBytes = data;
    return true;
}

// Linux Civ6 VA 0x3c3d796
void MemoryBuffer::Append(const void* data, std::size_t size) {
    if (size && size <= m_nCapacity - m_nOffset) {
        std::memcpy(m_pBytes + m_nOffset, data, size);
        m_nOffset += size;
    }
}

} // namespace Platform
