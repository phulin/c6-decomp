#pragma once

#include "Civ6/Src/GameCore/Interfaces/GameCore_IFeatureLayout.h"
#include "CivTech/Libs/Types/Types_GUID.h"
namespace GameCore::Interfaces {
inline ::Types::GUID IFeatureLayout1::GetInterfaceId() {
    static const ::Types::GUID id = {0x373cbe74, 0x8261, 0x43e3,
            {0xa3, 0xa8, 0x0c, 0x45, 0x38, 0x69, 0x9d, 0x60}};
    return id;
}
}
