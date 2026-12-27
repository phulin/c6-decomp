#pragma once
#include "GameCore/Interfaces/ICityCitizens1.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Types/guid_t.hpp"
namespace GameCore::Interfaces {
inline ::Types::GUID ICityCitizens1::GetInterfaceId() {
    static const ::Types::GUID id = {0xacb292c2, 0xddd9, 0x4262,
            {0x99, 0xf4, 0xd3, 0x20, 0xde, 0x86, 0x33, 0x75}};
    return id;
}
}
