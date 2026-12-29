#pragma once
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerCities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICity.h"
#include "CivTech/Libs/Types/Types_GUID.h"
namespace GameCore::Interfaces {
inline ::Types::GUID IPlayerCities1::GetInterfaceId() {
    static const ::Types::GUID id = {0xeb356ec3, 0xeac0, 0x4a29,
            {0x83, 0xf5, 0xcf, 0xad, 0x0f, 0x4f, 0xfa, 0xf0}};
    return id;
}
}
