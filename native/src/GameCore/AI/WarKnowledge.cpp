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

namespace GameCore::AI {

// Linux XP2 RVA 0x1fff550
WarKnowledge::WarKnowledge()
    : m_opponent{-1}, m_isActive(false), m_goalScore{}, m_currentTally{} {}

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

// Linux XP2 RVA 0x2003ff0
GameCore::PlayerTypes WarKnowledge::Opponent() const { return m_opponent; }

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x1fff7d0
void WarKnowledge::BuildingPillaged(GameCore::BuildingTypes building, bool mine) {
    const int value = Definitions::GetBuildingDefinitions().At(unsigned(building))->GetCost() >> 2;
    m_currentTally += FixedPointT<8>(mine ? -value : value);
}

// Linux XP2 RVA 0x1fff840
void WarKnowledge::DistrictPillaged(GameCore::DistrictTypes district, bool mine) {
    const int value = Definitions::GetDistrictDefinitions().At(unsigned(district))->GetCost() >> 2;
    m_currentTally += FixedPointT<8>(mine ? -value : value);
}

} // namespace GameCore::AI
