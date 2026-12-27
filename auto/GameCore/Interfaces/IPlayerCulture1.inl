#pragma once
#include "GameCore/Interfaces/IPlayerCulture1.hpp"
#include "GameCore/HashID.hpp"
#include "GameCore/PlayerCulture/Reflection/Variants1.hpp"
#include "Types/guid_t.hpp"
namespace GameCore::Interfaces {
inline ::Types::GUID IPlayerCulture1::GetInterfaceId() {
    static const ::Types::GUID id = {0x3ace51f4, 0x13a5, 0x405e,
            {0xb5, 0xa1, 0x6f, 0xe6, 0x94, 0xf0, 0x62, 0xc3}};
    return id;
}
}
