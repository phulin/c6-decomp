#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IGame1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c86a70
    IGame1();
    // XP2 declaration 0x2c86a90
    static ::Types::GUID GetInterfaceId();
};

} // namespace GameCore::Interfaces
