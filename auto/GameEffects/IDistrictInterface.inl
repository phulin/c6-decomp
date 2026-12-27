#pragma once
#include "GameEffects/IDistrictInterface.hpp"
#include "Types/guid_t.hpp"
namespace GameEffects {
inline GameEffects::ModifierObjectInterfaceTypeId IDistrictInterface::GetInterfaceTypeId() {
    static const ::Types::guid_t id = {0x3572089e, 0xa269, 0x461e, {0xbd, 0x1b, 0x80, 0x3e, 0xf6, 0xcd, 0x04, 0x4b}};
    return id;
}
}
