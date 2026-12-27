#pragma once
#include "GameCore/Interfaces/IFeatureLayout1.hpp"
#include "Types/guid_t.hpp"
namespace GameCore::Interfaces {
inline ::Types::GUID IFeatureLayout1::GetInterfaceId() {
    static const ::Types::GUID id = {0x373cbe74, 0x8261, 0x43e3,
            {0xa3, 0xa8, 0x0c, 0x45, 0x38, 0x69, 0x9d, 0x60}};
    return id;
}
}
