#pragma once

#include "Civ6/Src/GameCore/Interfaces/GameCore_IGameNationalParks.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameNationalParks_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_GUID.h"
namespace GameCore::Interfaces {
inline ::Types::GUID IGameNationalParks1::GetInterfaceId() {
    static const ::Types::GUID id = {0xa8d6bda7, 0x1925, 0x483c,
            {0x83, 0x16, 0x32, 0x9d, 0xbd, 0x8b, 0x75, 0x97}};
    return id;
}
}
