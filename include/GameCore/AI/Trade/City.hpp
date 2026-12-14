#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"
#include "GameCore/Player/CityID.hpp"
#include <vector>

namespace GameCore::AI::Trade {

class City {
public:
    // XP2 declaration 0x1ff1df0
    GameCore::AI::Trade::City & operator=(const GameCore::AI::Trade::City &);
    // XP2 declaration 0x20f3740
    // DWARF: GameCore::AI::Trade::City::const_iterator begin() const;
    xp2::Type<"GameCore::AI::Trade::City::const_iterator"> begin() const;
    // XP2 declaration 0x20f3750
    // DWARF: GameCore::AI::Trade::City::const_iterator end() const;
    xp2::Type<"GameCore::AI::Trade::City::const_iterator"> end() const;
    // XP2 declaration 0x21b48e0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x21b49d0
    City();
    // XP2 declaration 0x21b4a10
    ~City();
    // XP2 declaration 0x21b4a30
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
    xp2::Type<"const int"> PATH_CHECKS_PER_TURN;
    GameCore::City::Instance * m_city;  // 0x0
    int m_curTradeRoutes;  // 0x8
    int m_curTradeUnits;  // 0xc
    xp2::Type<"GameCore::AI::Trade::City::TradeCities"> m_tradeConnectedCities;  // 0x10
    std::vector<GameCore::Player::CityID> m_knownFailedConnections;  // 0x28
};

} // namespace GameCore::AI::Trade
