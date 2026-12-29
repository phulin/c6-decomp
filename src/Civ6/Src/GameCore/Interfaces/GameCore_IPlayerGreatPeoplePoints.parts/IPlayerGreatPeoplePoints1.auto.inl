#pragma once
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerGreatPeoplePoints.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerGreatPeoplePoints_Reflection.h"
#include "CivTech/Libs/Types/Types_GUID.h"
namespace GameCore::Interfaces {
inline ::Types::GUID IPlayerGreatPeoplePoints1::GetInterfaceId() {
    static const ::Types::GUID id = {0x82f77eb0, 0x13c0, 0x483c,
            {0xb4, 0x73, 0x7e, 0x33, 0x55, 0x7d, 0xd7, 0x86}};
    return id;
}
}
