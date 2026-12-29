#pragma once
#include "Civ6/Src/GameCore/Interfaces/GameCore_IUnitRockBand.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitRockBand_Reflection.h"
#include "CivTech/Libs/Types/Types_GUID.h"
namespace GameCore::Interfaces {
inline ::Types::GUID IUnitRockBand1::GetInterfaceId() {
    static const ::Types::GUID id = {0x5ff62397, 0x7803, 0x4640,
            {0xa0, 0x42, 0x6a, 0x20, 0x47, 0x80, 0xb8, 0xb1}};
    return id;
}
}
