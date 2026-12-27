#pragma once
#include "GameCore/Interfaces/IMapCities1.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "Types/guid_t.hpp"
namespace GameCore::Interfaces {
inline ::Types::GUID IMapCities1::GetInterfaceId() {
    static const ::Types::GUID id = {0x97063545, 0x7d1e, 0x4c06,
            {0x90, 0xd5, 0x66, 0x15, 0x40, 0xda, 0xa9, 0x66}};
    return id;
}
}
