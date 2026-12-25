#include "AutoVariableString.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"

namespace GameCore::Unit {

// Linux XP2 RVA 0x2bf55d0
int HealthModifiers::GetExtraFriendlyHeal() const {
    return m_iExtraFriendlyHeal;
}

// Linux XP2 RVA 0x2bf55f0
int HealthModifiers::GetExtraEnemyHeal() const {
    return m_iExtraEnemyHeal;
}

// Linux XP2 RVA 0x2bf5610
int HealthModifiers::GetExtraNeutralHeal() const {
    return m_iExtraNeutralHeal;
}

// Linux XP2 RVA 0x2c2c2f0
void HealthModifiers::ChangeFriendlyTerritoryHeal(int iChange) {
    m_iExtraFriendlyHeal += iChange;
}

// Linux XP2 RVA 0x2c2c300
void HealthModifiers::ChangeNeutralTerritoryHeal(int iChange) {
    m_iExtraNeutralHeal += iChange;
}

// Linux XP2 RVA 0x2c2c310
void HealthModifiers::ChangeEnemyTerritoryHeal(int iChange) {
    m_iExtraEnemyHeal += iChange;
}

// Linux XP2 RVA 0x2c2bfe0
void HealthModifiers::Reset() {
    *this = {};
}

// Linux XP2 RVA 0x2c2c2e0
void HealthModifiers::ChangeUniversalHealing(int iChange) {
    m_iExtraEnemyHeal += iChange;
    m_iExtraNeutralHeal += iChange;
    m_iExtraFriendlyHeal += iChange;
}

// Linux XP2 RVA 0x2c2ca00
AutoVariableString HealthModifiers::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text.sprintf("m_iExtraEnemyHeal: %i, m_iExtraNeutralHeal: %i, m_iExtraFriendlyHeal: %i, m_bCanHealAfterAction: %i",
        m_iExtraEnemyHeal, m_iExtraNeutralHeal, m_iExtraFriendlyHeal, m_bCanHealAfterAction);
    return text;
}

} // namespace GameCore::Unit

// Linux XP2 RVA 0x26b0c80
bool GameCore::Unit::HealthModifiers::CanHealAfterAction() const { return m_bCanHealAfterAction; }

// Linux XP2 RVA 0x2423e70
void GameCore::Unit::HealthModifiers::SetHealAfterAction(bool value) { this->m_bCanHealAfterAction = value; }

// Linux XP2 RVA 0x2c29bc0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::HealthModifiers & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
