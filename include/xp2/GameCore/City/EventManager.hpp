#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::City {

class EventManager {
public:
    // XP2 declaration 0x28870a0
    EventManager();
private:
    GameCore::City::Instance * m_pCity;  // 0x0
    xp2::Type<"GameCore::Message::Handle"> m_resourcesTradedHandle;  // 0x8
};

} // namespace xp2::GameCore::City
