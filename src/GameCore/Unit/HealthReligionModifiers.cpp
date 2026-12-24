#include "GameCore/Unit/HealthReligionModifiers.hpp"

namespace GameCore::Unit {

// Linux XP2 RVA 0x2bf5640
int HealthReligionModifiers::GetExtraFriendlyHealReligion() const {
    return m_iExtraFriendlyHealReligion;
}

// Linux XP2 RVA 0x2bf5650
int HealthReligionModifiers::GetExtraEnemyHealReligion() const {
    return m_iExtraEnemyHealReligion;
}

// Linux XP2 RVA 0x2bf5660
int HealthReligionModifiers::GetExtraNeutralHealReligion() const {
    return m_iExtraNeutralHealReligion;
}

// Linux XP2 RVA 0x2c2c330
void HealthReligionModifiers::ChangeFriendlyTerritoryHealReligion(int iChange) {
    m_iExtraFriendlyHealReligion += iChange;
}

// Linux XP2 RVA 0x2c2c340
void HealthReligionModifiers::ChangeNeutralTerritoryHealReligion(int iChange) {
    m_iExtraNeutralHealReligion += iChange;
}

// Linux XP2 RVA 0x2c2c350
void HealthReligionModifiers::ChangeEnemyTerritoryHealReligion(int iChange) {
    m_iExtraEnemyHealReligion += iChange;
}

// Linux XP2 RVA 0x2c2bff0
void HealthReligionModifiers::Reset() {
    *this = {};
}

// Linux XP2 RVA 0x2c2c320
void HealthReligionModifiers::ChangeUniversalHealingReligion(int iChange) {
    m_iExtraEnemyHealReligion += iChange;
    m_iExtraNeutralHealReligion += iChange;
    m_iExtraFriendlyHealReligion += iChange;
}

} // namespace GameCore::Unit
