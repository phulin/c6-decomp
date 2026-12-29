#pragma once
#include "Civ6/Src/GameCore/Interfaces/GameCore_IUnitGreatPerson.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitGreatPerson_Reflection.h"
#include "CivTech/Libs/Types/Types_GUID.h"
namespace GameCore::Interfaces {
inline ::Types::GUID IUnitGreatPerson1::GetInterfaceId() {
    static const ::Types::GUID id = {0x301d4f08, 0x49ff, 0x4e1c,
            {0x9b, 0x56, 0xfd, 0xf5, 0xba, 0x88, 0x66, 0xcf}};
    return id;
}
}
