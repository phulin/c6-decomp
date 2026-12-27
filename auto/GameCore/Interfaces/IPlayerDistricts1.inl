#pragma once
#include "GameCore/Interfaces/IPlayerDistricts1.hpp"
#include "GameCore/Interfaces/IDistrict1.hpp"
#include "Types/guid_t.hpp"
namespace GameCore::Interfaces {
inline ::Types::GUID IPlayerDistricts1::GetInterfaceId() {
    static const ::Types::GUID id = {0xb62c440b, 0xc44d, 0x4bba,
            {0xa7, 0x22, 0x7c, 0xdf, 0x58, 0xcd, 0x84, 0x59}};
    return id;
}
}
