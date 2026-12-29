#pragma once
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerInfluence.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerInfluence_Reflection.h"
#include "CivTech/Libs/Types/Types_GUID.h"
namespace GameCore::Interfaces {
inline ::Types::GUID IPlayerInfluence1::GetInterfaceId() {
    static const ::Types::GUID id = {0xb12f69f8, 0xc6b7, 0x4c74,
            {0x98, 0xd7, 0xa0, 0x5e, 0xfa, 0x83, 0x1f, 0xd6}};
    return id;
}
}
