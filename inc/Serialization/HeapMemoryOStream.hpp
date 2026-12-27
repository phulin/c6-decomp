#pragma once

#include "Libraries.hpp"

#include "Platform/HeapAllocator.hpp"
#include "Platform/eMPoolType.hpp"
#include "Serialization/MemoryOStream.hpp"

namespace Serialization {

template<::Platform::eMPoolType memPool, unsigned int memTag, unsigned long long initialSize>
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
