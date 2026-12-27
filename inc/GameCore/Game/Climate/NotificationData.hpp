#pragma once

#include "Libraries.hpp"

#include "uint32.hpp"

namespace GameCore::Game::Climate {

struct NotificationData {
    int iPlotLocation;
    uint32 iNotificationCollectionID;
    int iTilesDamaged;
    int iPopLost;
    int iUnitsLost;
    int iFertilityAdded;
    // XP2 declaration 0x2974d30
    NotificationData();
};

} // namespace GameCore::Game::Climate
