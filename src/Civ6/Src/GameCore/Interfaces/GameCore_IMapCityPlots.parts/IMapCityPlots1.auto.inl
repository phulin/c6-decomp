#pragma once
#include "Civ6/Src/GameCore/Interfaces/GameCore_IMapCityPlots.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_GUID.h"
namespace GameCore::Interfaces {
inline ::Types::GUID IMapCityPlots1::GetInterfaceId() {
    static const ::Types::GUID id = {0x075ccd12, 0xaa65, 0x4496,
            {0xa6, 0x5d, 0xca, 0x7f, 0x12, 0xcf, 0x64, 0xfd}};
    return id;
}
}
