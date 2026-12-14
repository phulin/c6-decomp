#pragma once

#include "AutoVariableString.hpp"
#include "Types/Vector.hpp"
#include "GameCore/AI/Trade/CityTradeConnection.hpp"
#include "XP2/Types.hpp"
#include "GameCore/Player/CityID.hpp"

namespace Simulation::Initialization { struct Initializer; }

namespace GameCore::AI::Trade {

class City {
    using TradeCities = ::Types::Vector<CityTradeConnection, ::Types::LinearAlloc::Default<1, 0>>;
    using const_iterator = TradeCities::const_iterator;
public:
    // XP2 declaration 0x1ff1df0
    GameCore::AI::Trade::City & operator=(const GameCore::AI::Trade::City &);
    // DWARF: GameCore::AI::Trade::City::const_iterator begin() const;
    const_iterator begin() const;
    // DWARF: GameCore::AI::Trade::City::const_iterator end() const;
    const_iterator end() const;
    // XP2 declaration 0x21b48e0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    int currentRoutes() const { return m_curTradeRoutes; }
    City();
    ~City();
    void Initialize(GameCore::City::Instance * city);
    void Update(const Simulation::Initialization::Initializer& game);
    // XP2 declaration 0x21b4f30
    bool HasAvailableTradeRoute() const;
    bool HasTradePathTo(const GameCore::Player::CityID & city) const;
    void StartTradeRouteFrom(const GameCore::Player::CityID & origin, const GameCore::Player::CityID & destination);
    void EndTradeRouteFrom(const GameCore::Player::Instance * fromPlyr, const GameCore::Player::Instance * toPlyr, GameCore::Player::CityID cityID);
private:
    friend Serialization::OStream& Serialization::operator<<(Serialization::OStream&, const City&);
    friend Serialization::IStream& Serialization::operator>>(Serialization::IStream&, City&);
    static const int PATH_CHECKS_PER_TURN = 2;
    GameCore::City::Instance * m_city;  // 0x0
    int m_curTradeRoutes;  // 0x8
    int m_curTradeUnits;  // 0xc
    TradeCities m_tradeConnectedCities;  // 0x10
    ::Types::Vector<GameCore::Player::CityID, ::Types::LinearAlloc::Default<1, 0>> m_knownFailedConnections;  // 0x28
};

} // namespace GameCore::AI::Trade
