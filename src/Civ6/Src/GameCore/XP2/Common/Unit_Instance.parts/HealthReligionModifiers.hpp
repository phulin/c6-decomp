#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;

namespace GameCore::Unit {

class HealthReligionModifiers {
public:
    int m_iExtraEnemyHealReligion;
    int m_iExtraNeutralHealReligion;
    int m_iExtraFriendlyHealReligion;
    bool m_bCanHealAfterActionReligion;
    // XP2 declaration 0x2c2c320
    void ChangeUniversalHealingReligion(int iChange);
    // XP2 declaration 0x2c2c330
    void ChangeFriendlyTerritoryHealReligion(int iChange);
    // XP2 declaration 0x2c2c340
    void ChangeNeutralTerritoryHealReligion(int iChange);
    // XP2 declaration 0x2c2c350
    void ChangeEnemyTerritoryHealReligion(int iChange);
    // XP2 declaration 0x2bf5650
    int GetExtraEnemyHealReligion() const;
    // XP2 declaration 0x2bf5660
    int GetExtraNeutralHealReligion() const;
    // XP2 declaration 0x2bf5640
    int GetExtraFriendlyHealReligion() const;
    bool CanHealAfterActionReligion() const;
    void SetHealAfterActionReligion(bool);
    // XP2 declaration 0x2c2bff0
    void Reset();
    // XP2 declaration 0x2c2ca60
    AutoVariableString toString() const;
};

} // namespace GameCore::Unit
