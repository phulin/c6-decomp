#include "CivTech/Libs/Crypto/Common/Crypto_Crc32.h"

namespace Crypto {

// Linux Civ6 VA 0x3950850
CRC::CRC(unsigned int polynomial) : m_polynomial(polynomial) {
    InitTable(polynomial);
}

// Linux Civ6 VA 0x395085c
void CRC::InitTable(unsigned int polynomial) {
    for (unsigned int i = 0; i < 256; ++i) {
        auto crc = i;
        for (int j = 0; j < 8; ++j)
            crc = (crc >> 1) ^ ((crc & 1) ? polynomial : 0);
        m_table[i] = crc;
    }

    // The host computes the CRC of four zero bytes after filling the table.
    m_magic = UINT32_MAX;
    for (int i = 0; i < 4; ++i)
        m_magic = (m_magic >> 8) ^ m_table[m_magic & 255];
}

// Linux Civ6 VA 0x39508ee
unsigned int CRC::CalcString(const char* text, unsigned int seed) const {
    while (*text)
        seed = (seed >> 8) ^ m_table[(seed ^ static_cast<unsigned char>(*text++)) & 255];
    return seed;
}

// Linux Civ6 VA 0x39508ca
unsigned int CRC::Calc(const void* data, int length, unsigned int crc) const {
    const unsigned char* bytes = static_cast<const unsigned char*>(data);
    while (length-- != 0) crc = (crc >> 8) ^ m_table[(crc ^ *bytes++) & 0xff];
    return crc;
}

// Linux Civ6 VA 0x3950968
unsigned int CRC::CalcString(const unsigned short* text, unsigned int seed) const {
    while (*text) seed = Calc(text++, sizeof(*text), seed);
    return seed;
}

// Linux Civ6 VA 0x39509a4
unsigned int CRC::CalcString(const uint32_t* text, unsigned int seed) const {
    while (*text) seed = Calc(text++, sizeof(*text), seed);
    return seed;
}

} // namespace Crypto
