#pragma once
#include "Civ6/Src/GameCore/Interfaces/GameCore_IMapRiverManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Map_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "CivTech/Libs/Types/Types_GUID.h"
namespace GameCore::Interfaces {
inline ::Types::GUID IMapRiverManager1::GetInterfaceId() {
    static const ::Types::GUID id = {0x45e2721e, 0xc87e, 0x4421,
            {0x88, 0x1c, 0x88, 0xbf, 0x1b, 0x63, 0xc3, 0x38}};
    return id;
}
}
