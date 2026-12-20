#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/AI/TechTreeAnalysis.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Religious.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Instance.hpp"

// Linux XP2 RVA 0x2189db0
int GameCore::AI::TechTreeAnalysis::GetNumTurns() const {
    return m_turnsToResearch;
}

// Linux XP2 RVA 0x2189dc0
bool GameCore::AI::TechTreeAnalysis::HasBoost() const {
    return m_hasBoost;
}

// Linux XP2 RVA 0x2189f60
bool GameCore::AI::TechTreeAnalysis::HasTech() const {
    return m_hasTech;
}

// Linux XP2 RVA 0x218a5f0
bool GameCore::AI::TechTreeAnalysis::IsLeaf() const {
    return m_isLeaf;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x2184100
TechTreeAnalysis::TechTreeAnalysis()
    : m_tech{-1}, m_nextTech{-1}, m_player(nullptr),
    m_value{}, m_fullValue{}, m_hasTech(false), m_hasBoost(false), m_isLeaf(false),
    m_isRepeatable(false), m_turnsToResearch(-1) {}

// Linux XP2 RVA 0x21843a0
void TechTreeAnalysis::Reset() {
    m_turnsToResearch = -1;
    m_units.clear();
    m_buildings.clear();
}

// Linux XP2 RVA 0x2189d00
GameCore::TechTypes TechTreeAnalysis::GoalTech() const { return m_tech; }

// Linux XP2 RVA 0x2189d70
GameCore::TechTypes TechTreeAnalysis::NextTech() const { return m_nextTech; }

// Linux XP2 RVA 0x2189fb0
int TechTreeAnalysis::GetNumUnits() const { return static_cast<int>(m_units.size()); }

// Linux XP2 RVA 0x2189fc0
GameCore::UnitTypes TechTreeAnalysis::GetUnit(int i) const { return m_units[i]; }

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x2184170
TechTreeAnalysis::~TechTreeAnalysis() = default;

} // namespace GameCore::AI
