#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;

namespace GameCore::Unit {

class HealthModifiers {
public:
    int m_iExtraEnemyHeal;
    int m_iExtraNeutralHeal;
    int m_iExtraFriendlyHeal;
    bool m_bCanHealAfterAction;
    // XP2 declaration 0x2c2c2e0
    void ChangeUniversalHealing(int iChange);
    // XP2 declaration 0x2c2c2f0
    void ChangeFriendlyTerritoryHeal(int iChange);
    // XP2 declaration 0x2c2c300
    void ChangeNeutralTerritoryHeal(int iChange);
    // XP2 declaration 0x2c2c310
    void ChangeEnemyTerritoryHeal(int iChange);
    // XP2 declaration 0x2bf55f0
    int GetExtraEnemyHeal() const;
    // XP2 declaration 0x2bf5610
    int GetExtraNeutralHeal() const;
    // XP2 declaration 0x2bf55d0
    int GetExtraFriendlyHeal() const;
    // XP2 declaration 0x26b0c80
    bool CanHealAfterAction() const;
    // XP2 declaration 0x2423e70
    void SetHealAfterAction(bool bCanHeal);
    // XP2 declaration 0x2c2bfe0
    void Reset();
    // XP2 declaration 0x2c2ca00
    AutoVariableString toString() const;
};

} // namespace GameCore::Unit
