#pragma once
#include "GameCore/AI/BarbarianKnowledge.hpp"
#include "GameCore/AI/BarbarianKnowledge.inl"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Combat/Manager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
namespace GameCore::AI {
inline BarbarianKnowledge::BarbarianKnowledge()
    : m_turnsSinceObservation(0), m_guard(UnitTypes::NO_UNIT) {}
}
namespace GameCore::AI {
inline void BarbarianKnowledge::UpdateCamp(const GameCore::Map::Plot::Instance & plot) {
    m_turnsSinceObservation = 0;
    const auto* unit = GameCore::Combat::Manager::GetBestDefender(
        plot.GetLocation(), static_cast<GameCore::PlayerTypes>(-1),
        static_cast<GameCore::PlayerTypes>(-1), nullptr, 1);
    m_guard = unit ? unit->GetType() : static_cast<GameCore::UnitTypes>(-1);
}
}
namespace GameCore::AI {
inline void BarbarianKnowledge::LogBarbarianKnowledge(int gameTurn, PlayerTypes owner, Interfaces::ILogFile1* log) const {
    if (log) log->Message("%d, %d, CAMP, %d:%d, %d", gameTurn, owner, m_campLocation.x, m_campLocation.y, m_guard);
}
}
namespace GameCore::AI {
inline BarbarianKnowledge::~BarbarianKnowledge() = default;
}
namespace GameCore::AI {
inline BarbarianKnowledge::BarbarianKnowledge(const GameCore::Map::Plot::Instance & plot)
    : m_campLocation(plot.GetLocation()), m_turnsSinceObservation(0), m_guard(UnitTypes::NO_UNIT) {}
}
