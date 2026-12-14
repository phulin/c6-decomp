#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IWorldBuilder1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c94740
    IWorldBuilder1();
    // XP2 declaration 0x2c94760
    static ::Types::GUID GetInterfaceId();
};

} // namespace GameCore::Interfaces
