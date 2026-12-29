#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Common/Platform_MemoryBuffer.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"

#include "CivTech/Libs/Platform/Common/Platform_MemoryBuffer.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"

namespace Serialization {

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
