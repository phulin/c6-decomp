#pragma once

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityGold.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_CityGold_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_GUID.h"
namespace GameCore::Interfaces {
inline ::Types::GUID ICityGold1::GetInterfaceId() {
    static const ::Types::GUID id = {0x3656e9f4, 0x2087, 0x4c54,
            {0x98, 0xa0, 0x3f, 0xc0, 0xec, 0x62, 0xa2, 0xd8}};
    return id;
}
}
