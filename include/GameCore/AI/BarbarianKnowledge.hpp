#pragma once

#include "Serialization/KnowledgeStream.hpp"

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

namespace GameCore::AI {

class BarbarianKnowledge {
public:
    // XP2 declaration 0x1ffd930
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    BarbarianKnowledge();
    BarbarianKnowledge(const GameCore::Map::Plot::Instance & plot);
    void IncrementTurn();
    void UpdateCamp(const GameCore::Map::Plot::Instance & plot);
    // XP2 declaration 0x1fff520
    void LogBarbarianKnowledge(int gameTurn, GameCore::PlayerTypes owner, GameCore::Interfaces::ILogFile1 * log) const;
    ~BarbarianKnowledge();
    BarbarianKnowledge(const GameCore::AI::BarbarianKnowledge &);
    const GameCore::PlotCoord & GetLocation() const;
private:
    friend Serialization::OStream& Serialization::operator<<(Serialization::OStream&, const BarbarianKnowledge&);
    friend Serialization::IStream& Serialization::operator>>(Serialization::IStream&, BarbarianKnowledge&);
    friend struct BarbarianKnowledgeTest;
    GameCore::PlotCoord m_campLocation;  // 0x0
    int m_turnsSinceObservation;  // 0x8
    GameCore::UnitTypes m_guard;  // 0xc
};

} // namespace GameCore::AI
