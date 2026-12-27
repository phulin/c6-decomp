#pragma once
#include "GameCore/Interfaces/IDefinitions1.hpp"
#include "Types/guid_t.hpp"
namespace GameCore::Interfaces {
inline ::Types::GUID IDefinitions1::GetInterfaceId() {
    static const ::Types::GUID id = {0x9157dce6, 0x2688, 0x4137,
            {0x88, 0x84, 0xc5, 0x24, 0xf5, 0xac, 0xff, 0xdd}};
    return id;
}
}
