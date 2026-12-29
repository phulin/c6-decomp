#pragma once

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityReligion.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/Libs/Types/Types_GUID.h"
namespace GameCore::Interfaces {
inline ::Types::GUID ICityReligion1::GetInterfaceId() {
    static const ::Types::GUID id = {0x9abbb582, 0xc22c, 0x4ded,
            {0xa4, 0x16, 0x55, 0x3b, 0x0a, 0xbe, 0xe1, 0x7d}};
    return id;
}
}
