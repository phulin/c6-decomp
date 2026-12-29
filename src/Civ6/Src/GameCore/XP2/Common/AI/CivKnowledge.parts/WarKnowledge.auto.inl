#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
namespace GameCore::AI {
inline WarKnowledge::WarKnowledge()
    : m_opponent(static_cast<decltype(m_opponent)>(-1)), m_isActive(false), m_goalScore(static_cast<decltype(m_goalScore)>(0)), m_currentTally(static_cast<decltype(m_currentTally)>(0)) {}
}
namespace GameCore::AI {
inline GameCore::FixedPoint WarKnowledge::CurrentWarScore() const {
    return m_currentTally;
}
}

namespace GameCore::AI {
inline GameCore::FixedPoint WarKnowledge::Goal() const {
    return m_goalScore;
}
}
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/WarKnowledgeOpponent.inl"
