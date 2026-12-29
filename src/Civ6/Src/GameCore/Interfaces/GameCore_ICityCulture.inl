#pragma once

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityCulture.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_CityCulture_Reflection.h"
#include "CivTech/Libs/Types/Types_GUID.h"
namespace GameCore::Interfaces {
inline ::Types::GUID ICityCulture1::GetInterfaceId() {
    static const ::Types::GUID id = {0x2a86b29f, 0x3cee, 0x4ffb,
            {0x99, 0xbe, 0x59, 0x14, 0x39, 0x8b, 0x8d, 0xf8}};
    return id;
}
}
