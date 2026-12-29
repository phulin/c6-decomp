#pragma once
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerTechs.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerTechs_Reflection.h"
#include "CivTech/Libs/Types/Types_GUID.h"
namespace GameCore::Interfaces {
inline ::Types::GUID IPlayerTechs1::GetInterfaceId() {
    static const ::Types::GUID id = {0xfb402030, 0x68c7, 0x4c09,
            {0x80, 0xe4, 0xfa, 0xb3, 0x56, 0xac, 0x4c, 0x9d}};
    return id;
}
}
