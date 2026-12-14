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

// XP2 pending 0x21b7230
GameCore::AI::Trade::CityTradeConnection & CityTradeConnection::operator=(GameCore::AI::Trade::CityTradeConnection &&) {
    /* XP2 assembly
    0x21b7230: push   r14
    0x21b7232: push   rbx
    0x21b7233: push   rax
    0x21b7234: mov    rbx,rsi
    0x21b7237: mov    r14,rdi
    0x21b723a: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x21b723f: mov    al,BYTE PTR [rbx+0x8]
    0x21b7242: mov    BYTE PTR [r14+0x8],al
    0x21b7246: lea    rdi,[r14+0xc]
    0x21b724a: add    rbx,0xc
    0x21b724e: mov    rsi,rbx
    0x21b7251: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21b7256: mov    rax,r14
    0x21b7259: add    rsp,0x8
    0x21b725d: pop    rbx
    0x21b725e: pop    r14
    0x21b7260: ret
    */
    xp2::unimplemented(0x21b7230);
}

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
