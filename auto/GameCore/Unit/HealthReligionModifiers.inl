#pragma once
#include "GameCore/Unit/HealthReligionModifiers.hpp"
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
