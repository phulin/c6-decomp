#pragma once
#include "Civ6/Src/GameCore/Interfaces/GameCore_IGameAsynch.h"
#include "CivTech/Libs/Types/Types_GUID.h"
namespace GameCore::Interfaces {
inline ::Types::GUID IGameAsynch1::GetInterfaceId() {
    static const ::Types::GUID id = {0xc20575a9, 0xda08, 0x4ec3,
            {0xaf, 0xb2, 0xf1, 0x6a, 0xe2, 0xbc, 0x34, 0xbd}};
    return id;
}
}
