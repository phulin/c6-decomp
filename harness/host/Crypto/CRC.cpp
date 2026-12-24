#include "Crypto/CRC.hpp"

#include <cstdint>

// XP2 has its own copy of the rest of this class.
namespace Crypto {

// Linux Civ6 VA 0x39508ca
unsigned int CRC::Calc(const void* data, int length, unsigned int crc) const {
    const unsigned char* bytes = static_cast<const unsigned char*>(data);
    while (length-- != 0) crc = (crc >> 8) ^ m_table[(crc ^ *bytes++) & 0xff];
    return crc;
}

// Linux Civ6 VA 0x3950916
unsigned int CRC::CalcString(const wchar_t* text, unsigned int crc) const {
    while (const std::uint32_t value = *text++) {
        crc = (crc >> 8) ^ m_table[(crc & 0xff) ^ (value & 0xff)];
        crc = (crc >> 8) ^ m_table[(crc & 0xff) ^ ((value >> 8) & 0xff)];
        crc = (crc >> 8) ^ m_table[(crc & 0xff) ^ ((value >> 16) & 0xff)];
        crc = (crc >> 8) ^ m_table[(crc ^ (value >> 24)) & 0xff];
    }
    return crc;
}

// Linux Civ6 VA 0x3950968
unsigned int CRC::CalcString(const unsigned short* text, unsigned int crc) const {
    while (const std::uint32_t value = *text++) {
        crc = (crc >> 8) ^ m_table[(crc & 0xff) ^ (value & 0xff)];
        crc = (crc >> 8) ^ m_table[(crc ^ (value >> 8)) & 0xff];
    }
    return crc;
}

// Linux Civ6 VA 0x39509a4
unsigned int CRC::CalcString(const std::uint32_t* text, unsigned int crc) const {
    while (const std::uint32_t value = *text++) {
        crc = (crc >> 8) ^ m_table[(crc & 0xff) ^ (value & 0xff)];
        crc = (crc >> 8) ^ m_table[(crc & 0xff) ^ ((value >> 8) & 0xff)];
        crc = (crc >> 8) ^ m_table[(crc & 0xff) ^ ((value >> 16) & 0xff)];
        crc = (crc >> 8) ^ m_table[(crc ^ (value >> 24)) & 0xff];
    }
    return crc;
}

} // namespace Crypto
