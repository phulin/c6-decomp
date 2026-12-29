#pragma once
#include "Civ6/Src/GameCore/Interfaces/GameCore_IMap.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IMapCities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IMapUnits.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlot.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Map_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Map_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Map_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_GUID.h"
namespace GameCore::Interfaces {
inline ::Types::GUID IMap1::GetInterfaceId() {
    static const ::Types::GUID id = {0x0391da0d, 0x0158, 0x492b,
            {0xbf, 0x5d, 0xe9, 0x32, 0x82, 0x7f, 0x40, 0x37}};
    return id;
}
}
