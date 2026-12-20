#pragma once

#include "Platform/Allocator.hpp"
#include "Platform/MemoryBuffer.hpp"
#include "Serialization/Stream.hpp"

#include <ostream>
#include <streambuf>

namespace Platform {
enum eMPoolType : unsigned { c_eMPoolGameCore = 51 };
}

namespace Serialization {

// Adapt writes through OStream::bytes to the same buffer as primitive writes.
class MemoryOStream : public OStream, private std::streambuf {
public:
    MemoryOStream();
    virtual ~MemoryOStream();
    virtual bool IsMemoryStream() const;
    int Write(const void*, std::size_t);
    const unsigned char* GetBytes() const;
    std::size_t GetOffset() const;

protected:
    Platform::MemoryBuffer m_kBuffer;

private:
    std::ostream sink;
    int_type overflow(int_type) override;
    std::streamsize xsputn(const char*, std::streamsize) override;
};

// Keep the allocator alive through the buffer's destructor.
template<Platform::eMPoolType Pool, unsigned Tag, std::size_t Capacity>
class HeapMemoryOStream : private Platform::HeapAllocator<Pool, Tag>, public MemoryOStream {
public:
    // Linux XP2 RVA 0x2bfd0b0
    HeapMemoryOStream() {
        m_kBuffer.Init(static_cast<Platform::HeapAllocator<Pool, Tag>*>(this), Capacity);
    }

    // Linux XP2 RVA 0x2c02570
    ~HeapMemoryOStream() override = default;
};

} // namespace Serialization
