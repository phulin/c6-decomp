#pragma once
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "CivTech/Libs/Types/Types_GUID.h"
namespace GameCore::Interfaces {
inline ::Types::GUID IEngineUtility1::GetInterfaceId() {
    static const ::Types::GUID id = {0x27ce99c2, 0x78a8, 0x41d5,
            {0x91, 0xa2, 0x56, 0x7c, 0x08, 0x3e, 0x47, 0xaf}};
    return id;
}
}
