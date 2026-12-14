#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class ICityOperations1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c7c100
    ICityOperations1();
    // XP2 declaration 0x2c7c120
    static ::Types::GUID GetInterfaceId();
};

} // namespace GameCore::Interfaces
