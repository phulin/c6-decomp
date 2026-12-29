#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/WarKnowledgeOpponent.inl"
#include "au/GameCore/AI/WarKnowledge.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x1fff9f0
void WarKnowledge::LogWarKnowledge(int gameTurn, PlayerTypes owner, Interfaces::ILogFile1* log) const {
    if (m_opponent != PlayerTypes(-1) && log)
        log->Message("%d, %d, WAR %d, , %s active, %3.2f, %3.2f", gameTurn, owner, m_opponent,
                     m_isActive ? "Is" : "Not", m_currentTally.AsFloat(), m_goalScore.AsFloat());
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
