#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uchar.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace Serialization {

template<unsigned int BITS>
class Bitfield {
    enum { BITS_PER_BYTE = 8, BYTE_COUNT = (BITS + BITS_PER_BYTE - 1) / BITS_PER_BYTE };
    uchar m_kBits[BYTE_COUNT];
    uint m_uiCount;
public:
    // XP2 declaration 0x2bcab00
    Bitfield();
    // XP2 declaration 0x2bcae90
    void Clear();
    // XP2 declaration 0x2bcab10
    void Add(bool bBit);
    bool GetAt(uint) const;
    // XP2 declaration 0x2bcac20
    bool GetNext();
    // XP2 declaration 0x2bcabb0
    void Read(::Serialization::IStream & loadFrom, uint uiBitsToRead);
    // XP2 declaration 0x2bcab50
    void Write(::Serialization::OStream & saveTo);
};

} // namespace Serialization
