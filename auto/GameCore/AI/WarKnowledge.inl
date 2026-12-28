#pragma once
#include "GameCore/AI/WarKnowledge.hpp"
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
#include "GameCore/Player/CityID.hpp"
#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/CityKnowledge.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/AI/WarKnowledgeOpponent.inl"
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
