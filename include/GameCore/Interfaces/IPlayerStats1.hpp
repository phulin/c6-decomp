#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IPlayerStats1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8d1e0
    static ::Types::GUID GetInterfaceId();
    // XP2 declaration 0x2c90580
    IPlayerStats1();
};

} // namespace GameCore::Interfaces
