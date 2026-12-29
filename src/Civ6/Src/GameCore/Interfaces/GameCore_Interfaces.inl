#pragma once

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "CivTech/Libs/Types/Types_GUID.h"
namespace GameCore::Interfaces {
inline ::Types::GUID ICvUnknown::GetInterfaceId() {
    static const ::Types::GUID id = {0xd70014ae, 0xd960, 0x4668,
            {0xbd, 0x97, 0x88, 0xa9, 0xc5, 0xb3, 0x6b, 0x9a}};
    return id;
}
}
