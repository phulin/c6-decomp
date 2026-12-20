#include "GameCore/AI/TacticalUnit.hpp"
#include "GameCore/Map/Plot/Instance.hpp"

// Linux XP2 RVA 0x21a3560
void GameCore::AI::TacticalUnit::SetID(int iID) {
    this->m_iID = iID;
}

// Linux XP2 RVA 0x21a3580
void GameCore::AI::TacticalUnit::SetAuxIntData(int iAuxData) {
    this->m_iAuxData = iAuxData;
}

// Linux XP2 RVA 0x21a36a0
int GameCore::AI::TacticalUnit::GetID() const {
    return m_iID;
}

// Linux XP2 RVA 0x21a3930
int GameCore::AI::TacticalUnit::GetExpectedSelfDamage() const {
    return m_expectedSelfDamage;
}

// Linux XP2 RVA 0x21a3940
int GameCore::AI::TacticalUnit::GetExpectedTargetDamage() const {
    return m_expectedTargetDamage;
}

// Linux XP2 RVA 0x21a3a60
int GameCore::AI::TacticalUnit::GetAuxIntData() const {
    return m_iAuxData;
}

// Linux XP2 RVA 0x21a3bb0
void GameCore::AI::TacticalUnit::SetMovesToTarget(int iMoves) {
    this->m_iMovesToTarget = iMoves;
}

// Linux XP2 RVA 0x21a3c10
void GameCore::AI::TacticalUnit::SetExpectedTargetDamage(int damage) {
    this->m_expectedTargetDamage = damage;
}

// Linux XP2 RVA 0x21a3c20
void GameCore::AI::TacticalUnit::SetExpectedSelfDamage(int damage) {
    this->m_expectedSelfDamage = damage;
}

// Linux XP2 RVA 0x21a6d40
int GameCore::AI::TacticalUnit::GetMovesToTarget() const {
    return m_iMovesToTarget;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x21a3570
void TacticalUnit::SetUnitType(GameCore::UnitTypes type) { this->m_unitType = type; }

// Linux XP2 RVA 0x21a3600
void TacticalUnit::SetTarget(const GameCore::Map::Plot::Instance * pPlot) { this->m_pTarget = pPlot; }

// Linux XP2 RVA 0x21a3690
GameCore::UnitTypes TacticalUnit::GetUnitType() const { return m_unitType; }

// Linux XP2 RVA 0x21a36d0
void TacticalUnit::SetIntermediateLocation(const GameCore::PlotCoord & loc) {
    m_intermediateLocation = loc;
}

// Linux XP2 RVA 0x21a3a10
const GameCore::PlotCoord & TacticalUnit::GetIntermediateLocation() const {
    return m_intermediateLocation;
}

// Linux XP2 RVA 0x21a3a20
const GameCore::Map::Plot::Instance * TacticalUnit::GetTarget() const { return m_pTarget; }

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x21a6d10
bool TacticalUnit::operator<(const GameCore::AI::TacticalUnit & unit) const {
    return GetMovesToTarget() < unit.GetMovesToTarget();
}

} // namespace GameCore::AI
