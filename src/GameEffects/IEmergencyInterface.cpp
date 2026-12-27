#include "GameEffects/IEmergencyInterface.hpp"
#include "Types/guid_t.hpp"
#include "au/GameEffects/IEmergencyInterface.cpp.h"

namespace GameEffects {

// Linux XP2 RVA 0x25672b0
GameEffects::ModifierObjectInterfaceTypeId IEmergencyInterface::GetInterfaceTypeId() {
    return {0x4bca2f4d, 0xdee8, 0x4b20, {0xaa, 0xd9, 0xaa, 0x67, 0x2c, 0x19, 0x6d, 0xa5}};
}

} // namespace GameEffects
