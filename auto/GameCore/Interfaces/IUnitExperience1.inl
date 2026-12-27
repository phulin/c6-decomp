#pragma once
#include "GameCore/Interfaces/IUnitExperience1.hpp"
#include "GameCore/UnitExperience/Reflection/Variants1.hpp"
#include "Types/guid_t.hpp"
namespace GameCore::Interfaces {
inline ::Types::GUID IUnitExperience1::GetInterfaceId() {
    static const ::Types::GUID id = {0x66f4352d, 0xc96c, 0x40e7,
            {0xad, 0x25, 0xe3, 0x31, 0x74, 0xbf, 0x26, 0x6d}};
    return id;
}
}
