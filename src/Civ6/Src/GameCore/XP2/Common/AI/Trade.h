#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

namespace GameCore::AI::Trade {

struct CityTradeConnection {
    GameCore::Player::CityID TradeCity;
    bool RailConnection;
    GameCore::FixedPoint RailValue;
    // XP2 declaration 0x21b7210
    CityTradeConnection();
    // XP2 declaration 0x21b6e50
    CityTradeConnection(const GameCore::Player::CityID & id);
};

} // namespace GameCore::AI::Trade

class AutoVariableString;
namespace GameCore::AI::Trade { struct CityTradeConnection; }
namespace GameCore::City { class Instance; }
namespace GameCore::Player { class CityID; }
namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/Types/Types_Vector.h"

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
    ~City();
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

class AutoVariableString;
namespace GameCore::AI { class Economic; }
namespace GameCore::Player { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::AI::Trade { class Player; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::Trade::Player &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::Trade::Player &);
}

namespace GameCore::AI::Trade {

class Player {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::Trade::Player &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::Trade::Player &);
    friend class GameCore::AI::Economic;
    bool m_Initialized;
    GameCore::Player::Instance * m_player;
    GameCore::IDType m_controlId;
    int m_turnsSinceRailroadTree;
    GameCore::RouteTypes m_bestTechDrivenRoad;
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
};

inline CityTradeConnection::CityTradeConnection(const GameCore::Player::CityID & id)
    : TradeCity(id), RailConnection(false), RailValue(0) {}
}
namespace GameCore::AI::Trade {
inline CityTradeConnection::CityTradeConnection()
    : TradeCity(), RailConnection(false), RailValue(0) {}
}

namespace GameCore::AI::Trade {

// Linux XP2 RVA 0x20f3740
inline City::const_iterator City::begin() const {
    return m_tradeConnectedCities.begin();
}

// Linux XP2 RVA 0x20f3750
inline City::const_iterator City::end() const {
    return m_tradeConnectedCities.end();
}

} // namespace GameCore::AI::Trade
