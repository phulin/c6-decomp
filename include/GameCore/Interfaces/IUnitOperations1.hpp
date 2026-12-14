#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IUnitOperations1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c94360
    IUnitOperations1();
    // XP2 declaration 0x2c94380
    static ::Types::GUID GetInterfaceId();
};

} // namespace GameCore::Interfaces
