#pragma once
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDefinitions.h"
#include "CivTech/Libs/Types/Types_GUID.h"
namespace GameCore::Interfaces {
inline ::Types::GUID IDefinitions2::GetInterfaceId() {
    static const ::Types::GUID id = {0x53a1c1f0, 0x4f86, 0x4b0d,
            {0xa6, 0xd6, 0x9d, 0xff, 0xba, 0x0a, 0xf3, 0x22}};
    return id;
}
}
