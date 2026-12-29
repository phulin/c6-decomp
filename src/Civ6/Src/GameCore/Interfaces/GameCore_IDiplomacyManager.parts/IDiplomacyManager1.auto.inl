#pragma once
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDiplomacyManager.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "CivTech/Libs/Types/Types_GUID.h"
namespace GameCore::Interfaces {
inline ::Types::GUID IDiplomacyManager1::GetInterfaceId() {
    static const ::Types::GUID id = {0x702240e9, 0xf75b, 0x4088,
            {0x85, 0xef, 0x57, 0xce, 0x52, 0x2d, 0xdf, 0x9e}};
    return id;
}
}
