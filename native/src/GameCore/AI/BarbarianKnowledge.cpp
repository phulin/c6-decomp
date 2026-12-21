#include "GameCore/AI/BarbarianKnowledge.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/Map/Plot/Instance.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x1fff4b0
void BarbarianKnowledge::IncrementTurn() {
    m_turnsSinceObservation = int(unsigned(m_turnsSinceObservation) + 1);
}

// Linux XP2 RVA 0x2167540
const GameCore::PlotCoord & BarbarianKnowledge::GetLocation() const {
    return m_campLocation;
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x20043a0
BarbarianKnowledge::~BarbarianKnowledge() = default;

// Linux XP2 RVA 0x1fff490
BarbarianKnowledge::BarbarianKnowledge(const GameCore::Map::Plot::Instance & plot)
    : m_campLocation(plot.GetLocation()), m_turnsSinceObservation(0), m_guard(UnitTypes::NO_UNIT) {}

} // namespace GameCore::AI
