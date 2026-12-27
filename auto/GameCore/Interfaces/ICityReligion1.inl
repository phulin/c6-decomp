#pragma once
#include "GameCore/Interfaces/ICityReligion1.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "Types/guid_t.hpp"
namespace GameCore::Interfaces {
inline ::Types::GUID ICityReligion1::GetInterfaceId() {
    static const ::Types::GUID id = {0x9abbb582, 0xc22c, 0x4ded,
            {0xa4, 0x16, 0x55, 0x3b, 0x0a, 0xbe, 0xe1, 0x7d}};
    return id;
}
}
