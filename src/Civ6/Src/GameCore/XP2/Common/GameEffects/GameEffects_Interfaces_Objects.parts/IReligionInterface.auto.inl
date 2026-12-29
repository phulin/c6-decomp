#pragma once
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "CivTech/Libs/Types/Types_GUID.h"
namespace GameEffects {
inline GameEffects::ModifierObjectInterfaceTypeId IReligionInterface::GetInterfaceTypeId() {
    static const ::Types::guid_t id = {0x5fc363c4, 0xe394, 0x45a4, {0xa4, 0x3f, 0xed, 0x3d, 0x35, 0x08, 0xa2, 0x98}};
    return id;
}
}
