#pragma once

#include "Civ6/Src/GameCore/Interfaces/GameCore_IGameGreatPeople.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameGreatPeople_Reflection.h"
#include "CivTech/Libs/Types/Types_GUID.h"
namespace GameCore::Interfaces {
inline ::Types::GUID IGameGreatPeople1::GetInterfaceId() {
    static const ::Types::GUID id = {0xdc0f46fc, 0x60fb, 0x4a85,
            {0xb3, 0x46, 0xb4, 0x81, 0x0c, 0xbd, 0x05, 0x28}};
    return id;
}
}
