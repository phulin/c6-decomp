#pragma once
#include "GameCore/Interfaces/ICityBuildings1.hpp"
#include "GameCore/CityBuildings/Reflection/Variants1.hpp"
#include "Types/guid_t.hpp"
namespace GameCore::Interfaces {
inline ::Types::GUID ICityBuildings1::GetInterfaceId() {
    static const ::Types::GUID id = {0x0dfedb28, 0xce00, 0x41c4,
            {0x92, 0xb8, 0x1e, 0xf8, 0xd9, 0x78, 0xf4, 0x0a}};
    return id;
}
}
