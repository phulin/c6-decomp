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

// Linux XP2 RVA 0x2c02590
inline bool MemoryOStream::IsMemoryStream() const { return true; }

// Civ6 VA 0x3c5405c installs the vptr and constructs MemoryBuffer at
// +8. The virtual interface follows 0x53cc710. Field name and access
// are inferred from the corresponding output stream.
class MemoryIStream : public IStream {
public:
    MemoryIStream();
    MemoryIStream(const void*, std::size_t);
    explicit MemoryIStream(const Platform::MemoryBuffer&);
    ~MemoryIStream() override;
    bool IsOpen() const override;
    std::size_t GetSize() const override;
    std::size_t GetOffset() const override;
    void SetOffset(std::size_t) override;
    void Read(const ReadRequest&, Platform::Allocator&, bool) override;
    void Read(const ReadRequest&, void*, std::size_t) override;
    void Read(const ReadRequest&, Platform::MemoryBuffer&, bool) override;
    void Block() override;
    void Recieve(unsigned int) override;
    unsigned int OutstandingRequests() override;
    bool IsMemoryStream() const override;

    void Open(const void*, std::size_t);
    void Open(const Platform::MemoryBuffer&);
    const unsigned char* GetBytes() const;

protected:
    Platform::MemoryBuffer m_kBuffer;
};

C6_ASSERT(sizeof(MemoryIStream) == 0x28);

} // namespace Serialization
