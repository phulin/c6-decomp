#pragma once
#include "GameCore/Interfaces/IPlayerTreasury1.hpp"
#include "GameCore/PlayerTreasury/Reflection/Variants1.hpp"
#include "Types/guid_t.hpp"
namespace GameCore::Interfaces {
inline ::Types::GUID IPlayerTreasury1::GetInterfaceId() {
    static const ::Types::GUID id = {0x2990eabf, 0x790c, 0x4853,
            {0x95, 0x96, 0x5d, 0xfa, 0x01, 0x69, 0xc0, 0x3b}};
    return id;
}
}
