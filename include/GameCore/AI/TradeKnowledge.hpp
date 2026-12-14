#pragma once

#include "AutoVariableString.hpp"
#include "GameCore/AI/CityTradeInfo.hpp"
#include "XP2/Types.hpp"

namespace Simulation::Initialization { struct Initializer; }

namespace GameCore::AI {

class TradeKnowledge {
public:
    TradeKnowledge();
    ~TradeKnowledge();
    void Initialize(GameCore::PlayerTypes player);
    void Uninitialize();
    void IncrementTurn(const Simulation::Initialization::Initializer& game);
private:
    void CalculateBestTradeRouteValue(const Simulation::Initialization::Initializer& game);
public:
    void DoTurnActivate(const Simulation::Initialization::Initializer& game);
    void Reset();
    // XP2 declaration 0x2000360
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    const GameCore::AI::CityTradeInfo & GetBestTradeCity() const;
    // XP2 declaration 0x21b1070
    GameCore::AI::TradeKnowledge & operator=(const GameCore::AI::TradeKnowledge &);
private:
    friend struct TradeKnowledgeTest;
    GameCore::AI::CityTradeInfo m_bestTradeCity;  // 0x0
    GameCore::PlayerTypes m_owner;  // 0x60
};

} // namespace GameCore::AI
