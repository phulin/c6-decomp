#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Common/Platform_MemoryBuffer.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

namespace Serialization {

// Civ6 VA 0x3c54316 installs the vptr and constructs MemoryBuffer at
// +8. XP2 HeapMemoryOStream::m_memoryAlloc follows it at +0x28.
// Field name, access and GetBytes pointer qualifiers are inferred.
// The nonvirtual API is partial.
class MemoryOStream : public OStream {
public:
    MemoryOStream();
    MemoryOStream(void*, std::size_t);
    MemoryOStream(Platform::Allocator&, std::size_t);
    // XP2 declaration 0x2a46cb0
    ~MemoryOStream() override= default;
    bool IsOpen() const override;
    std::size_t GetOffset() const override;
    void SetOffset(std::size_t) override;
    int Write(const void*, std::size_t) override;
    int Write(const Platform::MemoryBuffer&) override;
    // XP2 declaration 0x2c02590
    bool IsMemoryStream() const override;

    const unsigned char* GetBytes() const;
    void Open(void*, std::size_t);
    void Open(Platform::Allocator&, std::size_t);

protected:
    Platform::MemoryBuffer m_kBuffer;
};

C6_ASSERT(sizeof(MemoryOStream) == 0x28);

} // namespace Serialization

namespace Serialization {

// Linux XP2 RVA 0x2c02590
inline bool MemoryOStream::IsMemoryStream() const { return true; }

} // namespace Serialization
