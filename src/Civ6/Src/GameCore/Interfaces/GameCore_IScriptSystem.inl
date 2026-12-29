#pragma once

#include "Civ6/Src/GameCore/Interfaces/GameCore_IScriptSystem.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICity.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDistrict.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlot.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IUnit.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Interfaces {
inline ::Types::GUID IScriptSystemUtility1::GetInterfaceId() {
    static const ::Types::GUID id = {0xc6d97ecb, 0x78f6, 0x4fff,
            {0x87, 0x77, 0x26, 0x75, 0x49, 0xdd, 0x73, 0xbb}};
    return id;
}
}
