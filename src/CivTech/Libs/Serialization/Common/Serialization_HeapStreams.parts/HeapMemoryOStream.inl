#pragma once

#include "CivTech/Libs/Serialization/Common/Serialization_HeapStreams.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/HeapAllocator.inl"

namespace Serialization {

// Linux XP2 RVA 0x2c02570 (implicit deleting destructor)
// Linux XP2 RVA 0x2bfd0b0
template<Platform::eMPoolType Pool, unsigned Tag, std::size_t InitialSize>
HeapMemoryOStream<Pool, Tag, InitialSize>::HeapMemoryOStream() {
    m_kBuffer.Init(&m_memoryAlloc, InitialSize);
}

} // namespace Serialization
