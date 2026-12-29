#pragma once

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityPower.h"
#include "CivTech/Libs/Types/Types_GUID.h"
namespace GameCore::Interfaces {
inline ::Types::GUID ICityPower1::GetInterfaceId() {
    static const ::Types::GUID id = {0x33409f3d, 0x6912, 0x4830,
            {0x9b, 0x59, 0x2e, 0xe2, 0xaa, 0x68, 0x0c, 0x02}};
    return id;
}
}
