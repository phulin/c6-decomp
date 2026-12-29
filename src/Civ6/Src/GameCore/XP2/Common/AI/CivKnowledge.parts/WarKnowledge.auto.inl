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
inline void WarKnowledge::DecayScore() {
    const int SCORE_DECAY = 10;
    int decayAmount = m_currentTally.Abs() > GameCore::FixedPoint{1000}
        ? SCORE_DECAY * 10 : SCORE_DECAY;
    if (m_currentTally.IsPositive()) {
        m_currentTally = std::max(
            m_currentTally - GameCore::FixedPoint{decayAmount}, GameCore::FixedPoint{0});
    } else {
        m_currentTally = std::min(
            m_currentTally + GameCore::FixedPoint{decayAmount}, GameCore::FixedPoint{0});
    }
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
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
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
namespace GameCore::AI {
inline void WarKnowledge::Initialize(GameCore::PlayerTypes opponent, GameCore::WarTypes, GameCore::FixedPoint goalScore) {
    m_opponent = opponent;
    m_goalScore = goalScore;
    m_currentTally = 0;
    m_isActive = true;
}
}
namespace GameCore::AI {
inline void WarKnowledge::CaptureCity(GameCore::Player::CityID city) {}
}
namespace GameCore::AI {
inline void WarKnowledge::ImprovementPillaged(GameCore::ImprovementTypes improvement, bool mine) {
    m_currentTally += FixedPointT<8>(mine ? -30 : 30);
}
}
namespace GameCore::AI {
inline void WarKnowledge::CaptureUnit(GameCore::UnitTypes capturedUnit, GameCore::FixedPoint unitValue) {
    m_currentTally += unitValue;
}
}
namespace GameCore::AI {
inline void WarKnowledge::BuildingPillaged(GameCore::BuildingTypes building, bool mine) {
    const int baseValue = Definitions::GetBuildingDefinitions().At(unsigned(building))->GetCost();
    const int sign = 2 * !mine - 1;
    const int value = sign * (baseValue >> 2);
    m_currentTally += FixedPointT<8>(value);
}
}
namespace GameCore::AI {
inline void WarKnowledge::DistrictPillaged(GameCore::DistrictTypes district, bool mine) {
    const int baseValue = Definitions::GetDistrictDefinitions().At(unsigned(district))->GetCost();
    const int sign = 2 * !mine - 1;
    const int value = sign * (baseValue >> 2);
    m_currentTally += FixedPointT<8>(value);
}
}
