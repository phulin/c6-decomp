#include "GameCore/Interfaces/ICityCulture1.hpp"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c7b700
ICityCulture1::ICityCulture1() = default;

// Linux XP2 RVA 0x2c7b720
::Types::GUID ICityCulture1::GetInterfaceId() {
    return {0x2a86b29f, 0x3cee, 0x4ffb,
            {0x99, 0xbe, 0x59, 0x14, 0x39, 0x8b, 0x8d, 0xf8}};
}

} // namespace GameCore::Interfaces
