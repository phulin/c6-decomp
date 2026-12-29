#pragma once

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Bitfield.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

namespace Serialization {

// Linux XP2 RVA 0x2bcab00
template<unsigned BITS>
Bitfield<BITS>::Bitfield() : m_uiCount(0) {
    Clear();
}

// Linux XP2 RVA 0x2bcae90
template<unsigned BITS>
void Bitfield<BITS>::Clear() {
    for (auto& byte : m_kBits) byte = 0;
}

// Linux XP2 RVA 0x2bcab10
template<unsigned BITS>
void Bitfield<BITS>::Add(bool bit) {
    auto& byte = m_kBits[m_uiCount / BITS_PER_BYTE];
    const unsigned mask = 1u << (m_uiCount % BITS_PER_BYTE);
    byte = static_cast<uchar>((byte & ~mask) | (bit ? mask : 0u));
    ++m_uiCount;
}

// Linux XP2 RVA 0x2bcac20
template<unsigned BITS>
bool Bitfield<BITS>::GetNext() {
    const unsigned index = m_uiCount++;
    return (m_kBits[index / BITS_PER_BYTE] & (1u << (index % BITS_PER_BYTE))) != 0;
}

// Linux XP2 RVA 0x2bcabb0
template<unsigned BITS>
void Bitfield<BITS>::Read(IStream& stream, uint bitsToRead) {
    Clear();
    const unsigned bytes = (bitsToRead + BITS_PER_BYTE - 1) / BITS_PER_BYTE;
    for (unsigned i = 0; i < bytes; ++i) {
        uchar byte;
        stream.operator>>(byte);
        if (i < BYTE_COUNT) m_kBits[i] = byte;
    }
    m_uiCount = 0;
}

// Linux XP2 RVA 0x2bcab50
template<unsigned BITS>
void Bitfield<BITS>::Write(OStream& stream) {
    for (unsigned i = 0; i < BYTE_COUNT; ++i) stream.operator<<(m_kBits[i]);
}

} // namespace Serialization
