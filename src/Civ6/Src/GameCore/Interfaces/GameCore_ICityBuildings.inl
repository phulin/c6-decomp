#pragma once

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityBuildings.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_CityBuildings_Reflection.h"
#include "CivTech/Libs/Types/Types_GUID.h"
namespace GameCore::Interfaces {
inline ::Types::GUID ICityBuildings1::GetInterfaceId() {
    static const ::Types::GUID id = {0x0dfedb28, 0xce00, 0x41c4,
            {0x92, 0xb8, 0x1e, 0xf8, 0xd9, 0x78, 0xf4, 0x0a}};
    return id;
}
}
