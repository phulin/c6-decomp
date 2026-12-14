#pragma once

#include "AutoVariableString.hpp"
#include "Types/Vector.hpp"
#include "GameCore/AI/Trade/CityTradeConnection.hpp"
#include "XP2/Types.hpp"
#include "GameCore/Player/CityID.hpp"
#include <vector>

namespace GameCore::AI::Trade {

class City {
    using TradeCities = ::Types::Vector<CityTradeConnection, ::Types::LinearAlloc::Default<1, 0>>;
    using const_iterator = TradeCities::const_iterator;
public:
    // XP2 declaration 0x1ff1df0
    GameCore::AI::Trade::City & operator=(const GameCore::AI::Trade::City &);
    // XP2 declaration 0x20f3740
    // DWARF: GameCore::AI::Trade::City::const_iterator begin() const;
    const_iterator begin() const;
    // XP2 declaration 0x20f3750
    // DWARF: GameCore::AI::Trade::City::const_iterator end() const;
    const_iterator end() const;
    // XP2 declaration 0x21b48e0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x21b49d0
    City();
    // XP2 declaration 0x21b4a10
    ~City();
    void Initialize(GameCore::City::Instance * city);
    // XP2 declaration 0x21b4a40
    void Update();
    // XP2 declaration 0x21b4f30
    bool HasAvailableTradeRoute() const;
    // XP2 declaration 0x21b4fa0
    bool HasTradePathTo(const GameCore::Player::CityID & city) const;
    // XP2 declaration 0x21b5020
    void StartTradeRouteFrom(const GameCore::Player::CityID & origin, const GameCore::Player::CityID & destination);
    // XP2 declaration 0x21b5060
    void EndTradeRouteFrom(const GameCore::Player::Instance * fromPlyr, const GameCore::Player::Instance * toPlyr, GameCore::Player::CityID cityID);
private:
    static const int PATH_CHECKS_PER_TURN = 2;
    GameCore::City::Instance * m_city;  // 0x0
    int m_curTradeRoutes;  // 0x8
    int m_curTradeUnits;  // 0xc
    TradeCities m_tradeConnectedCities;  // 0x10
    std::vector<GameCore::Player::CityID> m_knownFailedConnections;  // 0x28
};

} // namespace GameCore::AI::Trade
