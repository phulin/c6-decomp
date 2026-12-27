#pragma once
#include "GameCore/Interfaces/IMapCityPlots1.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Types/guid_t.hpp"
namespace GameCore::Interfaces {
inline ::Types::GUID IMapCityPlots1::GetInterfaceId() {
    static const ::Types::GUID id = {0x075ccd12, 0xaa65, 0x4496,
            {0xa6, 0x5d, 0xca, 0x7f, 0x12, 0xcf, 0x64, 0xfd}};
    return id;
}
}
