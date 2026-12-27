#pragma once
#include "GameEffects/IAllianceInterface.hpp"
#include "Types/guid_t.hpp"
namespace GameEffects {
inline GameEffects::ModifierObjectInterfaceTypeId IAllianceInterface::GetInterfaceTypeId() {
    static const ::Types::guid_t id = {0x9e5242bb, 0x895d, 0x4330, {0x94, 0x49, 0x31, 0xe4, 0xd9, 0xad, 0x69, 0xfe}};
    return id;
}
}
