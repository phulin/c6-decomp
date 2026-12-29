#include "CivTech/Libs/Crypto/Common/Crypto_Crc32.h"

#include <cstdint>

// XP2 has its own copy of the rest of this class.
namespace Crypto {

CRC::~CRC() = default;

// Linux Civ6 VA 0x39508ca
unsigned int CRC::Calc(const void* data, int length, unsigned int crc) const {
    const unsigned char* bytes = static_cast<const unsigned char*>(data);
    while (length-- != 0) crc = (crc >> 8) ^ m_table[(crc ^ *bytes++) & 0xff];
    return crc;
}

} // namespace Crypto
