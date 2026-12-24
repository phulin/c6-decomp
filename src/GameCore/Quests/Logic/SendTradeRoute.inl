#pragma once

#include "GameCore/Quests/Logic/SendTradeRoute.hpp"

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c97ae0
inline const char * SendTradeRoute::GetTypeName() const {
    return "QUEST_SEND_TRADE_ROUTE";
}

} // namespace GameCore::Quests::Logic
