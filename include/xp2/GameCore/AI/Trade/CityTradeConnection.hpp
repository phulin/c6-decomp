#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI::Trade {

class CityTradeConnection {
public:
    // XP2 declaration 0x1ff2070
    CityTradeConnection(const GameCore::AI::Trade::CityTradeConnection &);
    // XP2 declaration 0x1ff2120
    CityTradeConnection(GameCore::AI::Trade::CityTradeConnection &&);
    // XP2 declaration 0x21b6e50
    CityTradeConnection(const GameCore::Player::CityID & id);
    // XP2 declaration 0x21b7210
    CityTradeConnection();
    // XP2 declaration 0x21b7230
    GameCore::AI::Trade::CityTradeConnection & operator=(GameCore::AI::Trade::CityTradeConnection &&);
private:
    xp2::Type<"GameCore::Player::CityID"> TradeCity;  // 0x0
    bool RailConnection;  // 0x8
    GameCore::FixedPoint RailValue;  // 0xc
};

} // namespace xp2::GameCore::AI::Trade
