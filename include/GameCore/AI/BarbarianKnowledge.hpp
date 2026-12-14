#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::AI {

class BarbarianKnowledge {
public:
    // XP2 declaration 0x1ffd930
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x1fff470
    BarbarianKnowledge();
    // XP2 declaration 0x1fff490
    BarbarianKnowledge(const GameCore::Map::Plot::Instance & plot);
    // XP2 declaration 0x1fff4b0
    void IncrementTurn();
    // XP2 declaration 0x1fff4c0
    void UpdateCamp(const GameCore::Map::Plot::Instance & plot);
    // XP2 declaration 0x1fff520
    void LogBarbarianKnowledge(int gameTurn, GameCore::PlayerTypes owner, GameCore::Interfaces::ILogFile1 * log) const;
    // XP2 declaration 0x20043a0
    ~BarbarianKnowledge();
    // XP2 declaration 0x2008550
    BarbarianKnowledge(const GameCore::AI::BarbarianKnowledge &);
    // XP2 declaration 0x2167540
    const GameCore::PlotCoord & GetLocation() const;
private:
    GameCore::PlotCoord m_campLocation;  // 0x0
    int m_turnsSinceObservation;  // 0x8
    GameCore::UnitTypes m_guard;  // 0xc
};

} // namespace GameCore::AI
