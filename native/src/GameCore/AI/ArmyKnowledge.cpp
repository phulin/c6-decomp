#include "GameCore/AI/ArmyKnowledge.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/UnitInfo.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Definitions/Functions.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x1ffec50
void ArmyKnowledge::Initialize() {
    m_armySize.resize(Definitions::GetUnitDefinitions().GetCount());
}

// Linux XP2 RVA 0x1ffec70
void ArmyKnowledge::Uninitialize() {
    m_armySize = ArmyInfoList{};
}

// Linux XP2 RVA 0x1ffec80
void ArmyKnowledge::IncrementTurn() {
    for (auto& units : m_armySize) {
        for (auto it = units.begin(); it != units.end();) {
            if (it->TurnsSinceObservation++ >= 21) it = units.erase(it);
            else ++it;
        }
    }
}

// Linux XP2 RVA 0x1fff1a0
int ArmyKnowledge::Units(uint index, GameCore::AI::ArmyKnowledge::UnitInfoList & info) const {
    if (index >= m_armySize.size()) return 0;
    Context::Globals::GetMap();
    info.clear();
    for (const auto& unit : m_armySize[index]) info.push_back(unit);
    return int(info.size());
}

// Linux XP2 RVA 0x1fff230
void ArmyKnowledge::Reset() {
    for (auto& units : m_armySize) units.clear();
}

// Linux XP2 RVA 0x20bcfb0
uint ArmyKnowledge::size() const {
    return m_armySize.size();
}

// Linux XP2 RVA 0x20f3390
GameCore::AI::ArmyKnowledge::const_iterator ArmyKnowledge::begin() const {
    return m_armySize.begin();
}

// Linux XP2 RVA 0x20f33a0
GameCore::AI::ArmyKnowledge::const_iterator ArmyKnowledge::end() const {
    return m_armySize.end();
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x1ffec30
ArmyKnowledge::ArmyKnowledge() = default;

// Linux XP2 RVA 0x1ffec40
ArmyKnowledge::~ArmyKnowledge() = default;

// Linux XP2 RVA 0x1ffeee0
int ArmyKnowledge::operator[](uint index) const {
    return index < m_armySize.size() ? int(m_armySize[index].size()) : 0;
}

} // namespace GameCore::AI
