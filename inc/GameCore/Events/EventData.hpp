#pragma once

#include "Libraries.hpp"

#include "uint.hpp"

namespace GameCore::Events {

struct EventData {
    uint hType;
    EventData();
    // XP2 declaration 0x27248c0
    EventData(uint hWantType);
    uint GetType();
};

} // namespace GameCore::Events
