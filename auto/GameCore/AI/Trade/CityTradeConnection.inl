#pragma once
#include "GameCore/AI/Trade/CityTradeConnection.hpp"
namespace GameCore::AI::Trade {
inline CityTradeConnection::CityTradeConnection(const GameCore::Player::CityID & id)
    : TradeCity(id), RailConnection(false), RailValue(0) {}
}
namespace GameCore::AI::Trade {
inline CityTradeConnection::CityTradeConnection()
    : TradeCity(), RailConnection(false), RailValue(0) {}
}
