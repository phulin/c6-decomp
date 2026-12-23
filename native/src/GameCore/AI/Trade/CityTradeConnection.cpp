#include "FixedPointT.inl"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/AI/Trade/CityTradeConnection.hpp"

namespace GameCore::AI::Trade {

// Linux XP2 RVA 0x21b6e50
CityTradeConnection::CityTradeConnection(const GameCore::Player::CityID & id)
    : TradeCity(id), RailConnection(false), RailValue(0) {}

// Linux XP2 RVA 0x21b7210
CityTradeConnection::CityTradeConnection()
    : TradeCity(), RailConnection(false), RailValue(0) {}

} // namespace GameCore::AI::Trade
