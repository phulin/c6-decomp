#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;

namespace GameCore::Unit {

class MovementModifiers {
public:
    int m_iExtraMoves;
    int m_iClearTerrainStartMovement;
    int m_iFriendlyTerritoryStartMovement;
    int m_iEnemyTerritoryStartMovement;
    int m_iJumpRange;
    bool m_bEnterForeignLands;
    bool m_bIgnoreRivers;
    bool m_bIgnoreCliffs;
    bool m_bIgnoreShores;
    bool m_bEscortMobility;
    bool m_bCanParadrop;
    // XP2 declaration 0x2c2c390
    int GetExtraMoves() const;
    // XP2 declaration 0x2422cc0
    void ChangeExtraMoves(int iChange);
    // XP2 declaration 0x2c2c3a0
    int GetClearTerrainStartMovement() const;
    // XP2 declaration 0x2422640
    void ChangeClearTerrainStartMovement(int iChange);
    // XP2 declaration 0x2c2c3b0
    int GetFriendlyTerritoryStartMovement() const;
    // XP2 declaration 0x2422960
    void ChangeFriendlyTerritoryStartMovement(int iChange);
    // XP2 declaration 0x2c2c3c0
    int GetEnemyTerritoryStartMovement() const;
    // XP2 declaration 0x242ced0
    void ChangeEnemyTerritoryStartMovement(int iChange);
    // XP2 declaration 0x2ad8180
    bool IsEnterForeignLands() const;
    // XP2 declaration 0x24227d0
    void SetEnterForeignLands(bool bNewValue);
    // XP2 declaration 0x293ea20
    bool CanIgnoreRivers() const;
    // XP2 declaration 0x2422ab0
    void SetIgnoreRivers(bool bCanIgnore);
    // XP2 declaration 0x293ea10
    bool CanIgnoreCliffs() const;
    // XP2 declaration 0x2422a60
    void SetIgnoreCliffs(bool bCanIgnore);
    // XP2 declaration 0x293ea00
    bool CanIgnoreShores() const;
    // XP2 declaration 0x2422ad0
    void SetIgnoreShores(bool bCanIgnore);
    // XP2 declaration 0x293e9f0
    bool HasEscortMobility() const;
    // XP2 declaration 0x2422820
    void SetEscortMobility(bool bNewValue);
    // XP2 declaration 0x2702c70
    bool CanParadrop() const;
    // XP2 declaration 0x2429000
    void SetCanParadrop(bool bNewValue);
    // XP2 declaration 0x2d8b370
    int GetJumpRange() const;
    // XP2 declaration 0x242cf70
    void SetJumpRange(int iNewValue);
    // XP2 declaration 0x2c2c050
    void Reset();
    // XP2 declaration 0x2c2cac0
    AutoVariableString toString() const;
};

} // namespace GameCore::Unit
