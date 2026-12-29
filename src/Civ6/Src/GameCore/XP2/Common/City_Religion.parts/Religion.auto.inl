#pragma once
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
inline void GameCore::City::Religion::SetReligionIgnoreCombat(bool bNewValue) {
    this->m_bReligionIgnoreCombat = bNewValue;
}
inline void GameCore::City::Religion::SetReligionIgnorePressure(bool bNewValue) {
    this->m_bReligionIgnorePressure = bNewValue;
}
inline int GameCore::City::Religion::GetTurnsToNextReligion() const {
    return m_iTurnsToNextReligion;
}
inline bool GameCore::City::Religion::IsReligionIgnorePressure() const {
    return m_bReligionIgnorePressure;
}
inline bool GameCore::City::Religion::IsReligionIgnoreCombat() const {
    return m_bReligionIgnoreCombat;
}
namespace GameCore::City {
inline void Religion::ChangePressureModifier(int iDelta) {
    m_iPressureModifier += iDelta;
}
}
namespace GameCore::City {
inline void Religion::ChangeReligiousCombatBonus(int iDelta) {
    m_iReligiousCombatBonus += iDelta;
}
}
namespace GameCore::City {
inline int Religion::GetExtraReligiousHeal() const {
    return m_iExtraReligiousHeal;
}
}
namespace GameCore::City {
inline void Religion::ChangeExtraReligiousHeal(int iDelta) {
    m_iExtraReligiousHeal += iDelta;
}
}
namespace GameCore::City {
inline int Religion::GetNumExtraPromotions() const {
    return m_iNumExtraPromotions;
}
}
namespace GameCore::City {
inline void Religion::ChangeNumExtraPromotions(int iDelta) {
    m_iNumExtraPromotions += iDelta;
}
}
namespace GameCore::City {
inline const Instance& Religion::GetCity() const {
    return *m_pCity;
}
}
namespace GameCore::City {
inline ReligionTypes Religion::GetNextReligion() const {
    return m_eNextReligion;
}
}
namespace GameCore::City {
inline ReligionTypes Religion::GetLastRealReligion() const {
    return m_ePreviousRealReligion;
}
}
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
