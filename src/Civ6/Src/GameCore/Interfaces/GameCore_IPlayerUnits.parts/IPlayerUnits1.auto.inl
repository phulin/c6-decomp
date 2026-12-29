#pragma once
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerUnits.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IUnit.h"
#include "CivTech/Libs/Types/Types_GUID.h"
namespace GameCore::Interfaces {
inline ::Types::GUID IPlayerUnits1::GetInterfaceId() {
    static const ::Types::GUID id = {0xac276894, 0xeece, 0x407e,
            {0x9f, 0x05, 0x7b, 0xb6, 0x16, 0x49, 0x0b, 0x7b}};
    return id;
}
}
