#include "GameCore/AI/BarbarianKnowledge.inl"
#include "AutoVariableString.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Combat/Manager.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "au/GameCore/AI/BarbarianKnowledge.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x1fff470
BarbarianKnowledge::BarbarianKnowledge()
    : m_turnsSinceObservation(0), m_guard(UnitTypes::NO_UNIT) {}

// Linux XP2 RVA 0x1fff4b0
void BarbarianKnowledge::IncrementTurn() {
    m_turnsSinceObservation = int(unsigned(m_turnsSinceObservation) + 1);
}

// Linux XP2 RVA 0x1fff4c0
void BarbarianKnowledge::UpdateCamp(const GameCore::Map::Plot::Instance & plot) {
    m_turnsSinceObservation = 0;
    const auto* unit = GameCore::Combat::Manager::GetBestDefender(
        plot.GetLocation(), static_cast<GameCore::PlayerTypes>(-1),
        static_cast<GameCore::PlayerTypes>(-1), nullptr, 1);
    m_guard = unit ? unit->GetType() : static_cast<GameCore::UnitTypes>(-1);
}

// Linux XP2 RVA 0x1fff520
void BarbarianKnowledge::LogBarbarianKnowledge(int gameTurn, PlayerTypes owner, Interfaces::ILogFile1* log) const {
    if (log) log->Message("%d, %d, CAMP, %d:%d, %d", gameTurn, owner, m_campLocation.x, m_campLocation.y, m_guard);
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x20043a0
BarbarianKnowledge::~BarbarianKnowledge() = default;

// Linux XP2 RVA 0x1fff490
BarbarianKnowledge::BarbarianKnowledge(const GameCore::Map::Plot::Instance & plot)
    : m_campLocation(plot.GetLocation()), m_turnsSinceObservation(0), m_guard(UnitTypes::NO_UNIT) {}

} // namespace GameCore::AI
