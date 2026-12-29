#pragma once
#include "Civ6/Src/GameCore/Interfaces/GameCore_IUnit.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IUnitExperience.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Unit_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Unit_Reflection.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Interfaces {
}
namespace GameCore::Interfaces {
inline ::Types::GUID IUnit1::GetInterfaceId() {
    static const ::Types::GUID id = {0x2ae7465d, 0x80c6, 0x48f9,
            {0x97, 0xc9, 0xc5, 0x43, 0x85, 0x90, 0x32, 0x93}};
    return id;
}
}
