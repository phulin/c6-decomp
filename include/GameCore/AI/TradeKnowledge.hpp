#pragma once

#include "AutoVariableString.hpp"
#include "GameCore/AI/CityTradeInfo.hpp"
#include "XP2/Types.hpp"

namespace GameCore::AI {

class TradeKnowledge {
public:
    TradeKnowledge();
    ~TradeKnowledge();
    void Initialize(GameCore::PlayerTypes player);
    // XP2 declaration 0x1fffcd0
    void Uninitialize();
    void IncrementTurn();
private:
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
    friend struct TradeKnowledgeTest;
    GameCore::AI::CityTradeInfo m_bestTradeCity;  // 0x0
    GameCore::PlayerTypes m_owner;  // 0x60
};

} // namespace GameCore::AI
