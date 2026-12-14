#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/ICvUnknown.hpp"

namespace xp2::GameCore::Interfaces {

class IMapFeatureManager1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8a850
    static Types::GUID GetInterfaceId();
    // XP2 declaration 0x2c8b4b0
    IMapFeatureManager1();
};

} // namespace xp2::GameCore::Interfaces
