#pragma once
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerReligion.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerReligion_Reflection.h"
#include "CivTech/Libs/Types/Types_GUID.h"
namespace GameCore::Interfaces {
inline ::Types::GUID IPlayerReligion1::GetInterfaceId() {
    static const ::Types::GUID id = {0x286f6972, 0x1f1a, 0x4670,
            {0xa3, 0x9e, 0x3e, 0x2d, 0x50, 0x56, 0x89, 0x26}};
    return id;
}
}
