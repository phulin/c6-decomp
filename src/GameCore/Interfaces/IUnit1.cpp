#include "GameCore/Interfaces/IUnit1.hpp"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c93cc0
IUnit1::IUnit1() = default;

// Linux XP2 RVA 0x2c93d00
::Types::GUID IUnit1::GetInterfaceId() {
    return {0x2ae7465d, 0x80c6, 0x48f9,
            {0x97, 0xc9, 0xc5, 0x43, 0x85, 0x90, 0x32, 0x93}};
}

// Linux XP2 RVA 0x2c93da0
// Linux XP2 RVA 0x2c93db0
IUnit1::~IUnit1() = default;

} // namespace GameCore::Interfaces
