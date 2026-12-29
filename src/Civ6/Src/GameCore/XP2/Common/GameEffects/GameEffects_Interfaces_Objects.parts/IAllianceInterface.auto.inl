#pragma once
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "CivTech/Libs/Types/Types_GUID.h"
namespace GameEffects {
inline GameEffects::ModifierObjectInterfaceTypeId IAllianceInterface::GetInterfaceTypeId() {
    static const ::Types::guid_t id = {0x9e5242bb, 0x895d, 0x4330, {0x94, 0x49, 0x31, 0xe4, 0xd9, 0xad, 0x69, 0xfe}};
    return id;
}
}
