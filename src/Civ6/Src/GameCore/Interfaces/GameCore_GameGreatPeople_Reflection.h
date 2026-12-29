#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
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
