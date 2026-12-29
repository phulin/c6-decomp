#pragma once
#include "Civ6/Src/GameCore/Interfaces/GameCore_IUnit.h"
#include "CivTech/Libs/Types/Types_GUID.h"
namespace GameCore::Interfaces {
}
namespace GameCore::Interfaces {
inline ::Types::GUID IUnit2::GetInterfaceId() {
    static const ::Types::GUID id = {0xa6101af7, 0x7d08, 0x406b,
            {0xbf, 0x30, 0x81, 0xc9, 0xbc, 0x73, 0x3b, 0x38}};
    return id;
}
}
