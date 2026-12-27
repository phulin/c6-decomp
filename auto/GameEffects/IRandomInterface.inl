#pragma once
#include "GameEffects/IRandomInterface.hpp"
#include "Types/guid_t.hpp"
namespace GameEffects {
inline GameEffects::ModifierObjectInterfaceTypeId IRandomInterface::GetInterfaceTypeId() {
    static const ::Types::guid_t id = {0x98880eb5, 0x3316, 0x4b78, {0xbe, 0x1b, 0x6a, 0x8e, 0xeb, 0x48, 0x39, 0x64}};
    return id;
}
}
