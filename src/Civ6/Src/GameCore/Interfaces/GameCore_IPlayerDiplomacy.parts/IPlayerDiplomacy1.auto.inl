#pragma once
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerDiplomacy.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerDiplomacy_Reflection.h"
#include "CivTech/Libs/Types/Types_GUID.h"
namespace GameCore::Interfaces {
inline ::Types::GUID IPlayerDiplomacy1::GetInterfaceId() {
    static const ::Types::GUID id = {0x3cb43b23, 0x5f6e, 0x4a5d,
            {0x80, 0x0d, 0x4f, 0x6f, 0xf3, 0x53, 0x81, 0x02}};
    return id;
}
}
