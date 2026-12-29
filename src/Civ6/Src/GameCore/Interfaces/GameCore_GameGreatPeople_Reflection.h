#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

namespace GameCore::GameGreatPeople::Reflection {

struct TimelineEntry1 {
    GameCore::GreatPersonIndividualTypes m_eIndividual;
    GameCore::GreatPersonClassTypes m_eClass;
    GameCore::EraTypes m_eEra;
    int m_iCost;
    GameCore::PlayerTypes m_eClaimant;
    int m_iTurnGranted;
    ::String::Basic m_sActionNameText;
    ::String::Basic m_sActionUsageText;
    ::String::Basic m_sActionEffectText;
    ::String::Basic m_sPassiveNameText;
    ::String::Basic m_sPassiveEffectText;
    // XP2 declaration 0x27585a0
    bool operator==(const GameCore::GameGreatPeople::Reflection::TimelineEntry1 & rhs) const;
    // XP2 declaration 0x27583f0
    bool operator!=(const GameCore::GameGreatPeople::Reflection::TimelineEntry1 & rhs) const;
};

} // namespace GameCore::GameGreatPeople::Reflection

namespace GameCore::GameGreatPeople::Reflection {

// Linux XP2 RVA 0x27585a0
inline bool TimelineEntry1::operator==(const TimelineEntry1& rhs) const {
    return m_eIndividual == rhs.m_eIndividual && m_eClass == rhs.m_eClass && m_eEra == rhs.m_eEra &&
           m_iCost == rhs.m_iCost && m_eClaimant == rhs.m_eClaimant && m_iTurnGranted == rhs.m_iTurnGranted &&
           m_sActionNameText == rhs.m_sActionNameText && m_sActionUsageText == rhs.m_sActionUsageText &&
           m_sActionEffectText == rhs.m_sActionEffectText && m_sPassiveNameText == rhs.m_sPassiveNameText &&
           m_sPassiveEffectText == rhs.m_sPassiveEffectText;
}

} // namespace GameCore::GameGreatPeople::Reflection

#ifdef _MSC_VER
namespace GameCore::GameGreatPeople::Reflection {

inline bool TimelineEntry1::operator!=(const TimelineEntry1& rhs) const { return !(*this == rhs); }

} // namespace GameCore::GameGreatPeople::Reflection
#endif
