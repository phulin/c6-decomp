#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace GameCore::AI::Trade { struct CityTradeConnection; }
namespace GameCore::City { class Instance; }
namespace GameCore::Player { class CityID; }
namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::AI::Trade { class City; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::Trade::City &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::Trade::City &);
}

namespace GameCore::AI::Trade {

class City {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::Trade::City &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::Trade::City &);
    using TradeCities = ::Types::Vector<GameCore::AI::Trade::CityTradeConnection, ::Types::LinearAlloc::Default<1, 0> >;
    using iterator = ::Types::Vector<GameCore::AI::Trade::CityTradeConnection, ::Types::LinearAlloc::Default<1, 0> >::iterator;
    using const_iterator = ::Types::Vector<GameCore::AI::Trade::CityTradeConnection, ::Types::LinearAlloc::Default<1, 0> >::const_iterator;
    static const int PATH_CHECKS_PER_TURN = 2;
    GameCore::City::Instance * m_city;
    int m_curTradeRoutes;
    int m_curTradeUnits;
    GameCore::AI::Trade::City::TradeCities m_tradeConnectedCities;
    ::Types::Vector<GameCore::Player::CityID, ::Types::LinearAlloc::Default<1, 0> > m_knownFailedConnections;
public:
    // XP2 declaration 0x21b49d0
    City();
    // XP2 declaration 0x21b4a10
    ~City() = default;
    // XP2 declaration 0x21b4a30
    void Initialize(GameCore::City::Instance * city);
    // XP2 declaration 0x21b4a40
    void Update();
    // XP2 declaration 0x21b4f30
    bool HasAvailableTradeRoute() const;
    // XP2 declaration 0x21b4fa0
    bool HasTradePathTo(const GameCore::Player::CityID & city) const;
    GameCore::AI::Trade::City::iterator begin();
    // XP2 declaration 0x20f3740
    GameCore::AI::Trade::City::const_iterator begin() const;
    GameCore::AI::Trade::City::iterator end();
    // XP2 declaration 0x20f3750
    GameCore::AI::Trade::City::const_iterator end() const;
    unsigned int size() const;
    // XP2 declaration 0x21b5020
    void StartTradeRouteFrom(const GameCore::Player::CityID & origin, const GameCore::Player::CityID & destination);
    // XP2 declaration 0x21b5060
    void EndTradeRouteFrom(const GameCore::Player::Instance * fromPlyr, const GameCore::Player::Instance * toPlyr, GameCore::Player::CityID cityID);
    // XP2 declaration 0x21b48e0
    AutoVariableString toString() const;
};

} // namespace GameCore::AI::Trade
