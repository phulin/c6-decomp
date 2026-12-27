#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace GameCore::AI { class Economic; }
namespace GameCore::Player { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/IDType.hpp"
#include "GameCore/RouteTypes.hpp"
#include "uint.hpp"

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
    ~Player() = default;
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

} // namespace GameCore::AI::Trade
