#pragma once
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerVisibilityManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerVisibility.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_GUID.h"
namespace GameCore::Interfaces {
inline ::Types::GUID IPlayerVisibilityManager1::GetInterfaceId() {
    static const ::Types::GUID id = {0x1585d10b, 0x80ea, 0x4c4c,
            {0x91, 0x46, 0x21, 0xef, 0xc0, 0x9d, 0x03, 0xcf}};
    return id;
}
}
