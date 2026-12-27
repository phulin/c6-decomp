#pragma once
#include "GameCore/Interfaces/IMapTerrainManager1.hpp"
#include "GameCore/Map/Reflection/CoastalLowLand1.hpp"
#include "GameCore/Map/Reflection/CoastalLowLandProtection1.hpp"
#include "GameCore/Player/CityID.hpp"
#include "Types/guid_t.hpp"
namespace GameCore::Interfaces {
inline ::Types::GUID IMapTerrainManager1::GetInterfaceId() {
    static const ::Types::GUID id = {0x02ab5a84, 0x94a0, 0x4cf9,
            {0xaf, 0xc3, 0xf0, 0xc6, 0x51, 0xa4, 0xd2, 0xe4}};
    return id;
}
}
