#pragma once

#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerVisibility.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_GUID.h"
namespace GameCore::Interfaces {
inline ::Types::GUID IPlayerVisibility1::GetInterfaceId() {
    static const ::Types::GUID id = {0x846d67d1, 0x63bd, 0x4607,
            {0xb9, 0xf6, 0x37, 0xcf, 0xc3, 0xe9, 0x3c, 0xbf}};
    return id;
}
}
