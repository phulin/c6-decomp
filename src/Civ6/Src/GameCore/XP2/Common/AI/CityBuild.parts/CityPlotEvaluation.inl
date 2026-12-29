#pragma once

#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x1fe5020
inline const GameCore::AI::CityPlotInfo & CityPlotEvaluation::GetEvaluation() const { return m_evaluation; }

} // namespace GameCore::AI
