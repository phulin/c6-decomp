#pragma once

#include "Serialization/Stream.hpp"

#include <array>
#include <stdexcept>

namespace Serialization {

template<unsigned BITS>
class Bitfield {
    std::array<unsigned char, (BITS + 7) / 8> m_kBits;
    unsigned m_uiCount;

public:
    // Linux XP2 RVA 0x2bcab00
    Bitfield() : m_uiCount(0) { Clear(); }

    // Linux XP2 RVA 0x2bcae90
    void Clear() { m_kBits.fill(0); }

    // Linux XP2 RVA 0x2bcab10
    void Add(bool value) {
        if (m_uiCount >= BITS) throw std::out_of_range("bitfield full");
        auto& byte = m_kBits[m_uiCount / 8];
        const unsigned mask = 1u << (m_uiCount % 8);
        byte = (byte & ~mask) | (value ? mask : 0);
        ++m_uiCount;
    }

    // Linux XP2 RVA 0x2bcab50
    void Write(OStream& out) {
        for (const auto& byte : m_kBits) out << byte;
    }

    // Linux XP2 RVA 0x2bcabb0
    void Read(IStream& in, unsigned bits) {
        Clear();
        for (unsigned i = 0; i < (bits + 7) / 8; ++i) {
            unsigned char byte{};
            in >> byte;
            if (i < m_kBits.size()) m_kBits[i] = byte;
        }
        m_uiCount = 0;
    }

    // Linux XP2 RVA 0x2bcac20
    bool GetNext() {
        if (m_uiCount >= BITS) throw std::out_of_range("bitfield exhausted");
        const unsigned i = m_uiCount++;
        return (m_kBits[i / 8] & (1u << (i % 8))) != 0;
    }
};

} // namespace Serialization
