#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/MovementModifiers.hpp"
namespace GameCore::Unit {
inline void MovementModifiers::Reset() {
    m_iExtraMoves = 0;
    m_iClearTerrainStartMovement = 0;
    m_iFriendlyTerritoryStartMovement = 0;
    m_iEnemyTerritoryStartMovement = 0;
    m_iJumpRange = 0;
    m_bEnterForeignLands = false;
    m_bIgnoreRivers = false;
    m_bIgnoreCliffs = false;
    m_bIgnoreShores = false;
    m_bEscortMobility = false;
    m_bCanParadrop = false;
}
}
namespace GameCore::Unit {
inline void MovementModifiers::ChangeClearTerrainStartMovement(int iChange) {
    m_iClearTerrainStartMovement += iChange;
    if (m_iClearTerrainStartMovement < 0) m_iClearTerrainStartMovement = 0;
}
}
namespace GameCore::Unit {
inline void MovementModifiers::ChangeFriendlyTerritoryStartMovement(int iChange) {
    m_iFriendlyTerritoryStartMovement += iChange;
    if (m_iFriendlyTerritoryStartMovement < 0) m_iFriendlyTerritoryStartMovement = 0;
}
}
namespace GameCore::Unit {
inline void MovementModifiers::ChangeExtraMoves(int iChange) {
    m_iExtraMoves += iChange;
}
}
namespace GameCore::Unit {
inline void MovementModifiers::SetCanParadrop(bool bNewValue) {
    m_bCanParadrop = bNewValue;
}
}
namespace GameCore::Unit {
inline void MovementModifiers::ChangeEnemyTerritoryStartMovement(int iChange) {
    m_iEnemyTerritoryStartMovement += iChange;
    if (m_iEnemyTerritoryStartMovement < 0) m_iEnemyTerritoryStartMovement = 0;
}
}
namespace GameCore::Unit {
inline void MovementModifiers::SetJumpRange(int iNewValue) {
    m_iJumpRange = iNewValue;
}
}
namespace GameCore::Unit {
inline bool MovementModifiers::CanParadrop() const {
    return m_bCanParadrop;
}
}
namespace GameCore::Unit {
inline int MovementModifiers::GetExtraMoves() const {
    return m_iExtraMoves;
}
}
namespace GameCore::Unit {
inline int MovementModifiers::GetClearTerrainStartMovement() const {
    return m_iClearTerrainStartMovement;
}
}
namespace GameCore::Unit {
inline int MovementModifiers::GetFriendlyTerritoryStartMovement() const {
    return m_iFriendlyTerritoryStartMovement;
}
}
namespace GameCore::Unit {
inline int MovementModifiers::GetEnemyTerritoryStartMovement() const {
    return m_iEnemyTerritoryStartMovement;
}
}
namespace GameCore::Unit {
inline int MovementModifiers::GetJumpRange() const {
    return m_iJumpRange;
}
}
inline bool GameCore::Unit::MovementModifiers::IsEnterForeignLands() const { return m_bEnterForeignLands; }
inline void GameCore::Unit::MovementModifiers::SetEnterForeignLands(bool value) { this->m_bEnterForeignLands = value; }
inline void GameCore::Unit::MovementModifiers::SetIgnoreRivers(bool value) { this->m_bIgnoreRivers = value; }
inline bool GameCore::Unit::MovementModifiers::CanIgnoreCliffs() const { return m_bIgnoreCliffs; }
inline void GameCore::Unit::MovementModifiers::SetIgnoreCliffs(bool value) { this->m_bIgnoreCliffs = value; }
inline bool GameCore::Unit::MovementModifiers::CanIgnoreShores() const { return m_bIgnoreShores; }
inline void GameCore::Unit::MovementModifiers::SetIgnoreShores(bool value) { this->m_bIgnoreShores = value; }
inline bool GameCore::Unit::MovementModifiers::HasEscortMobility() const { return m_bEscortMobility; }
inline void GameCore::Unit::MovementModifiers::SetEscortMobility(bool value) { this->m_bEscortMobility = value; }
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Unit {
inline AutoVariableString MovementModifiers::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("m_iClearTerrainStartMovement: %i, m_iFriendlyTerritoryStartMovement: %i, m_iEnemyTerritoryStartMovement: %i, m_iExtraMoves: %i, m_bEnterForeignLands: %i, m_bIgnoreRivers: %i, m_bIgnoreCliffs: %i, m_bIgnoreShores: %i, m_bEscortMobility: %i, m_bCanParadrop: %i, m_iJumpRange: %i",
        m_iClearTerrainStartMovement, m_iFriendlyTerritoryStartMovement,
        m_iEnemyTerritoryStartMovement, m_iExtraMoves, m_bEnterForeignLands, m_bIgnoreRivers,
        m_bIgnoreCliffs, m_bIgnoreShores, m_bEscortMobility, m_bCanParadrop, m_iJumpRange);
    return text;
}
}
