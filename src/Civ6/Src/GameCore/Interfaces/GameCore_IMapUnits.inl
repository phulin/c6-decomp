#pragma once

#include "Civ6/Src/GameCore/Interfaces/GameCore_IMapUnits.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/Libs/Types/Types_GUID.h"
namespace GameCore::Interfaces {
inline ::Types::GUID IMapUnits1::GetInterfaceId() {
    static const ::Types::GUID id = {0xee392216, 0xe150, 0x4ba4,
            {0xbc, 0x71, 0xf5, 0xba, 0x7f, 0x68, 0x0d, 0xe4}};
    return id;
}
}
