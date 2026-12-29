#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.parts/TacticalUnit.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
inline void GameCore::AI::TacticalUnit::SetID(int iID) {
    this->m_iID = iID;
}
inline void GameCore::AI::TacticalUnit::SetAuxIntData(int iAuxData) {
    this->m_iAuxData = iAuxData;
}
inline int GameCore::AI::TacticalUnit::GetExpectedSelfDamage() const {
    return m_expectedSelfDamage;
}
inline int GameCore::AI::TacticalUnit::GetExpectedTargetDamage() const {
    return m_expectedTargetDamage;
}
inline void GameCore::AI::TacticalUnit::SetMovesToTarget(int iMoves) {
    this->m_iMovesToTarget = iMoves;
}
namespace GameCore::AI {
inline void TacticalUnit::SetUnitType(GameCore::UnitTypes type) { this->m_unitType = type; }
}
namespace GameCore::AI {
inline GameCore::UnitTypes TacticalUnit::GetUnitType() const { return m_unitType; }
}
namespace GameCore::AI {
inline void TacticalUnit::SetIntermediateLocation(const GameCore::PlotCoord & loc) {
    m_intermediateLocation = loc;
}
}
namespace GameCore::AI {
inline const GameCore::PlotCoord & TacticalUnit::GetIntermediateLocation() const {
    return m_intermediateLocation;
}
}
namespace GameCore::AI {
inline const GameCore::Map::Plot::Instance * TacticalUnit::GetTarget() const { return m_pTarget; }
}
namespace GameCore::AI {
inline bool TacticalUnit::operator<(const GameCore::AI::TacticalUnit & unit) const {
    return GetMovesToTarget() < unit.GetMovesToTarget();
}
}
inline void GameCore::AI::TacticalUnit::SetExpectedTargetDamage(int damage) {
    this->m_expectedTargetDamage = damage;
}
inline void GameCore::AI::TacticalUnit::SetExpectedSelfDamage(int damage) {
    this->m_expectedSelfDamage = damage;
}
inline int GameCore::AI::TacticalUnit::GetMovesToTarget() const {
    return m_iMovesToTarget;
}
