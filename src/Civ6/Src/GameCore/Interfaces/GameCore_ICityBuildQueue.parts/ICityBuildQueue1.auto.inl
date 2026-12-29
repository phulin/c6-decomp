#pragma once
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityBuildQueue.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_CityBuildQueue_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_GUID.h"
namespace GameCore::Interfaces {
inline ::Types::GUID ICityBuildQueue1::GetInterfaceId() {
    static const ::Types::GUID id = {0xbc215aaa, 0xab5c, 0x4d8b,
            {0xb6, 0x23, 0x9a, 0x1d, 0xab, 0x55, 0x2e, 0xe5}};
    return id;
}
}
