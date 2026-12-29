#pragma once
#include "Civ6/Src/GameCore/Interfaces/GameCore_IMapTerrain.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Map_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Map_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/Libs/Types/Types_GUID.h"
namespace GameCore::Interfaces {
inline ::Types::GUID IMapTerrainManager1::GetInterfaceId() {
    static const ::Types::GUID id = {0x02ab5a84, 0x94a0, 0x4cf9,
            {0xaf, 0xc3, 0xf0, 0xc6, 0x51, 0xa4, 0xd2, 0xe4}};
    return id;
}
}
