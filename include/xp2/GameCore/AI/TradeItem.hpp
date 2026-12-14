#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

class TradeItem {
public:
    // XP2 declaration 0x206e250
    TradeItem();
private:
    int GameTurn;  // 0x0
    GameCore::PlayerTypes OtherPlayer;  // 0x4
    unsigned int ItemType;  // 0x8
    unsigned int ItemSubType;  // 0xc
    unsigned int ItemValue;  // 0x10
};

} // namespace xp2::GameCore::AI
