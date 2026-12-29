#pragma once

#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
inline int GameCore::City::Combat::GetRangedStrikeStrengthModifier() const {
    return m_iRangedStrikeStrengthModifier;
}
inline bool GameCore::City::Combat::HasSiegeProtection() const {
    return m_bSiegeProtection;
}
namespace GameCore::City {
inline void Combat::ChangeOuterDefenseStrengthModifier(int iDelta) {
    m_iOuterDefenseStrengthModifier += iDelta;
}
}
namespace GameCore::City {
inline int Combat::GetOuterDefenseStrengthModifier() const {
    return m_iOuterDefenseStrengthModifier;
}
}
namespace GameCore::City {
inline void Combat::ChangeInnerDefenseStrengthModifier(int iDelta) {
    m_iInnerDefenseStrengthModifier += iDelta;
}
}
namespace GameCore::City {
inline int Combat::GetInnerDefenseStrengthModifier() const {
    return m_iInnerDefenseStrengthModifier;
}
}
namespace GameCore::City {
inline void Combat::ChangeRangedStrikeStrengthModifier(int iDelta) {
    m_iRangedStrikeStrengthModifier += iDelta;
}
}
namespace GameCore::City {
inline void Combat::ChangeHitPointsModifier(int iDelta) {
    m_iHitPointsModifier += iDelta;
}
}
namespace GameCore::City {
inline void Combat::ChangeAttackRangeModifier(int iDelta) {
    m_iAttackRangeModifier += iDelta;
}
}
namespace GameCore::City {
inline int Combat::GetAttackRangeModifier() const {
    return m_iAttackRangeModifier;
}
}
namespace GameCore::City {
inline void Combat::ChangeAntiAirDefenseBonus(int iDelta) {
    m_iAntiAirDefenseBonus += iDelta;
}
}
namespace GameCore::City {
inline int Combat::GetAntiAirDefenseBonus() const {
    return m_iAntiAirDefenseBonus;
}
}
namespace GameCore::City {
inline void Combat::ChangeCityCombatBonus(int iDelta) {
    m_iCityCombatBonus += iDelta;
}
}
namespace GameCore::City {
inline int Combat::GetCityCombatBonus() const {
    return m_iCityCombatBonus;
}
}
namespace GameCore::City {
inline void Combat::ChangeCityFriendlyCombatBonus(int iDelta) {
    m_iCityFriendlyCombatBonus += iDelta;
}
}
namespace GameCore::City {
inline int Combat::GetCityFriendlyCombatBonus() const {
    return m_iCityFriendlyCombatBonus;
}
}
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::City {
inline GameCore::City::Instance & Combat::EditCity() {
    return *m_pkCity;
}
}
namespace GameCore::City {
inline const GameCore::City::Instance & Combat::GetCity() const {
    return *m_pkCity;
}
}
inline int GameCore::City::Combat::GetHitPointsModifier() const {
    return m_iHitPointsModifier;
}
namespace GameCore::City {
inline AutoVariableString Combat::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text.sprintf("m_iOuterDefenseStrengthModifier=%i, m_iInnerDefenseStrengthModifier=%i, m_iRangedStrikeStrengthModifier=%i, m_bSiegeProtection=%i",
        m_iOuterDefenseStrengthModifier, m_iInnerDefenseStrengthModifier,
        m_iRangedStrikeStrengthModifier, m_bSiegeProtection);
    return text;
}
}
