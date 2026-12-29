#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Platform { class Allocator; }
namespace Platform { class MemoryBuffer; }

#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int16.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int64.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uchar.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/word.hpp"

namespace Serialization {

// Partial DWARF interface. Object layout unknown.
class IStream {
    void ReadObject(uint64& value);
public:
    struct ReadRequest;
    virtual ~IStream() {}
    virtual bool IsOpen() const = 0;
    virtual size_t GetSize() const = 0;
    virtual size_t GetOffset() const = 0;
    virtual void SetOffset(size_t) = 0;
    virtual void Read(const ReadRequest&, ::Platform::Allocator&, bool) = 0;
    virtual void Read(const ReadRequest&, void*, size_t) = 0;
    virtual void Read(const ReadRequest&, ::Platform::MemoryBuffer&, bool) = 0;
    virtual void Block() = 0;
    virtual void Recieve(unsigned int) = 0;
    virtual unsigned int OutstandingRequests() = 0;
    virtual bool IsMemoryStream() const;
    // Civ6 0x396a6f0. XP2 does not call it.
    void Skip(size_t);
    struct ReadRequest {
        // Clang 6 widens this as unsigned. VS2015 uses a signed enum
        // and extends the sentinel to all 64 bits.
        enum { START_AT_CURRENT_OFFSET = 0xffffffff };
        using Callback = fastdelegate::FastDelegate1<::Platform::MemoryBuffer &, void>;
        size_t m_uiStart;
        size_t m_uiSize;
        size_t m_uiAlignment;
        ::Serialization::IStream::ReadRequest::Callback m_Callback;
        // XP2 declaration 0x1fcdb20
        ReadRequest(size_t uiSize, size_t uiAlignment)
            : m_uiStart(static_cast<size_t>(START_AT_CURRENT_OFFSET)), m_uiSize(uiSize), m_uiAlignment(uiAlignment) {}
    };
public:
    // XP2 declaration 0x2d25360
    size_t GetSizeLeft() const;
protected:
    // XP2 declaration 0x1fe81a0
    void ReadObject(bool & value);
    // XP2 declaration 0x1fcdbb0
    void ReadObject(uint & value);
    // XP2 declaration 0x2bc8400
    void ReadObject(char & value);
    // XP2 declaration 0x2635060
    void ReadObject(uchar & value);
    // XP2 declaration 0x26369b0
    void ReadObject(word & value);
    // XP2 declaration 0x21449c0
    void ReadObject(int16 & value);
    // XP2 declaration 0x1fcdad0
    void ReadObject(int32 & value);
    // XP2 declaration 0x2addfe0
    void ReadObject(int64 & value);
    // XP2 declaration 0x2009400
    void ReadObject(float & value);
    // XP2 declaration 0x2d51690
    void ReadObject(double & value);
public:
    // XP2 declaration 0x1fcc1a0
    // XP2 declaration 0x1fcc1c0
    // XP2 declaration 0x1fe2000
    // XP2 declaration 0x20093f0
    // XP2 declaration 0x2144990
    // XP2 declaration 0x24304e0
    // XP2 declaration 0x2430920
    // XP2 declaration 0x2addf90
    // XP2 declaration 0x2bc83e0
    // XP2 declaration 0x2d51040
    template<class MethodT0>
    ::Serialization::IStream & operator>>(MethodT0 & kData);
};

} // namespace Serialization
