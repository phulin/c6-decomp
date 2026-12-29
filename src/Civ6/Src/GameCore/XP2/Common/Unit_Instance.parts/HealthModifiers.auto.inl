#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthModifiers.hpp"
namespace GameCore::Unit {
inline int HealthModifiers::GetExtraFriendlyHeal() const {
    return m_iExtraFriendlyHeal;
}
}
namespace GameCore::Unit {
inline int HealthModifiers::GetExtraEnemyHeal() const {
    return m_iExtraEnemyHeal;
}
}
namespace GameCore::Unit {
inline int HealthModifiers::GetExtraNeutralHeal() const {
    return m_iExtraNeutralHeal;
}
}
namespace GameCore::Unit {
inline void HealthModifiers::ChangeFriendlyTerritoryHeal(int iChange) {
    m_iExtraFriendlyHeal += iChange;
}
}
namespace GameCore::Unit {
inline void HealthModifiers::ChangeNeutralTerritoryHeal(int iChange) {
    m_iExtraNeutralHeal += iChange;
}
}
namespace GameCore::Unit {
inline void HealthModifiers::ChangeEnemyTerritoryHeal(int iChange) {
    m_iExtraEnemyHeal += iChange;
}
}
namespace GameCore::Unit {
inline void HealthModifiers::Reset() {
    *this = {};
}
}
namespace GameCore::Unit {
inline void HealthModifiers::ChangeUniversalHealing(int iChange) {
    m_iExtraEnemyHeal += iChange;
    m_iExtraNeutralHeal += iChange;
    m_iExtraFriendlyHeal += iChange;
}
}
inline bool GameCore::Unit::HealthModifiers::CanHealAfterAction() const { return m_bCanHealAfterAction; }
inline void GameCore::Unit::HealthModifiers::SetHealAfterAction(bool value) { this->m_bCanHealAfterAction = value; }
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Unit {
inline AutoVariableString HealthModifiers::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text.sprintf("m_iExtraEnemyHeal: %i, m_iExtraNeutralHeal: %i, m_iExtraFriendlyHeal: %i, m_bCanHealAfterAction: %i",
        m_iExtraEnemyHeal, m_iExtraNeutralHeal, m_iExtraFriendlyHeal, m_bCanHealAfterAction);
    return text;
}
}
