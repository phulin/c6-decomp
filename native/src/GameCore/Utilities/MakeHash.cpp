#include "GameCore/Utilities/MakeHash.hpp"

#include "Crypto/CRC.hpp"

namespace GameCore::Utilities {

static Crypto::CRC* s_hasher;

// Linux XP2 RVA 0x2d57760
const Crypto::CRC& GetLazyHasher() {
    if (!s_hasher)
        s_hasher = new Crypto::CRC(0xedb88320u);
    return *s_hasher;
}

// Linux XP2 RVA 0x2d577c0
unsigned int MakeHash(const char* name) {
    return GetLazyHasher().CalcString(name, UINT32_MAX);
}

} // namespace GameCore::Utilities
