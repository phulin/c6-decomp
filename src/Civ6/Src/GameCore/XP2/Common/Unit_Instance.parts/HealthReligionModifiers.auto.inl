#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthReligionModifiers.hpp"
namespace GameCore::Unit {
inline int HealthReligionModifiers::GetExtraFriendlyHealReligion() const {
    return m_iExtraFriendlyHealReligion;
}
}
namespace GameCore::Unit {
inline int HealthReligionModifiers::GetExtraEnemyHealReligion() const {
    return m_iExtraEnemyHealReligion;
}
}
namespace GameCore::Unit {
inline int HealthReligionModifiers::GetExtraNeutralHealReligion() const {
    return m_iExtraNeutralHealReligion;
}
}
namespace GameCore::Unit {
inline void HealthReligionModifiers::ChangeFriendlyTerritoryHealReligion(int iChange) {
    m_iExtraFriendlyHealReligion += iChange;
}
}
namespace GameCore::Unit {
inline void HealthReligionModifiers::ChangeNeutralTerritoryHealReligion(int iChange) {
    m_iExtraNeutralHealReligion += iChange;
}
}
namespace GameCore::Unit {
inline void HealthReligionModifiers::ChangeEnemyTerritoryHealReligion(int iChange) {
    m_iExtraEnemyHealReligion += iChange;
}
}
namespace GameCore::Unit {
inline void HealthReligionModifiers::Reset() {
    *this = {};
}
}
namespace GameCore::Unit {
inline void HealthReligionModifiers::ChangeUniversalHealingReligion(int iChange) {
    m_iExtraEnemyHealReligion += iChange;
    m_iExtraNeutralHealReligion += iChange;
    m_iExtraFriendlyHealReligion += iChange;
}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Unit {
inline AutoVariableString HealthReligionModifiers::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text.sprintf("m_iExtraEnemyHealReligion: %i, m_iExtraNeutralHealReligion: %i, m_iExtraFriendlyHealReligion: %i, m_bCanHealAfterActionReligion: %i",
        m_iExtraEnemyHealReligion, m_iExtraNeutralHealReligion, m_iExtraFriendlyHealReligion,
        m_bCanHealAfterActionReligion);
    return text;
}
}
