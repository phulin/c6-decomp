#include "Platform/MemoryBuffer.hpp"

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
