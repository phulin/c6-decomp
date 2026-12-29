#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"

namespace GameCore::Game::Climate {

// Linux XP2 RVA 0x2974d30
inline NotificationData::NotificationData()
    : iPlotLocation(-1), iNotificationCollectionID(~0u), iTilesDamaged(0),
      iPopLost(0), iUnitsLost(0), iFertilityAdded(0) {}

} // namespace GameCore::Game::Climate
