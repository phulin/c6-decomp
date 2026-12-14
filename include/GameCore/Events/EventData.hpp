#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Events {

class EventData {
protected:
    EventData() = default;
public:
    EventData(unsigned int hWantType);
    unsigned int hType;  // 0x0
};

} // namespace GameCore::Events
