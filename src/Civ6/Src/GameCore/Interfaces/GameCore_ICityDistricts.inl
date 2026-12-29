#pragma once

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityDistricts.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_CityDistricts_Reflection.h"
#include "CivTech/Libs/Types/Types_GUID.h"
namespace GameCore::Interfaces {
inline ::Types::GUID ICityDistricts1::GetInterfaceId() {
    static const ::Types::GUID id = {0x3f3423ba, 0x1e16, 0x4f99,
            {0xbc, 0x54, 0x07, 0xcf, 0x0e, 0x9c, 0xb7, 0x04}};
    return id;
}
}
