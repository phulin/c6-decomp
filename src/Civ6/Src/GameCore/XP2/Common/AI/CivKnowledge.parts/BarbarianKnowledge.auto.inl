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
inline BarbarianKnowledge::BarbarianKnowledge(const GameCore::Map::Plot::Instance & plot)
    : m_campLocation(plot.GetLocation()), m_turnsSinceObservation(0), m_guard(UnitTypes::NO_UNIT) {}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
