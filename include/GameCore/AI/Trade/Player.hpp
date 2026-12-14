#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

namespace GameCore::AI::Trade {

class Player {
    // XP2 declaration 0x21b4880
    bool InitializeSignals();
public:
    // XP2 declaration 0x21b49b0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    Player();
    ~Player();
    bool Initialize(GameCore::Player::Instance * player, GameCore::IDType econControlId);
    void Uninitialize();
    void AddNewTradeUnit(GameCore::Unit::Instance * unit);
    void UnlockNewRoute(GameCore::RouteTypes route);
    GameCore::RouteTypes bestRoad() const { return m_bestTechDrivenRoad; }
private:
    friend GameCore::AI::Economic;
    void ManageTradeRoutes(GameCore::AI::Economic * econ);
    bool m_Initialized;  // 0x0
    GameCore::Player::Instance * m_player;  // 0x8
    GameCore::IDType m_controlId;  // 0x10
    int m_turnsSinceRailroadTree;  // 0x14
    GameCore::RouteTypes m_bestTechDrivenRoad;  // 0x18
};

} // namespace GameCore::AI::Trade
