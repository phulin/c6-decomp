#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Events {

class EventData {
protected:
    EventData() = default;
public:
    // XP2 declaration 0x27248c0
    EventData(unsigned int hWantType);
private:
    unsigned int hType;  // 0x0
};

} // namespace xp2::GameCore::Events
