#pragma once

#include "Libraries.hpp"

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/Player/CityID.hpp"

namespace GameCore::AI::Trade {

struct CityTradeConnection {
    GameCore::Player::CityID TradeCity;
    bool RailConnection;
    GameCore::FixedPoint RailValue;
    // XP2 declaration 0x21b7210
    CityTradeConnection();
    // XP2 declaration 0x21b6e50
    CityTradeConnection(const GameCore::Player::CityID & id);
};

} // namespace GameCore::AI::Trade
