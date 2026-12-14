#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/ICvUnknown.hpp"

namespace xp2::GameCore::Interfaces {

class ICalendar1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c79220
    ICalendar1();
    // XP2 declaration 0x2c79240
    static Types::GUID GetInterfaceId();
};

} // namespace xp2::GameCore::Interfaces
