#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI::Trade {

class Player {
    // XP2 declaration 0x21b4880
    bool InitializeSignals();
public:
    // XP2 declaration 0x21b49b0
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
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
private:
    // XP2 declaration 0x21b51b0
    void ManageTradeRoutes(GameCore::AI::Economic * econ);
    bool m_Initialized;  // 0x0
    GameCore::Player::Instance * m_player;  // 0x8
    GameCore::IDType m_controlId;  // 0x10
    int m_turnsSinceRailroadTree;  // 0x14
    GameCore::RouteTypes m_bestTechDrivenRoad;  // 0x18
};

} // namespace xp2::GameCore::AI::Trade
