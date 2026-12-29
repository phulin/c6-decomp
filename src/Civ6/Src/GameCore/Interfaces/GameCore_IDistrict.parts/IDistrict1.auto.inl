#pragma once
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDistrict.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_District_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_District_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Interfaces {
inline ::Types::GUID IDistrict1::GetInterfaceId() {
    static const ::Types::GUID id = {0x66c9939b, 0x1248, 0x450c,
            {0x9d, 0x0d, 0xe8, 0x8a, 0x36, 0xc5, 0x1d, 0xd4}};
    return id;
}
}
