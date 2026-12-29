#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
inline bool GameCore::AI::Planning::PlotsOnly::GetsCombatInfo() const {
    return false;
}
namespace GameCore::AI::Planning {
inline PlotsOnly::iterator PlotsOnly::begin() {
    return m_plots.begin();
}
}
namespace GameCore::AI::Planning {
inline PlotsOnly::iterator PlotsOnly::end() {
    return m_plots.end();
}
}
