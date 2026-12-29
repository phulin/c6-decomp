#pragma once

#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x206e250
inline TradeItem::TradeItem()
    : GameTurn(0), OtherPlayer(GameCore::PlayerTypes(-1)), ItemType(~0u), ItemSubType(~0u), ItemValue(~0u) {}

} // namespace GameCore::AI
