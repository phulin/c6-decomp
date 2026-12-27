#pragma once
#include "GameCore/Interfaces/IPlayerDiplomacy2.hpp"
#include "Types/guid_t.hpp"
namespace GameCore::Interfaces {
inline ::Types::GUID IPlayerDiplomacy2::GetInterfaceId() {
    static const ::Types::GUID id = {0xc11f2e25, 0x23c0, 0x43ff,
            {0x99, 0x2e, 0x67, 0x27, 0xc0, 0xfd, 0xcb, 0x6e}};
    return id;
}
}
