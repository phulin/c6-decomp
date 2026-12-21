#include "GameCore/City/Combat.hpp"
#include "GameCore/ParentPtr.inl"

namespace GameCore::City {

// Linux XP2 RVA 0x28720e0
GameCore::City::Instance & Combat::EditCity() {
    return *m_pkCity;
}

// Linux XP2 RVA 0x28720f0
const GameCore::City::Instance & Combat::GetCity() const {
    return *m_pkCity;
}

} // namespace GameCore::City

#include "GameCore/District/Instance.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/City/Instance.hpp"

// Linux XP2 RVA 0x2872100
int GameCore::City::Combat::GetHitPointsModifier() const {
    return m_iHitPointsModifier;
}

// Linux XP2 RVA 0x2921ab0
int GameCore::City::Combat::GetRangedStrikeStrengthModifier() const {
    return m_iRangedStrikeStrengthModifier;
}

// Linux XP2 RVA 0x2921ac0
bool GameCore::City::Combat::HasSiegeProtection() const {
    return m_bSiegeProtection;
}

namespace GameCore::City {

// Linux XP2 RVA 0x2871b60
void Combat::Initialize(GameCore::City::Instance * pkCity) {
    m_pkCity = pkCity;
    m_iOuterDefenseStrengthModifier = 0;
    m_iInnerDefenseStrengthModifier = 0;
    m_iRangedStrikeStrengthModifier = 0;
    m_iHitPointsModifier = 0;
    m_bSiegeProtection = false;
    m_iAntiAirDefenseBonus = 0;
    m_iCityCombatBonus = 0;
    m_iCityFriendlyCombatBonus = 0;
    m_iAttackRangeModifier = 0;
}

// Linux XP2 RVA 0x2420290
void Combat::ChangeOuterDefenseStrengthModifier(int iDelta) {
    m_iOuterDefenseStrengthModifier += iDelta;
}

// Linux XP2 RVA 0x2921a70
int Combat::GetOuterDefenseStrengthModifier() const {
    return m_iOuterDefenseStrengthModifier;
}

// Linux XP2 RVA 0x2420270
void Combat::ChangeInnerDefenseStrengthModifier(int iDelta) {
    m_iInnerDefenseStrengthModifier += iDelta;
}

// Linux XP2 RVA 0x2921aa0
int Combat::GetInnerDefenseStrengthModifier() const {
    return m_iInnerDefenseStrengthModifier;
}

// Linux XP2 RVA 0x2420410
void Combat::ChangeRangedStrikeStrengthModifier(int iDelta) {
    m_iRangedStrikeStrengthModifier += iDelta;
}

// Linux XP2 RVA 0x241f760
void Combat::ChangeHitPointsModifier(int iDelta) {
    m_iHitPointsModifier += iDelta;
}

// Linux XP2 RVA 0x242b690
void Combat::ChangeAttackRangeModifier(int iDelta) {
    m_iAttackRangeModifier += iDelta;
}

// Linux XP2 RVA 0x2921b00
int Combat::GetAttackRangeModifier() const {
    return m_iAttackRangeModifier;
}

// Linux XP2 RVA 0x2871fe0
void Combat::SetSiegeProtection(bool bProtected) {
    m_bSiegeProtection = bProtected;
    m_pkCity->EditDistrict().SetSiegeStatus(m_pkCity->GetDistrict().IsBesieged());
}

// Linux XP2 RVA 0x2428440
void Combat::ChangeAntiAirDefenseBonus(int iDelta) {
    m_iAntiAirDefenseBonus += iDelta;
}

// Linux XP2 RVA 0x2be23a0
int Combat::GetAntiAirDefenseBonus() const {
    return m_iAntiAirDefenseBonus;
}

// Linux XP2 RVA 0x2428520
void Combat::ChangeCityCombatBonus(int iDelta) {
    m_iCityCombatBonus += iDelta;
}

// Linux XP2 RVA 0x2be23f0
int Combat::GetCityCombatBonus() const {
    return m_iCityCombatBonus;
}

// Linux XP2 RVA 0x242b330
void Combat::ChangeCityFriendlyCombatBonus(int iDelta) {
    m_iCityFriendlyCombatBonus += iDelta;
}

// Linux XP2 RVA 0x2be2430
int Combat::GetCityFriendlyCombatBonus() const {
    return m_iCityFriendlyCombatBonus;
}

} // namespace GameCore::City
