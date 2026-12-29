#pragma once

#include "Civ6/Src/GameCore/Interfaces/GameCore_IYieldManager.h"
#include "CivTech/Libs/Types/Types_GUID.h"
namespace GameCore::Interfaces {
inline ::Types::GUID IYieldManager1::GetInterfaceId() {
    static const ::Types::GUID id = {0xfbdad473, 0xe342, 0x4218,
            {0xb4, 0xb7, 0x9e, 0xe4, 0x24, 0x7f, 0x8a, 0x5d}};
    return id;
}
}
