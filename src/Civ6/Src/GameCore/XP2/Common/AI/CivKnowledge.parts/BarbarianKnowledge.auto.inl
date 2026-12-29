#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/BarbarianKnowledge.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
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
}
namespace GameCore::AI {
inline BarbarianKnowledge::BarbarianKnowledge(const GameCore::Map::Plot::Instance & plot)
    : m_campLocation(plot.GetLocation()), m_turnsSinceObservation(0), m_guard(UnitTypes::NO_UNIT) {}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::AI {
inline void BarbarianKnowledge::IncrementTurn() {
    m_turnsSinceObservation = int(unsigned(m_turnsSinceObservation) + 1);
}
}
namespace GameCore::AI {
inline AutoVariableString BarbarianKnowledge::toString() const {
    AutoVariableString text;
    text.sprintf("Loc %d %d, Last Seen %d, Guard %d",
        m_campLocation.x, m_campLocation.y, m_turnsSinceObservation, m_guard);
    return text;
}
}
