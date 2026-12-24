#pragma once

#include "GameCore/Game/Climate/NotificationData.hpp"

namespace GameCore::Game::Climate {

// Linux XP2 RVA 0x2974d30
inline NotificationData::NotificationData()
    : iPlotLocation(-1), iNotificationCollectionID(~0u), iTilesDamaged(0),
      iPopLost(0), iUnitsLost(0), iFertilityAdded(0) {}

} // namespace GameCore::Game::Climate
