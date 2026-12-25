#include "AutoVariableString.hpp"
#include "GameCore/Unit/MovementModifiers.hpp"
#include <algorithm>

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c2c050
void MovementModifiers::Reset() {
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

// Linux XP2 RVA 0x2422640
void MovementModifiers::ChangeClearTerrainStartMovement(int iChange) {
    m_iClearTerrainStartMovement = std::max(0, m_iClearTerrainStartMovement + iChange);
}

// Linux XP2 RVA 0x2422960
void MovementModifiers::ChangeFriendlyTerritoryStartMovement(int iChange) {
    m_iFriendlyTerritoryStartMovement = std::max(0, m_iFriendlyTerritoryStartMovement + iChange);
}

// Linux XP2 RVA 0x2422cc0
void MovementModifiers::ChangeExtraMoves(int iChange) {
    m_iExtraMoves += iChange;
}

// Linux XP2 RVA 0x2429000
void MovementModifiers::SetCanParadrop(bool bNewValue) {
    m_bCanParadrop = bNewValue;
}

// Linux XP2 RVA 0x242ced0
void MovementModifiers::ChangeEnemyTerritoryStartMovement(int iChange) {
    m_iEnemyTerritoryStartMovement = std::max(0, m_iEnemyTerritoryStartMovement + iChange);
}

// Linux XP2 RVA 0x242cf70
void MovementModifiers::SetJumpRange(int iNewValue) {
    m_iJumpRange = iNewValue;
}

// Linux XP2 RVA 0x2702c70
bool MovementModifiers::CanParadrop() const {
    return m_bCanParadrop;
}

// Linux XP2 RVA 0x2c2c390
int MovementModifiers::GetExtraMoves() const {
    return m_iExtraMoves;
}

// Linux XP2 RVA 0x2c2c3a0
int MovementModifiers::GetClearTerrainStartMovement() const {
    return m_iClearTerrainStartMovement;
}

// Linux XP2 RVA 0x2c2c3b0
int MovementModifiers::GetFriendlyTerritoryStartMovement() const {
    return m_iFriendlyTerritoryStartMovement;
}

// Linux XP2 RVA 0x2c2c3c0
int MovementModifiers::GetEnemyTerritoryStartMovement() const {
    return m_iEnemyTerritoryStartMovement;
}

// Linux XP2 RVA 0x2d8b370
int MovementModifiers::GetJumpRange() const {
    return m_iJumpRange;
}

// Linux XP2 RVA 0x2c2cac0
AutoVariableString MovementModifiers::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("m_iClearTerrainStartMovement: %i, m_iFriendlyTerritoryStartMovement: %i, m_iEnemyTerritoryStartMovement: %i, m_iExtraMoves: %i, m_bEnterForeignLands: %i, m_bIgnoreRivers: %i, m_bIgnoreCliffs: %i, m_bIgnoreShores: %i, m_bEscortMobility: %i, m_bCanParadrop: %i, m_iJumpRange: %i",
        m_iClearTerrainStartMovement, m_iFriendlyTerritoryStartMovement,
        m_iEnemyTerritoryStartMovement, m_iExtraMoves, m_bEnterForeignLands, m_bIgnoreRivers,
        m_bIgnoreCliffs, m_bIgnoreShores, m_bEscortMobility, m_bCanParadrop, m_iJumpRange);
    return text;
}

} // namespace GameCore::Unit

// Linux XP2 RVA 0x2ad8180
bool GameCore::Unit::MovementModifiers::IsEnterForeignLands() const { return m_bEnterForeignLands; }

// Linux XP2 RVA 0x24227d0
void GameCore::Unit::MovementModifiers::SetEnterForeignLands(bool value) { this->m_bEnterForeignLands = value; }

// Linux XP2 RVA 0x2422ab0
void GameCore::Unit::MovementModifiers::SetIgnoreRivers(bool value) { this->m_bIgnoreRivers = value; }

// Linux XP2 RVA 0x293ea10
bool GameCore::Unit::MovementModifiers::CanIgnoreCliffs() const { return m_bIgnoreCliffs; }

// Linux XP2 RVA 0x2422a60
void GameCore::Unit::MovementModifiers::SetIgnoreCliffs(bool value) { this->m_bIgnoreCliffs = value; }

// Linux XP2 RVA 0x293ea00
bool GameCore::Unit::MovementModifiers::CanIgnoreShores() const { return m_bIgnoreShores; }

// Linux XP2 RVA 0x2422ad0
void GameCore::Unit::MovementModifiers::SetIgnoreShores(bool value) { this->m_bIgnoreShores = value; }

// Linux XP2 RVA 0x293e9f0
bool GameCore::Unit::MovementModifiers::HasEscortMobility() const { return m_bEscortMobility; }

// Linux XP2 RVA 0x2422820
void GameCore::Unit::MovementModifiers::SetEscortMobility(bool value) { this->m_bEscortMobility = value; }

// Linux XP2 RVA 0x2c29c60
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::MovementModifiers & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
