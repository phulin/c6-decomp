#pragma once
#include "GameEffects/IEmergencyInterface.hpp"
#include "Types/guid_t.hpp"
namespace GameEffects {
inline GameEffects::ModifierObjectInterfaceTypeId IEmergencyInterface::GetInterfaceTypeId() {
    static const ::Types::guid_t id = {0x4bca2f4d, 0xdee8, 0x4b20, {0xaa, 0xd9, 0xaa, 0x67, 0x2c, 0x19, 0x6d, 0xa5}};
    return id;
}
}
