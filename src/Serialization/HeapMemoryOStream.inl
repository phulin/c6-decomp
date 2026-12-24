#pragma once

#include "Serialization/HeapMemoryOStream.hpp"
#include "Platform/HeapAllocator.inl"

namespace Serialization {

// Linux XP2 RVA 0x2c02570 (implicit deleting destructor)
// Linux XP2 RVA 0x2bfd0b0
template<Platform::eMPoolType Pool, unsigned Tag, std::size_t InitialSize>
HeapMemoryOStream<Pool, Tag, InitialSize>::HeapMemoryOStream() {
    m_kBuffer.Init(&m_memoryAlloc, InitialSize);
}

} // namespace Serialization
