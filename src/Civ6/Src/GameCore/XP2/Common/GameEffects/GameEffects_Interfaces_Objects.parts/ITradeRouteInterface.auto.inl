#pragma once
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "CivTech/Libs/Types/Types_GUID.h"
namespace GameEffects {
inline GameEffects::ModifierObjectInterfaceTypeId ITradeRouteInterface::GetInterfaceTypeId() {
    static const ::Types::guid_t id = {0x80a83c2a, 0x9b7f, 0x4ac8, {0xa7, 0xaa, 0x80, 0xe1, 0xe3, 0x57, 0x35, 0x2a}};
    return id;
}
}
