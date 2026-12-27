#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/AI/WarKnowledge.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/CityKnowledge.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/AI/WarKnowledgeOpponent.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x1fff550
WarKnowledge::WarKnowledge()
    : m_opponent(static_cast<decltype(m_opponent)>(-1)), m_isActive(false), m_goalScore(static_cast<decltype(m_goalScore)>(0)), m_currentTally(static_cast<decltype(m_currentTally)>(0)) {}

// Linux XP2 RVA 0x1fff9f0
void WarKnowledge::LogWarKnowledge(int gameTurn, PlayerTypes owner, Interfaces::ILogFile1* log) const {
    if (log && m_opponent != PlayerTypes(-1))
        log->Message("%d, %d, WAR %d, , %s active, %3.2f, %3.2f", gameTurn, owner, m_opponent,
                     m_isActive ? "Is" : "Not", m_currentTally.AsFloat(), m_goalScore.AsFloat());
}

// Linux XP2 RVA 0x2004700
GameCore::FixedPoint WarKnowledge::CurrentWarScore() const {
    return m_currentTally;
}

// Linux XP2 RVA 0x1fff5b0
void WarKnowledge::DecayScore() {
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

// Linux XP2 RVA 0x1fff6a0
void WarKnowledge::CaptureCity(GameCore::Player::CityID city) {}

// Linux XP2 RVA 0x1fff790
void WarKnowledge::ImprovementPillaged(GameCore::ImprovementTypes improvement, bool mine) {
    m_currentTally += FixedPointT<8>(mine ? -30 : 30);
}

// Linux XP2 RVA 0x1fff8b0
void WarKnowledge::CityAttacked(GameCore::Player::CityID city, const GameCore::AI::CityKnowledge & knowledge, bool mine) {
    const auto value = ValueManager::CityValue(knowledge, nullptr);
    m_currentTally += value * FixedPointT<8>(mine ? -1 : 1) * FixedPointT<8>(0.02f);
}

// Linux XP2 RVA 0x1fff950
void WarKnowledge::LoseCity(GameCore::Player::CityID city, const GameCore::AI::CityKnowledge & knowledge, bool isMyCity) {
    const auto value = ValueManager::CityValue(knowledge, nullptr);
    m_currentTally += value * FixedPointT<8>(0.3f) * FixedPointT<8>(isMyCity ? -1 : 1);
}

// Linux XP2 RVA 0x1fff690
void WarKnowledge::CaptureUnit(GameCore::UnitTypes capturedUnit, GameCore::FixedPoint unitValue) {
    m_currentTally += unitValue;
}

// Linux XP2 RVA 0x2004720
GameCore::FixedPoint WarKnowledge::Goal() const {
    return m_goalScore;
}

// Linux XP2 RVA 0x1fff6b0
void WarKnowledge::EnemyKilledMyUnit(const GameCore::Unit::Instance * unit) {
    const int baseValue = unit->GetDefinition()->GetCost();
    const int score = (baseValue >> 2) + ((baseValue >> 4) * (unit->GetExperience().GetLevel() - 1));
    m_currentTally -= GameCore::FixedPoint{score};
}

// Linux XP2 RVA 0x1fff720
void WarKnowledge::KilledEnemyUnit(const GameCore::Unit::Instance * unit) {
    const int baseValue = unit->GetDefinition()->GetCost();
    const int score = (baseValue >> 2) + ((baseValue >> 4) * (unit->GetExperience().GetLevel() - 1));
    m_currentTally += GameCore::FixedPoint{score};
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x1fff7d0
void WarKnowledge::BuildingPillaged(GameCore::BuildingTypes building, bool mine) {
    const int baseValue = Definitions::GetBuildingDefinitions().At(unsigned(building))->GetCost();
    const int sign = 2 * !mine - 1;
    const int value = sign * (baseValue >> 2);
    m_currentTally += FixedPointT<8>(value);
}

// Linux XP2 RVA 0x1fff840
void WarKnowledge::DistrictPillaged(GameCore::DistrictTypes district, bool mine) {
    const int baseValue = Definitions::GetDistrictDefinitions().At(unsigned(district))->GetCost();
    const int sign = 2 * !mine - 1;
    const int value = sign * (baseValue >> 2);
    m_currentTally += FixedPointT<8>(value);
}

} // namespace GameCore::AI
