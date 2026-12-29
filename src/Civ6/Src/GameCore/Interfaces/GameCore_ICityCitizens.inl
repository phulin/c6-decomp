#pragma once

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityCitizens.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_GUID.h"
namespace GameCore::Interfaces {
inline ::Types::GUID ICityCitizens1::GetInterfaceId() {
    static const ::Types::GUID id = {0xacb292c2, 0xddd9, 0x4262,
            {0x99, 0xf4, 0xd3, 0x20, 0xde, 0x86, 0x33, 0x75}};
    return id;
}
}
