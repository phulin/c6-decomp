#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class ICityCommands1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c7b550
    ICityCommands1();
    // XP2 declaration 0x2c7b570
    static ::Types::GUID GetInterfaceId();
};

} // namespace GameCore::Interfaces
