#pragma once
#include "GameCore/Interfaces/IYieldManager1.hpp"
#include "Types/guid_t.hpp"
namespace GameCore::Interfaces {
inline ::Types::GUID IYieldManager1::GetInterfaceId() {
    static const ::Types::GUID id = {0xfbdad473, 0xe342, 0x4218,
            {0xb4, 0xb7, 0x9e, 0xe4, 0x24, 0x7f, 0x8a, 0x5d}};
    return id;
}
}
