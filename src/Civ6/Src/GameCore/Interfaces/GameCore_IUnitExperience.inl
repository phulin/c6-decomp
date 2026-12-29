#pragma once

#include "Civ6/Src/GameCore/Interfaces/GameCore_IUnitExperience.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitExperience_Reflection.h"
#include "CivTech/Libs/Types/Types_GUID.h"
namespace GameCore::Interfaces {
inline ::Types::GUID IUnitExperience1::GetInterfaceId() {
    static const ::Types::GUID id = {0x66f4352d, 0xc96c, 0x40e7,
            {0xad, 0x25, 0xe3, 0x31, 0x74, 0xbf, 0x26, 0x6d}};
    return id;
}
}
