#pragma once
#include "GameCore/Unit/HealthModifiers.hpp"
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
