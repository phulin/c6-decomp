#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Member.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
inline void GameCore::Combat::Member::SetEra(GameCore::EraTypes value) { this->m_eEra = value; }
inline const GameCore::PlotCoord & GameCore::Combat::Member::GetLocation() const { return m_kLocation; }
namespace GameCore::Combat {
inline Member::Member()
    : m_bfFlags(0), m_iDamageFrom(0), m_iDamageTo(0), m_iFinalDamageTo(0),
      m_iDefenseDamageTo(0), m_iFinalDefenseDamageTo(0), m_iMaxHitPoints(0),
      m_iMaxDefenseHitPoints(0), m_iExperienceChange(0),
      m_eCombatSubType(CombatSubTypes::NO_COMBAT_SUB_TYPE), m_eEra(EraTypes::NO_ERA) {}
}
namespace GameCore::Combat {
inline void Member::Clear() {
    m_ID.Reset();
    m_iCombatStrength = m_iStrengthModifier = 0;
    m_bfFlags = 0;
    m_iDamageFrom = m_iDamageTo = m_iFinalDamageTo = 0;
    m_iDefenseDamageTo = m_iFinalDefenseDamageTo = 0;
    m_iMaxHitPoints = m_iMaxDefenseHitPoints = 0;
    m_eCombatSubType = CombatSubTypes::NO_COMBAT_SUB_TYPE;
    m_eEra = EraTypes::NO_ERA;
    m_kLocation.SetInvalid();
    m_iExperienceChange = 0;
}
}
namespace GameCore::Combat {
inline bool Member::IsValid() const { return m_ID.IsValid(); }
}
namespace GameCore::Combat {
inline bool Member::IsUnit() const { return IsValid() && m_ID.GetType() == Player::ComponentID::UNIT; }
}
namespace GameCore::Combat {
inline Player::ComponentID Member::GetUnitID() const { return IsUnit() ? m_ID : Player::ComponentID(); }
}
namespace GameCore::Combat {
inline bool Member::IsDistrict() const { return IsValid() && m_ID.GetType() == Player::ComponentID::DISTRICT; }
}
namespace GameCore::Combat {
inline Player::ComponentID Member::GetDistrictID() const { return IsDistrict() ? m_ID : Player::ComponentID(); }
}
namespace GameCore::Combat {
inline void Member::SetFlag(Member::MemberFlags eFlag, bool bValue) {
    if (static_cast<unsigned>(eFlag) >= static_cast<unsigned>(MAX_FLAGS)) return;
    m_bfFlags &= ~(1 << eFlag);
    m_bfFlags |= bValue << eFlag;
}
}
namespace GameCore::Combat {
inline int Member::GetDamageFrom() const { return m_iDamageFrom; }
}
namespace GameCore::Combat {
inline int Member::GetDefenseDamageTo() const { return m_iDefenseDamageTo; }
}
namespace GameCore::Combat {
inline void Member::SetDefenseDamageTo(int iDamage) { m_iDefenseDamageTo = static_cast<int16>(iDamage); }
}
namespace GameCore::Combat {
inline void Member::SetFinalDefenseDamageTo(int iFinalDamage) { m_iFinalDefenseDamageTo = static_cast<int16>(iFinalDamage); }
}
namespace GameCore::Combat {
inline void Member::SetCombatStrength(int iCombatStrength) { m_iCombatStrength = static_cast<int16>(iCombatStrength); }
}
namespace GameCore::Combat {
inline void Member::SetStrengthModifier(int iStrengthModifier) {
    m_iStrengthModifier = static_cast<int16>(iStrengthModifier);
}
}
namespace GameCore::Combat {
inline void Member::SetMaxHitPoints(int iMaxHitPoints) { m_iMaxHitPoints = static_cast<int16>(iMaxHitPoints); }
}
namespace GameCore::Combat {
inline void Member::SetMaxDefenseHitPoints(int iMaxDefenseHitPoints) {
    m_iMaxDefenseHitPoints = static_cast<int16>(iMaxDefenseHitPoints);
}
}
namespace GameCore::Combat {
inline int Member::GetExperience() const { return m_iExperienceChange; }
}
namespace GameCore::Combat {
inline void Member::SetExperience(int iExperience) { m_iExperienceChange = static_cast<int16>(iExperience); }
}
#include "Reconstruction/inc/Localization/String.hpp"
inline GameCore::CombatSubTypes GameCore::Combat::Member::GetCombatSubType() const { return m_eCombatSubType; }
inline void GameCore::Combat::Member::SetCombatSubType(GameCore::CombatSubTypes value) { this->m_eCombatSubType = value; }
inline GameCore::EraTypes GameCore::Combat::Member::GetEra() const { return m_eEra; }
namespace GameCore::Combat {
inline void Member::SetID(const Player::ComponentID& id) { m_ID = id; }
}
namespace GameCore::Combat {
inline void Member::SetID(const Player::ComponentID* pid) { if (pid) m_ID = *pid; }
}
namespace GameCore::Combat {
inline void Member::SetLocation(const PlotCoord& kLocation) { m_kLocation = kLocation; }
}
namespace GameCore::Combat {
inline void Member::SetLocation(const PlotCoord* pkLocation) { if (pkLocation) m_kLocation = *pkLocation; }
}
namespace GameCore::Combat {
inline Member::PreviewText* Member::FindPreviewText(Member::PreviewTextType eType) {
    for (auto& group : m_CombatPreviewText)
        if (group.eType == eType) return &group;
    return nullptr;
}
}
namespace GameCore::Combat {
inline int Member::GetFinalDefenseDamageTo() const { return m_iFinalDefenseDamageTo; }
}
namespace GameCore::Combat {
inline int Member::GetMaxDefenseHitPoints() const { return m_iMaxDefenseHitPoints; }
}
namespace GameCore::Combat {
inline void Member::AddPreviewText(PreviewTextType type, const Localization::String& str) {
    if (str.IsEmpty()) return;
    if (auto* group = FindPreviewText(type)) {
        group->aTextStrings.push_back(str);
        return;
    }

    m_CombatPreviewText.push_back(static_cast<const PreviewText&>(PreviewText(type)));
    m_CombatPreviewText.back().aTextStrings.push_back(str);
}
}
