#pragma once
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "CivTech/Libs/Types/Types_GUID.h"
namespace GameEffects {
inline GameEffects::ModifierObjectInterfaceTypeId IEmergencyInterface::GetInterfaceTypeId() {
    static const ::Types::guid_t id = {0x4bca2f4d, 0xdee8, 0x4b20, {0xaa, 0xd9, 0xaa, 0x67, 0x2c, 0x19, 0x6d, 0xa5}};
    return id;
}
}
