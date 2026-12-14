#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Game::Climate {

class NotificationData {
public:
    // XP2 declaration 0x2974d30
    NotificationData();
private:
    int iPlotLocation;  // 0x0
    uint32_t iNotificationCollectionID;  // 0x4
    int iTilesDamaged;  // 0x8
    int iPopLost;  // 0xc
    int iUnitsLost;  // 0x10
    int iFertilityAdded;  // 0x14
};

} // namespace xp2::GameCore::Game::Climate
