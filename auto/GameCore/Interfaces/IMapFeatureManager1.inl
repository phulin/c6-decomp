#pragma once
#include "GameCore/Interfaces/IMapFeatureManager1.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Localization/String.hpp"
#include "Types/guid_t.hpp"
namespace GameCore::Interfaces {
inline ::Types::GUID IMapFeatureManager1::GetInterfaceId() {
    static const ::Types::GUID id = {0x9ac1e6dd, 0x06bd, 0x4a3b,
            {0xb8, 0x8c, 0x20, 0xe1, 0x31, 0x66, 0x31, 0x73}};
    return id;
}
}
