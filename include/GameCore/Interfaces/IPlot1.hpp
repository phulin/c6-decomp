#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IPlot1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c92970
    IPlot1();
    // XP2 declaration 0x2c92990
    static ::Types::GUID GetInterfaceId();
};

} // namespace GameCore::Interfaces
