#pragma once

#include "XP2/Types.hpp"
#include "Serialization/TradeGraphStream.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Player/CityID.hpp"

namespace GameCore::AI::Trade {

class CityTradeConnection {
public:
    CityTradeConnection(const GameCore::AI::Trade::CityTradeConnection &);
    CityTradeConnection(GameCore::AI::Trade::CityTradeConnection &&);
    CityTradeConnection(const GameCore::Player::CityID & id);
    CityTradeConnection();
    // XP2 declaration 0x21b7230
    GameCore::AI::Trade::CityTradeConnection & operator=(GameCore::AI::Trade::CityTradeConnection &&);
private:
    friend Serialization::OStream& Serialization::operator<<(Serialization::OStream&, const CityTradeConnection&);
    friend Serialization::IStream& Serialization::operator>>(Serialization::IStream&, CityTradeConnection&);
    friend class GameCore::AI::AllianceTradeRouteRequirement;
    friend class City;
    friend class Player;
    GameCore::Player::CityID TradeCity;  // 0x0
    bool RailConnection;  // 0x8
    FixedPointT<8> RailValue;  // 0xc
};

} // namespace GameCore::AI::Trade
