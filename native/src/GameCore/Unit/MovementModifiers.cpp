#include "GameCore/Unit/MovementModifiers.hpp"
#include <algorithm>

namespace GameCore::Unit {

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

} // namespace GameCore::Unit
