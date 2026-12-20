#include "GameCore/AI/Trade/CityTradeConnection.hpp"
#include "Serialization/MessageStream.hpp"

namespace GameCore::AI::Trade {

// Linux XP2 RVA 0x1ff2070
CityTradeConnection::CityTradeConnection(const GameCore::AI::Trade::CityTradeConnection &) = default;

// Linux XP2 RVA 0x1ff2120
CityTradeConnection::CityTradeConnection(GameCore::AI::Trade::CityTradeConnection &&) = default;

// Linux XP2 RVA 0x21b6e50
CityTradeConnection::CityTradeConnection(const GameCore::Player::CityID& id)
    : TradeCity(id), RailConnection(false), RailValue{} {}

// Linux XP2 RVA 0x21b7210
CityTradeConnection::CityTradeConnection() : TradeCity(), RailConnection(false), RailValue(0) {}

// Linux XP2 RVA 0x21b7230
CityTradeConnection& CityTradeConnection::operator=(CityTradeConnection&&) = default;

} // namespace GameCore::AI::Trade

namespace Serialization {

// Linux XP2 RVA 0x21b4580
OStream& operator<<(OStream& out, const GameCore::AI::Trade::CityTradeConnection& connection) {
    using Simulation::MessageStream::Write;
    Write(out.bytes, 1);
    Write(out.bytes, connection.TradeCity);
    Write(out.bytes, connection.RailConnection);
    Write(out.bytes, connection.RailValue.raw);
    return out;
}

// Linux XP2 RVA 0x21b45d0
IStream& operator>>(IStream& in, GameCore::AI::Trade::CityTradeConnection& connection) {
    using Simulation::MessageStream::Read;
    int version;
    Read(in.bytes, version);
    Read(in.bytes, connection.TradeCity);
    Read(in.bytes, connection.RailConnection);
    Read(in.bytes, connection.RailValue.raw);
    return in;
}

} // namespace Serialization
