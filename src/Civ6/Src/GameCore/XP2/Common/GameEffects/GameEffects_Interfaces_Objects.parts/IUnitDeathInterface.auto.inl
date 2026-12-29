#pragma once
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "CivTech/Libs/Types/Types_GUID.h"
namespace GameEffects {
inline GameEffects::ModifierObjectInterfaceTypeId IUnitDeathInterface::GetInterfaceTypeId() {
    static const ::Types::guid_t id = {0x8d36ca24, 0xb5a7, 0x4134, {0xaf, 0xef, 0x01, 0xe2, 0xcd, 0xd8, 0x59, 0xcf}};
    return id;
}
}
