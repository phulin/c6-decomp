#pragma once
#include "GameCore/Interfaces/IPlayerVisibility1.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Types/guid_t.hpp"
namespace GameCore::Interfaces {
inline ::Types::GUID IPlayerVisibility1::GetInterfaceId() {
    static const ::Types::GUID id = {0x846d67d1, 0x63bd, 0x4607,
            {0xb9, 0xf6, 0x37, 0xcf, 0xc3, 0xe9, 0x3c, 0xbf}};
    return id;
}
}
