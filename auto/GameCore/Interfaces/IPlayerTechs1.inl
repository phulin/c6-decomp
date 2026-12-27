#pragma once
#include "GameCore/Interfaces/IPlayerTechs1.hpp"
#include "GameCore/PlayerTechs/Reflection/Variants1.hpp"
#include "Types/guid_t.hpp"
namespace GameCore::Interfaces {
inline ::Types::GUID IPlayerTechs1::GetInterfaceId() {
    static const ::Types::GUID id = {0xfb402030, 0x68c7, 0x4c09,
            {0x80, 0xe4, 0xfa, 0xb3, 0x56, 0xac, 0x4c, 0x9d}};
    return id;
}
}
