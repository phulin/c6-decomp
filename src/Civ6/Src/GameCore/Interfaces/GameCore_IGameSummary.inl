#pragma once

#include "Civ6/Src/GameCore/Interfaces/GameCore_IGameSummary.h"
#include "CivTech/Libs/Types/Types_GUID.h"
namespace GameCore::Interfaces {
inline ::Types::GUID IGameSummary1::GetInterfaceId() {
    static const ::Types::GUID id = {0x751fa60f, 0x4805, 0x4252,
            {0x9f, 0x9d, 0x62, 0xaa, 0x2d, 0xd6, 0xde, 0x4c}};
    return id;
}
}
