#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/Libs/Serialization/Common/Serialization_MemoryStreams.h"

namespace Serialization {

template<::Platform::eMPoolType memPool, unsigned int memTag, std::uint64_t initialSize>
class HeapMemoryOStream : public ::Serialization::MemoryOStream {
    ::Platform::HeapAllocator<51, memTag> m_memoryAlloc;
public:
    // XP2 declaration 0x2bfd0b0
    HeapMemoryOStream();
    void SetBufferSize(size_t);
private:
    HeapMemoryOStream(const HeapMemoryOStream &);
    HeapMemoryOStream & operator=(const HeapMemoryOStream &);
};

} // namespace Serialization
