#pragma once
#include "GameCore/Interfaces/IUnitRockBand1.hpp"
#include "GameCore/UnitRockBand/Reflection/Variants1.hpp"
#include "Types/guid_t.hpp"
namespace GameCore::Interfaces {
inline ::Types::GUID IUnitRockBand1::GetInterfaceId() {
    static const ::Types::GUID id = {0x5ff62397, 0x7803, 0x4640,
            {0xa0, 0x42, 0x6a, 0x20, 0x47, 0x80, 0xb8, 0xb1}};
    return id;
}
}
