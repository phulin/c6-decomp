#pragma once
#include "GameEffects/IUnitDeathInterface.hpp"
#include "Types/guid_t.hpp"
namespace GameEffects {
inline GameEffects::ModifierObjectInterfaceTypeId IUnitDeathInterface::GetInterfaceTypeId() {
    static const ::Types::guid_t id = {0x8d36ca24, 0xb5a7, 0x4134, {0xaf, 0xef, 0x01, 0xe2, 0xcd, 0xd8, 0x59, 0xcf}};
    return id;
}
}
