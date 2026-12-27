#pragma once

#include "Libraries.hpp"

#include "GameCore/PlayerTypes.hpp"
#include "uint.hpp"

namespace GameCore::AI {

struct TradeItem {
    int GameTurn;
    GameCore::PlayerTypes OtherPlayer;
    uint ItemType;
    uint ItemSubType;
    uint ItemValue;
    // XP2 declaration 0x206e250
    TradeItem();
};

} // namespace GameCore::AI
