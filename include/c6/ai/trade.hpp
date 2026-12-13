#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::Trade::City
namespace GameCore::AI::Trade {
class City {
public:
    // XP2 declaration 0x1ff1df0
    GameCore::AI::Trade::City & operator=(const GameCore::AI::Trade::City &);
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
private:
    using TradeCities = Types::Vector<GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1, 0> >;
    using iterator = Types::Vector<GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1, 0> >::iterator;
    using const_iterator = Types::Vector<GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1, 0> >::const_iterator;
public:
    // No separate body
    GameCore::AI::Trade::City::iterator begin();
    // XP2 declaration 0x20f3740
    GameCore::AI::Trade::City::const_iterator begin() const;
    // No separate body
    GameCore::AI::Trade::City::iterator end();
    // XP2 declaration 0x20f3750
    GameCore::AI::Trade::City::const_iterator end() const;
    // No separate body
    unsigned int size() const;
    // XP2 declaration 0x21b5020
    void StartTradeRouteFrom(const GameCore::Player::CityID & origin, const GameCore::Player::CityID & destination);
    // XP2 declaration 0x21b5060
    void EndTradeRouteFrom(const GameCore::Player::Instance * fromPlyr, const GameCore::Player::Instance * toPlyr, GameCore::Player::CityID cityID);
    // XP2 declaration 0x21b48e0
    AutoVariableString toString() const;
private:
    static const int PATH_CHECKS_PER_TURN = 2;
    GameCore::City::Instance * m_city;  // offset 0x0
    int m_curTradeRoutes;  // offset 0x8
    int m_curTradeUnits;  // offset 0xc
    GameCore::AI::Trade::City::TradeCities m_tradeConnectedCities;  // offset 0x10
    Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1, 0> > m_knownFailedConnections;  // offset 0x28
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Trade::CityTradeConnection
namespace GameCore::AI::Trade {
struct CityTradeConnection {
public:
    // XP2 declaration 0x1ff2070
    CityTradeConnection(const GameCore::AI::Trade::CityTradeConnection &);
    // XP2 declaration 0x1ff2120
    CityTradeConnection(GameCore::AI::Trade::CityTradeConnection &&);
    // XP2 declaration 0x21b7230
    GameCore::AI::Trade::CityTradeConnection & operator=(GameCore::AI::Trade::CityTradeConnection &&);
    GameCore::Player::CityID TradeCity;  // offset 0x0
    bool RailConnection;  // offset 0x8
    GameCore::FixedPoint RailValue;  // offset 0xc
    // XP2 declaration 0x21b7210
    CityTradeConnection();
    // XP2 declaration 0x21b6e50
    CityTradeConnection(const GameCore::Player::CityID & id);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Trade::Player
namespace GameCore::AI::Trade {
class Player {
public:
    // XP2 declaration 0x21b50b0
    Player();
    // XP2 declaration 0x21b50d0
    ~Player();
    // XP2 declaration 0x21b50e0
    bool Initialize(GameCore::Player::Instance * player, GameCore::IDType econControlId);
    // XP2 declaration 0x21b5100
    void Uninitialize();
    // XP2 declaration 0x21b5120
    void AddNewTradeUnit(GameCore::Unit::Instance * unit);
    // XP2 declaration 0x21b51a0
    void UnlockNewRoute(GameCore::RouteTypes route);
    // XP2 declaration 0x21b49b0
    AutoVariableString toString() const;
private:
    // XP2 declaration 0x21b4880
    bool InitializeSignals();
    // XP2 declaration 0x21b51b0
    void ManageTradeRoutes(GameCore::AI::Economic * econ);
    bool m_Initialized;  // offset 0x0
    GameCore::Player::Instance * m_player;  // offset 0x8
    GameCore::IDType m_controlId;  // offset 0x10
    int m_turnsSinceRailroadTree;  // offset 0x14
    GameCore::RouteTypes m_bestTechDrivenRoad;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Trade::TradeAiRecruiter
namespace GameCore::AI::Trade {
class TradeAiRecruiter : public GameCore::AI::Control::UnitEvaluator {
public:
    // XP2 declaration 0x21b6ed0
    TradeAiRecruiter();
    // XP2 declaration 0x21b6ff0
    virtual bool ChooseUnitsFrom(Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> > & availableUnits);  // virtual slot 0
};
}
#endif // XP2 scaffold
