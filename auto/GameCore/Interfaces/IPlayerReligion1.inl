#pragma once
#include "GameCore/Interfaces/IPlayerReligion1.hpp"
#include "GameCore/PlayerReligion/Reflection/Variants1.hpp"
#include "Types/guid_t.hpp"
namespace GameCore::Interfaces {
inline ::Types::GUID IPlayerReligion1::GetInterfaceId() {
    static const ::Types::GUID id = {0x286f6972, 0x1f1a, 0x4670,
            {0xa3, 0x9e, 0x3e, 0x2d, 0x50, 0x56, 0x89, 0x26}};
    return id;
}
}
