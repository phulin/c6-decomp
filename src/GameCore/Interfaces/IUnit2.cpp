#include "GameCore/Interfaces/IUnit2.hpp"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c93ce0
IUnit2::IUnit2() = default;

// Linux XP2 RVA 0x2c93d30
::Types::GUID IUnit2::GetInterfaceId() {
    return {0xa6101af7, 0x7d08, 0x406b,
            {0xbf, 0x30, 0x81, 0xc9, 0xbc, 0x73, 0x3b, 0x38}};
}

// Linux XP2 RVA 0x2c93dc0
// Linux XP2 RVA 0x2c93dd0
IUnit2::~IUnit2() = default;

} // namespace GameCore::Interfaces
