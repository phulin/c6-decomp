#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::AI {

class TradeKnowledge {
public:
    // XP2 declaration 0x1fffc90
    TradeKnowledge();
    // XP2 declaration 0x1fffcb0
    ~TradeKnowledge();
    // XP2 declaration 0x1fffcc0
    void Initialize(GameCore::PlayerTypes player);
    // XP2 declaration 0x1fffcd0
    void Uninitialize();
    // XP2 declaration 0x1fffce0
    void IncrementTurn();
private:
    // XP2 declaration 0x1fffcf0
    void CalculateBestTradeRouteValue();
public:
    // XP2 declaration 0x2000340
    void DoTurnActivate();
    // XP2 declaration 0x2000350
    void Reset();
    // XP2 declaration 0x2000360
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x2004750
    const GameCore::AI::CityTradeInfo & GetBestTradeCity() const;
    // XP2 declaration 0x21b1070
    GameCore::AI::TradeKnowledge & operator=(const GameCore::AI::TradeKnowledge &);
private:
    xp2::Type<"GameCore::AI::CityTradeInfo"> m_bestTradeCity;  // 0x0
    GameCore::PlayerTypes m_owner;  // 0x60
};

} // namespace GameCore::AI
